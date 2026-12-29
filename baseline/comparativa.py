"""
Tablas comparativas baseline (Claude -> HLS C++ -> Vitis, sin agentes) vs
pipeline (orquestador de 3 agentes sobre Allo), con estadística sobre los N
runs de cada objetivo. Todo sale de los resultado.json, sin números a mano.

Fuentes:
  - Baseline: results/baseline/<bloque>/ii<N>_<modo>/run_*/resultado.json
    (generar_baseline.py)
  - Pipeline: results/evaluacion_pipeline/<bloque>/ii<N>/run_*/resultado.json
    (evaluar_pipeline.py). Si para un objetivo todavía no hay runs, se usa el
    kernel de results/catalogo/<bloque>_ii<N>.json como referencia (n=1, sin
    tasa de éxito).

Uso (desde TFG/baseline):
  python3 comparativa.py
  python3 comparativa.py --bloque fft_radix2 --modo oneshot

Escribe en results/baseline/:
  comparativa_<bloque>_<modo>.md          tablas para la memoria
  comparativa_<bloque>_<modo>_runs.csv    una fila por run (baseline y pipeline)
  comparativa_<bloque>_<modo>_resumen.csv una fila por enfoque y objetivo
  comparativa_<bloque>_<modo>.png         t_FFT vs LUT (si hay matplotlib)

Definiciones (se repiten al final del .md):
  - Éxito: correcto contra el golden (csim en el baseline, L2 en el pipeline)
    + síntesis terminada + peor PipelineII <= objetivo. Mismo criterio en los
    dos enfoques (es el que usa L4).
  - Éxito estricto: además reloj estimado <= periodo objetivo y latencia
    acotada.
  - t_FFT = latencia x max(periodo objetivo, reloj estimado).
  - IC 95 %: Wilson. Diferencia de tasas: test exacto de Fisher (bilateral).
  - pass@k: estimador insesgado de Chen et al. (2021).
"""

import argparse
import csv
import json
import math
import statistics
from collections import Counter, defaultdict
from pathlib import Path

from comun import DIR_CATALOGO, DIR_RESULTADOS_BASELINE, PERIODO_RELOJ_NS_POR_DEFECTO, RAIZ_REPO

DIR_EVAL_PIPELINE = RAIZ_REPO / "results" / "evaluacion_pipeline"
RECURSOS = ["LUT", "FF", "DSP", "BRAM"]


# ---------------------------------------------------------------------------
# Utilidades numéricas
# ---------------------------------------------------------------------------

def num(v):
    try:
        x = float(v)
        return x if math.isfinite(x) else None
    except (TypeError, ValueError):
        return None


def wilson(k: int, n: int, z: float = 1.96) -> tuple[float, float]:
    if n == 0:
        return (float("nan"), float("nan"))
    p = k / n
    den = 1 + z * z / n
    centro = (p + z * z / (2 * n)) / den
    semi = z * math.sqrt(p * (1 - p) / n + z * z / (4 * n * n)) / den
    return max(0.0, centro - semi), min(1.0, centro + semi)


def fisher_bilateral(a: int, n1: int, c: int, n2: int) -> float:
    """p-valor del test exacto de Fisher para éxitos a/n1 vs c/n2."""
    total_exitos, total = a + c, n1 + n2

    def prob(x):
        return math.comb(n1, x) * math.comb(n2, total_exitos - x) / math.comb(total, total_exitos)

    p_obs = prob(a)
    lo, hi = max(0, total_exitos - n2), min(n1, total_exitos)
    return min(1.0, sum(prob(x) for x in range(lo, hi + 1) if prob(x) <= p_obs * (1 + 1e-9)))


def pass_at_k(n: int, c: int, k: int) -> float:
    if n - c < k:
        return 1.0
    return 1.0 - math.comb(n - c, k) / math.comb(n, k)


def cuartiles(vals):
    vals = sorted(v for v in vals if v is not None)
    if not vals:
        return None
    if len(vals) == 1:
        return vals[0], vals[0], vals[0]
    q = statistics.quantiles(vals, n=4, method="inclusive")
    return q[0], statistics.median(vals), q[2]


def mediana(vals):
    q = cuartiles(vals)
    return q[1] if q else None


def fmt(x, dec=0):
    if x is None or (isinstance(x, float) and not math.isfinite(x)):
        return "–"
    return f"{x:,.0f}".replace(",", " ") if dec == 0 else f"{x:.{dec}f}"


def fmt_pct(k, n):
    if not n:
        return "–"
    lo, hi = wilson(k, n)
    return f"{k}/{n} ({100 * k / n:.0f} %; IC95 {100 * lo:.0f}–{100 * hi:.0f} %)"


def fmt_pct_corto(k, n):
    return f"{100 * k / n:.0f} % ({k}/{n})" if n else "–"


def fmt_miqr(vals, dec=0):
    q = cuartiles(vals)
    if q is None:
        return "–"
    if q[0] == q[2]:
        return fmt(q[1], dec)
    return f"{fmt(q[1], dec)} [{fmt(q[0], dec)}–{fmt(q[2], dec)}]"


def fmt_p(p):
    return "–" if p is None else ("< 0.001" if p < 0.001 else f"{p:.3f}")


# ---------------------------------------------------------------------------
# Carga
# ---------------------------------------------------------------------------

def t_fft_us(lat, clk_est, periodo_obj):
    if lat is None or clk_est is None:
        return None
    return lat * max(periodo_obj, clk_est) / 1000.0


def _metricas(m: dict | None, periodo: float) -> dict:
    m = m or {}
    lat, clk = num(m.get("latencia_peor_caso")), num(m.get("periodo_reloj_estimado_ns"))
    # Vitis usa un valor centinela enorme cuando no puede acotar la latencia.
    if lat is not None and lat > 1e12:
        lat = None
    return {
        "II": num(m.get("II")), "latencia": lat, "clk_est_ns": clk,
        "cierra_timing": clk is not None and clk <= periodo,
        "t_fft_us": t_fft_us(lat, clk, periodo),
        **{k: num(m.get(k)) for k in RECURSOS},
    }


def cargar_baseline(dir_config: Path) -> list[dict]:
    cfg = json.loads((dir_config / "config.json").read_text())
    periodo = cfg.get("periodo_reloj_ns", PERIODO_RELOJ_NS_POR_DEFECTO)
    filas = []
    for ruta in sorted(dir_config.glob("run_*/resultado.json")):
        if "descartado" in ruta.parent.name:
            continue
        r = json.loads(ruta.read_text())
        f = r["final"]
        met = _metricas(f.get("metricas_hls"), periodo)
        obj = r["objetivo_ii"]
        exito = bool(f.get("csim_ok") and f.get("sintesis_ok") and met["II"] is not None and met["II"] <= obj)
        uso = (f.get("uso_sdk") or {}).get("usage") or {}
        filas.append({
            "enfoque": "baseline", "run": ruta.parent.name, "objetivo_ii": obj, "periodo_obj_ns": periodo,
            "correcto": bool(f.get("csim_ok")), "sintesis_ok": bool(f.get("sintesis_ok")),
            "timeout_sintesis": f.get("etapa_fallo") == "timeout_sintesis",
            "motivo_fin": f.get("etapa_fallo") or "exito",
            **met,
            "exito": exito,
            "exito_estricto": exito and met["cierra_timing"] and met["latencia"] is not None,
            "exito_falso": False,
            "llamadas_llm": 1,
            "n_iteraciones": r.get("n_intentos", 1),
            "t_total_s": num(r.get("t_total_s")),
            "tokens_salida": uso.get("output_tokens"),
        })
    return filas


def cargar_pipeline_eval(bloque: str, objetivo: int, periodo: float) -> list[dict]:
    dir_config = DIR_EVAL_PIPELINE / bloque / f"ii{objetivo}"
    filas = []
    for ruta in sorted(dir_config.glob("run_*/resultado.json")):
        if "descartado" in ruta.parent.name:
            continue
        r = json.loads(ruta.read_text())
        met = _metricas(r.get("metricas_hls"), periodo)
        exito = bool(r.get("exito"))
        uso = r.get("uso_por_rol") or {}
        its = r.get("iteraciones") or []
        filas.append({
            "enfoque": "pipeline", "run": ruta.parent.name, "objetivo_ii": objetivo, "periodo_obj_ns": periodo,
            # Correcto = el último diseño que llegó a ejecutarse pasó L2.
            "correcto": bool(next((i.get("niveles_ok", {}).get("L2") for i in reversed(its)
                                   if i.get("niveles_ok")), False)),
            "sintesis_ok": met["II"] is not None,
            "timeout_sintesis": bool(r.get("timeouts_l4")),
            "motivo_fin": r.get("motivo_fin"),
            **met,
            "exito": exito,
            "exito_estricto": exito and met["cierra_timing"] and met["latencia"] is not None,
            "exito_falso": r.get("motivo_fin") == "exito_falso_validador",
            "llamadas_llm": sum((u or {}).get("llamadas", 0) for u in uso.values()),
            "n_iteraciones": r.get("n_iteraciones"),
            "n_iteraciones_kernel": r.get("n_iteraciones_kernel"),
            "n_iteraciones_schedule": r.get("n_iteraciones_schedule"),
            "n_regeneraciones": r.get("n_regeneraciones", 0),
            "congelo_kernel": bool(r.get("n_congelados")),
            "timeouts_l4": r.get("timeouts_l4", 0),
            "fallos_por_nivel": r.get("fallos_por_nivel") or {},
            "excepciones_validador": r.get("excepciones_validador", 0),
            "discrepancias_validador": len(r.get("discrepancias_validador_vs_cascada") or []),
            "iteraciones_con_l4": sum(1 for i in its if (i.get("niveles_ok") or {}).get("L3")),
            "t_total_s": num(r.get("t_total_s")),
            "t_vitis_s": num(r.get("t_ejecutor_s")),
            "tokens_salida": sum((u or {}).get("output_tokens", 0) for u in uso.values()),
        })
    return filas


def cargar_catalogo(bloque: str, objetivo: int, periodo: float) -> dict | None:
    ruta = DIR_CATALOGO / f"{bloque}_ii{objetivo}.json"
    if not ruta.exists():
        return None
    return {"fuente": ruta.name, **_metricas(json.loads(ruta.read_text()).get("metricas_hls"), periodo)}


# ---------------------------------------------------------------------------
# Estadística
# ---------------------------------------------------------------------------

def resumir(filas: list[dict]) -> dict:
    n = len(filas)
    exitos = [f for f in filas if f["exito"]]
    c = len(exitos)
    t_total = sum(f["t_total_s"] or 0 for f in filas)
    con_metricas = [f for f in filas if f["II"] is not None]
    disenos = Counter((f["II"], f["clk_est_ns"]) for f in con_metricas)
    (ii_m, clk_m), n_m = disenos.most_common(1)[0] if disenos else ((None, None), 0)
    return {
        "n": n, "exito": c, "exito_estricto": sum(f["exito_estricto"] for f in filas),
        "exito_falso": sum(f["exito_falso"] for f in filas),
        "correcto": sum(f["correcto"] for f in filas),
        "sintesis_ok": sum(f["sintesis_ok"] for f in filas),
        "runs_con_timeout": sum(f["timeout_sintesis"] for f in filas),
        "sin_timing": sum(not f["cierra_timing"] for f in con_metricas),
        "n_con_metricas": len(con_metricas),
        "diseno_modal": (ii_m, clk_m, n_m),
        "exitos": exitos, "con_metricas": con_metricas,
        "mejor": min((f for f in exitos if f["t_fft_us"] is not None), key=lambda f: f["t_fft_us"], default=None),
        "t_total_s": t_total,
        "t_run_mediana_min": mediana([f["t_total_s"] / 60 for f in filas if f["t_total_s"]]),
        "t_por_exito_min": (t_total / c / 60) if c else None,
        "tokens_mediana": mediana([f["tokens_salida"] for f in filas if f["tokens_salida"]]),
        "iter_mediana": mediana([f["n_iteraciones"] for f in filas]),
        "llamadas_mediana": mediana([f["llamadas_llm"] for f in filas]),
    }


# ---------------------------------------------------------------------------
# Markdown
# ---------------------------------------------------------------------------

def tabla(cabecera, filas):
    out = ["| " + " | ".join(cabecera) + " |", "|" + "---|" * len(cabecera)]
    return out + ["| " + " | ".join(str(c) for c in f) + " |" for f in filas] + [""]


def generar_md(bloque, modo, objetivos, B, P, cat, periodo) -> str:
    hay_eval = any(P[o] for o in objetivos)
    nB = B[objetivos[0]]["n"]
    L = [f"# Baseline vs pipeline — {bloque}", "",
         f"- **Baseline** ({modo}): Claude escribe HLS C++ directamente, sin agentes. "
         f"{nB} runs independientes por objetivo.",
         "- **Pipeline**: orquestador de 3 agentes sobre Allo (cascada L1–L4), lanzado desde cero en cada run"
         + (". " if hay_eval else "; todavía sin runs repetidos, se usa el kernel del catálogo (n=1). ")
         + f"Mismo dispositivo y reloj objetivo ({periodo} ns), mismo golden model y tolerancia.", ""]

    # ---- Tabla principal
    L += ["## 1. Resumen", ""]
    filas = []
    for o in objetivos:
        b, p, c = B[o], P[o], cat.get(o)
        if p:
            rp = resumir(p)
            ex_p = fmt_pct(rp["exito"], rp["n"])
            pval = fmt_p(fisher_bilateral(b["exito"], b["n"], rp["exito"], rp["n"]))
            tfft_p = fmt_miqr([f["t_fft_us"] for f in rp["exitos"]], 1)
            lut_p = fmt_miqr([f["LUT"] for f in rp["exitos"]])
            tex_p = fmt(rp["t_por_exito_min"], 0)
        else:
            ex_p, pval, tex_p = "(catálogo, n=1)", "–", "–"
            tfft_p = fmt(c["t_fft_us"], 1) if c else "–"
            lut_p = fmt(c["LUT"]) if c else "–"
        filas.append([
            f"II ≤ {o}", fmt_pct(b["exito"], b["n"]), ex_p, pval,
            fmt_miqr([f["t_fft_us"] for f in b["exitos"]], 1), tfft_p,
            fmt_miqr([f["LUT"] for f in b["exitos"]]), lut_p,
            fmt(b["t_por_exito_min"], 0), tex_p,
        ])
    L += tabla(["Objetivo", "Éxito baseline", "Éxito pipeline", "p (Fisher)",
                "t_FFT µs baseline", "t_FFT µs pipeline", "LUT baseline", "LUT pipeline",
                "min/éxito baseline", "min/éxito pipeline"], filas)
    L += ["t_FFT y LUT: mediana [P25–P75] sobre los runs con éxito. min/éxito: tiempo total de "
          "todos los runs dividido entre el número de éxitos (coste esperado de obtener un diseño válido).", ""]

    # ---- Detalle por objetivo
    L += ["## 2. Detalle por objetivo", ""]
    for o in objetivos:
        b, p, c = B[o], P[o], cat.get(o)
        rp = resumir(p) if p else None

        def col_p(fn_eval, fn_cat=lambda c: "–"):
            if rp:
                return fn_eval(rp)
            return fn_cat(c) if c else "–"

        filas = [
            ["Runs", b["n"], col_p(lambda r: r["n"], lambda c: "1 (catálogo)")],
            ["**Éxito** (correcto + II ≤ objetivo)", f"**{fmt_pct(b['exito'], b['n'])}**",
             col_p(lambda r: f"**{fmt_pct(r['exito'], r['n'])}**")],
            ["Éxito estricto (+ timing + latencia acotada)", fmt_pct(b["exito_estricto"], b["n"]),
             col_p(lambda r: fmt_pct(r["exito_estricto"], r["n"]))],
            ["Diseño final funcionalmente correcto", fmt_pct(b["correcto"], b["n"]),
             col_p(lambda r: fmt_pct(r["correcto"], r["n"]))],
            ["Runs con algún timeout de síntesis", fmt_pct_corto(b["runs_con_timeout"], b["n"]),
             col_p(lambda r: fmt_pct_corto(r["runs_con_timeout"], r["n"]))],
            ["Éxitos que no cierran timing", f"{sum(not f['cierra_timing'] for f in b['exitos'])}/{b['exito']}",
             col_p(lambda r: f"{sum(not f['cierra_timing'] for f in r['exitos'])}/{r['exito']}",
                   lambda c: "0/1" if c["cierra_timing"] else "1/1")],
            ["II (éxitos)", fmt_miqr([f["II"] for f in b["exitos"]]),
             col_p(lambda r: fmt_miqr([f["II"] for f in r["exitos"]]), lambda c: fmt(c["II"]))],
            ["Latencia, ciclos (éxitos)", fmt_miqr([f["latencia"] for f in b["exitos"]]),
             col_p(lambda r: fmt_miqr([f["latencia"] for f in r["exitos"]]), lambda c: fmt(c["latencia"]))],
            ["Reloj estimado, ns (éxitos)", fmt_miqr([f["clk_est_ns"] for f in b["exitos"]], 3),
             col_p(lambda r: fmt_miqr([f["clk_est_ns"] for f in r["exitos"]], 3), lambda c: fmt(c["clk_est_ns"], 3))],
            ["**t_FFT, µs (éxitos)**", fmt_miqr([f["t_fft_us"] for f in b["exitos"]], 1),
             col_p(lambda r: fmt_miqr([f["t_fft_us"] for f in r["exitos"]], 1), lambda c: fmt(c["t_fft_us"], 1))],
            ["Mejor t_FFT, µs", fmt(b["mejor"]["t_fft_us"], 1) if b["mejor"] else "–",
             col_p(lambda r: fmt(r["mejor"]["t_fft_us"], 1) if r["mejor"] else "–", lambda c: fmt(c["t_fft_us"], 1))],
        ]
        for k in RECURSOS:
            filas.append([f"{k} (éxitos)", fmt_miqr([f[k] for f in b["exitos"]]),
                          col_p(lambda r, k=k: fmt_miqr([f[k] for f in r["exitos"]]), lambda c, k=k: fmt(c[k]))])
        filas += [
            ["Llamadas al LLM por run, mediana", fmt(b["llamadas_mediana"]), col_p(lambda r: fmt(r["llamadas_mediana"]))],
            ["Tokens de salida por run, mediana", fmt(b["tokens_mediana"]), col_p(lambda r: fmt(r["tokens_mediana"]))],
            ["Tiempo por run, mediana (min)", fmt(b["t_run_mediana_min"], 1), col_p(lambda r: fmt(r["t_run_mediana_min"], 1))],
            ["Tiempo total de la tanda (h)", fmt(b["t_total_s"] / 3600, 1), col_p(lambda r: fmt(r["t_total_s"] / 3600, 1))],
            ["Tiempo esperado por éxito (min)", fmt(b["t_por_exito_min"], 1), col_p(lambda r: fmt(r["t_por_exito_min"], 1))],
        ]
        L += [f"### II ≤ {o}", ""] + tabla(["Métrica", "Baseline", "Pipeline"], filas)

    # ---- Dinámica interna del pipeline
    if hay_eval:
        L += ["## 3. Dinámica interna del pipeline", ""]
        filas = []
        def fila(nombre, fn):
            filas.append([nombre] + [fn(P[o]) if P[o] else "–" for o in objetivos])
        fila("Iteraciones por run, mediana [IQR]", lambda p: fmt_miqr([f["n_iteraciones"] for f in p]))
        fila("Iteraciones hasta converger (solo éxitos)",
             lambda p: fmt_miqr([f["n_iteraciones"] for f in p if f["exito"]]))
        fila("… de ellas de kernel / de schedule (mediana)",
             lambda p: f"{fmt(mediana([f['n_iteraciones_kernel'] for f in p]))} / "
                       f"{fmt(mediana([f['n_iteraciones_schedule'] for f in p]))}")
        fila("Runs que congelaron el kernel", lambda p: fmt_pct_corto(sum(f["congelo_kernel"] for f in p), len(p)))
        fila("Regeneraciones desde cero (total)", lambda p: fmt(sum(f["n_regeneraciones"] for f in p)))
        for nivel in ["L1", "L2", "L3", "L4"]:
            fila(f"Iteraciones que fallan en {nivel} (total)",
                 lambda p, nivel=nivel: fmt(sum(f["fallos_por_nivel"].get(nivel, 0) for f in p)))
        fila("…de ellas timeouts de síntesis L4", lambda p: fmt(sum(f["timeouts_l4"] for f in p)))
        fila("Respuestas del Validador no parseables", lambda p: fmt(sum(f["excepciones_validador"] for f in p)))
        fila("Iteraciones con diagnóstico del Validador ≠ cascada",
             lambda p: fmt(sum(f["discrepancias_validador"] for f in p)))
        fila("**Éxitos falsos** (el Validador da por bueno lo que la cascada rechaza)",
             lambda p: fmt_pct_corto(sum(f["exito_falso"] for f in p), len(p)))
        fila("Motivo de fin", lambda p: ", ".join(f"{k}={v}" for k, v in sorted(Counter(f["motivo_fin"] for f in p).items())))
        L += tabla(["Métrica"] + [f"II ≤ {o}" for o in objetivos], filas)

    # ---- ¿Guía el objetivo?
    L += ["## 4. ¿El objetivo de II guía el diseño?", "",
          "Si el objetivo condujera el diseño, la latencia debería bajar al endurecerlo. Se miran todos los "
          "diseños con métricas de síntesis, hayan cumplido o no el objetivo.", ""]
    filas = [["Baseline: latencia, mediana [IQR]"] + [fmt_miqr([f["latencia"] for f in B[o]["con_metricas"]]) for o in objetivos],
             ["Baseline: t_FFT µs, mediana [IQR]"] + [fmt_miqr([f["t_fft_us"] for f in B[o]["con_metricas"]], 1) for o in objetivos],
             ["Baseline: diseño más repetido (II, reloj) y frecuencia"] + [
                 f"II={fmt(B[o]['diseno_modal'][0])}, {fmt(B[o]['diseno_modal'][1], 3)} ns: "
                 f"{B[o]['diseno_modal'][2]}/{B[o]['n']}" for o in objetivos]]
    if hay_eval:
        filas += [["Pipeline: latencia, mediana [IQR]"] + [fmt_miqr([f["latencia"] for f in P[o] if f["II"] is not None]) if P[o] else "–" for o in objetivos],
                  ["Pipeline: t_FFT µs, mediana [IQR]"] + [fmt_miqr([f["t_fft_us"] for f in P[o] if f["II"] is not None], 1) if P[o] else "–" for o in objetivos]]
    else:
        filas += [["Pipeline (catálogo): t_FFT µs"] + [fmt(cat[o]["t_fft_us"], 1) if cat.get(o) else "–" for o in objetivos]]
    L += tabla(["Métrica"] + [f"II ≤ {o}" for o in objetivos], filas)

    # ---- A igualdad de intentos
    if hay_eval:
        L += ["## 5. A igualdad de intentos", "",
              "¿Y si al baseline se le dejan tantas generaciones como gasta el pipeline? pass@k con k = mediana de "
              "iteraciones del pipeline. Ojo: supone que alguien sabe elegir la buena entre las k (exactamente lo "
              "que hace la cascada de validación de forma automática).", ""]
        filas = []
        for o in objetivos:
            if not P[o]:
                continue
            k = max(1, round(mediana([f["n_iteraciones"] for f in P[o]]) or 1))
            filas.append([f"II ≤ {o}", k, f"{pass_at_k(B[o]['n'], B[o]['exito'], min(k, B[o]['n'])):.2f}",
                          f"{resumir(P[o])['exito'] / len(P[o]):.2f}"])
        L += tabla(["Objetivo", "k", "Baseline pass@k", "Pipeline (tasa de éxito)"], filas)

    L += ["## Definiciones y advertencias", "",
          "- **Éxito**: diseño correcto contra el mismo golden model y vector (|diff| < 1e-3; csim en el baseline, "
          "L2 en el pipeline) + síntesis terminada en < 30 min + peor PipelineII ≤ objetivo. Mismo criterio que L4.",
          "- **Éxito estricto**: además reloj estimado ≤ periodo objetivo y latencia acotada por Vitis.",
          f"- **t_FFT** = latencia × max({periodo} ns, reloj estimado). Estimaciones de csynth, antes de place & route.",
          "- El **II** es solo el del peor bucle pipelineado; por eso la comparación de rendimiento se hace con t_FFT.",
          "- **IC95**: Wilson. **p (Fisher)**: test exacto bilateral sobre las tasas de éxito. **pass@k**: Chen et al. (2021).",
          "- En el pipeline, las métricas se toman de la salida cruda de L4, no de lo que transcribe el Validador.",
          "- El prompt del Generador del pipeline incluye reglas de diseño aprendidas durante el desarrollo "
          "(partición, desenrollado, recurrencias); el baseline recibe solo la spec. Es parte de la propuesta, "
          "pero conviene declararlo.",
          ""]
    if not hay_eval:
        L += ["- **Asimetría**: sin runs repetidos del pipeline, su tasa de éxito y su coste no están medidos "
              "(ver evaluar_pipeline.py).", ""]
    return "\n".join(L)


# ---------------------------------------------------------------------------
# Figura
# ---------------------------------------------------------------------------

def figura(bloque, modo, objetivos, B, P, cat, ruta_png: Path) -> bool:
    try:
        import matplotlib
        matplotlib.use("Agg")
        import matplotlib.pyplot as plt
    except ImportError:
        return False

    # Paleta categórica validada (orden fijo) + forma de marcador como
    # codificación secundaria (el color nunca es el único canal).
    colores = ["#2a78d6", "#eb6834", "#1baf7a"]
    marcadores = ["o", "s", "^"]
    tinta, tinta2, rejilla = "#1f1f1e", "#5f5e5a", "#e6e5e0"

    fig, ax = plt.subplots(figsize=(7.4, 4.8), dpi=200)
    for i, o in enumerate(objetivos):
        c, mk = colores[i % 3], marcadores[i % 3]
        pts = [f for f in B[o]["con_metricas"] if f["t_fft_us"] and f["LUT"]]
        ok, ko = [f for f in pts if f["exito"]], [f for f in pts if not f["exito"]]
        ax.scatter([f["LUT"] for f in ok], [f["t_fft_us"] for f in ok], s=30, marker=mk, color=c,
                   edgecolors="white", linewidths=0.8, label=f"Baseline II ≤ {o}", zorder=3)
        ax.scatter([f["LUT"] for f in ko], [f["t_fft_us"] for f in ko], s=30, marker=mk, facecolors="none",
                   edgecolors=c, linewidths=1.1, zorder=3)
        pp = [f for f in P[o] if f["t_fft_us"] and f["LUT"]] if P[o] else (
            [dict(cat[o], exito=True)] if cat.get(o) and cat[o]["t_fft_us"] else [])
        for f in pp:
            ax.scatter([f["LUT"]], [f["t_fft_us"]], s=150, marker="*",
                       color=c if f["exito"] else "white", edgecolors=tinta if f["exito"] else c,
                       linewidths=0.9, zorder=4)
        if pp:
            mejor = min(pp, key=lambda f: f["t_fft_us"])
            ax.annotate(f"pipeline II ≤ {o}", (mejor["LUT"], mejor["t_fft_us"]), xytext=(7, 4),
                        textcoords="offset points", fontsize=7.5, color=tinta)
    ax.scatter([], [], s=150, marker="*", color="#9a9994", edgecolors=tinta, label="Pipeline")
    ax.scatter([], [], s=30, marker="o", facecolors="none", edgecolors=tinta2, label="Hueco: no cumple II")

    todos = [f for o in objetivos for f in B[o]["con_metricas"] if f["t_fft_us"] and f["LUT"]]
    if todos:
        (ii_m, clk_m), n_m = Counter((f["II"], f["clk_est_ns"]) for f in todos).most_common(1)[0]
        grupo = [f for f in todos if (f["II"], f["clk_est_ns"]) == (ii_m, clk_m)]
        if n_m >= 3:
            ax.annotate(f"{n_m} runs del baseline apilados\n(mismo diseño: II={fmt(ii_m)}, {fmt(clk_m, 3)} ns)",
                        (statistics.median(f["LUT"] for f in grupo), statistics.median(f["t_fft_us"] for f in grupo)),
                        xytext=(14, -38), textcoords="offset points", fontsize=7.5, color=tinta,
                        arrowprops=dict(arrowstyle="-", color=tinta2, linewidth=0.7))

    ax.set_xscale("log")
    ax.set_xlabel("LUT (escala log)", color=tinta2, fontsize=9)
    ax.set_ylabel("t_FFT (µs)  ·  menos es mejor", color=tinta2, fontsize=9)
    ax.set_title(f"{bloque}: tiempo por FFT vs área — baseline ({modo}) y pipeline", color=tinta,
                 fontsize=10, loc="left")
    ax.grid(True, color=rejilla, linewidth=0.6)
    ax.set_axisbelow(True)
    for s in ("top", "right"):
        ax.spines[s].set_visible(False)
    for s in ("left", "bottom"):
        ax.spines[s].set_color(rejilla)
    ax.tick_params(colors=tinta2, labelsize=8)
    ax.set_ylim(bottom=0)
    ax.legend(fontsize=7, frameon=False, loc="upper left", bbox_to_anchor=(1.01, 1))
    hay_eval = any(P[o] for o in objetivos)
    fig.text(0.01, 0.01, "Diseños con métricas de síntesis y latencia acotada; los timeouts no aparecen."
             + ("" if hay_eval else " Pipeline: kernel del catálogo (n=1)."), fontsize=7, color=tinta2)
    fig.tight_layout(rect=(0, 0.03, 1, 1))
    fig.savefig(ruta_png, facecolor="white")
    plt.close(fig)
    return True


# ---------------------------------------------------------------------------

def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--bloque", default=None)
    ap.add_argument("--modo", default=None)
    ap.add_argument("--salida", type=Path, default=DIR_RESULTADOS_BASELINE)
    args = ap.parse_args()

    grupos = defaultdict(dict)
    for dir_config in sorted(DIR_RESULTADOS_BASELINE.glob("*/ii*_*")):
        if not (dir_config / "config.json").exists():
            continue
        bloque = dir_config.parent.name
        obj_txt, modo = dir_config.name.split("_", 1)
        if (args.bloque and bloque != args.bloque) or (args.modo and modo != args.modo):
            continue
        filas = cargar_baseline(dir_config)
        if filas:
            grupos[(bloque, modo)][int(obj_txt[2:])] = filas

    if not grupos:
        print(f"No hay runs del baseline en {DIR_RESULTADOS_BASELINE}")
        return

    for (bloque, modo), por_obj in grupos.items():
        objetivos = sorted(por_obj, reverse=True)
        periodo = por_obj[objetivos[0]][0]["periodo_obj_ns"]
        B = {o: resumir(por_obj[o]) for o in objetivos}
        P = {o: cargar_pipeline_eval(bloque, o, periodo) for o in objetivos}
        cat = {o: cargar_catalogo(bloque, o, periodo) for o in objetivos}
        base = args.salida / f"comparativa_{bloque}_{modo}"

        md = generar_md(bloque, modo, objetivos, B, P, cat, periodo)
        base.with_suffix(".md").write_text(md)

        filas_runs = [f for o in objetivos for f in por_obj[o] + P[o]]
        campos = list(dict.fromkeys(k for f in filas_runs for k in f))
        with open(f"{base}_runs.csv", "w", newline="") as fh:
            w = csv.DictWriter(fh, fieldnames=campos)
            w.writeheader()
            for f in filas_runs:
                w.writerow({k: (json.dumps(v) if isinstance(v, dict) else v) for k, v in f.items()})

        with open(f"{base}_resumen.csv", "w", newline="") as fh:
            w = csv.writer(fh)
            w.writerow(["enfoque", "objetivo_ii", "n", "exito", "ic95_lo", "ic95_hi", "exito_estricto",
                        "p_fisher_vs_baseline", "II_mediana", "lat_mediana", "clk_mediana", "t_fft_us_mediana",
                        "t_fft_us_mejor", *[f"{k}_mediana" for k in RECURSOS], "t_por_exito_min",
                        "tokens_mediana", "iteraciones_mediana"])
            for o in objetivos:
                fuentes = [("baseline", B[o])]
                if P[o]:
                    fuentes.append(("pipeline", resumir(P[o])))
                for nombre, r in fuentes:
                    lo, hi = wilson(r["exito"], r["n"])
                    med = lambda c: mediana([x[c] for x in r["exitos"]])  # noqa: E731
                    p = fisher_bilateral(B[o]["exito"], B[o]["n"], r["exito"], r["n"]) if nombre == "pipeline" else None
                    w.writerow([nombre, o, r["n"], r["exito"], round(lo, 3), round(hi, 3), r["exito_estricto"],
                                p, med("II"), med("latencia"), med("clk_est_ns"), med("t_fft_us"),
                                r["mejor"]["t_fft_us"] if r["mejor"] else None, *[med(k) for k in RECURSOS],
                                r["t_por_exito_min"], r["tokens_mediana"], r["iter_mediana"]])
                if not P[o] and cat.get(o):
                    c = cat[o]
                    w.writerow(["pipeline_catalogo", o, 1, "", "", "", "", "", c["II"], c["latencia"],
                                c["clk_est_ns"], c["t_fft_us"], c["t_fft_us"], *[c[k] for k in RECURSOS],
                                "", "", ""])

        hay_fig = figura(bloque, modo, objetivos, B, P, cat, base.with_suffix(".png"))
        print(md)
        print(f"Escrito: {base}.md, {base}_runs.csv, {base}_resumen.csv"
              + (f", {base}.png" if hay_fig else " (sin figura: falta matplotlib)"))


if __name__ == "__main__":
    main()
