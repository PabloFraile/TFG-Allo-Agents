"""
Evaluación estadística del PIPELINE (src/agentes/orchestrator.py): lo mismo
que generar_baseline.py hace con el baseline, pero lanzando el orquestador
real N veces por objetivo de II y midiendo si converge, cuánto le cuesta y
qué diseño obtiene.

Qué se ejecuta: el orchestrator.py de siempre, SIN modificarlo. Este script
lo importa como módulo y envuelve (no reescribe) sus funciones para
registrar telemetría:
  - llamar_generador / llamar_ejecutor / llamar_validador: tiempos, nivel de
    la cascada alcanzado, decisión del Validador, código de cada iteración.
  - query (SDK): tokens por rol. Si el SDK falla (cuota, issue #1031) se
    aborta el run y NO se registra como fallo del pipeline.
  - guardar_en_catalogo: se redirige a la carpeta del run, así el catálogo
    oficial (results/catalogo) no se toca.
  - RUTA_KERNEL_VERIFICADO: se apunta a un archivo inexistente para que todos
    los runs empiecen desde cero (sin atajo de kernel congelado).
La lógica de decisión (presupuestos, escalada, congelado de kernel...) es la
del orquestador tal cual.

Las métricas finales se toman de la salida CRUDA de L4 (allo_tools), no de
lo que transcribe el Validador, y se comprueba que ambas coinciden.

Uso (desde TFG/baseline, con Vitis cargado, igual que el orquestador):
  python3 -u evaluar_pipeline.py --runs 10 --objetivo-ii 20
  python3 -u evaluar_pipeline.py --runs 10 --objetivo-ii 10
  python3 -u evaluar_pipeline.py --runs 10 --objetivo-ii 5
  python3 comparativa.py

Reanudable igual que el baseline: --runs es el TOTAL deseado; los runs con
resultado.json se saltan.

Cada run se ejecuta en un proceso hijo (este mismo script con --run-unico):
un crash nativo o una fuga de memoria de Allo/MLIR solo afecta a ese run.
"""

import argparse
import asyncio
import contextlib
import json
import os
import shutil
import signal
import subprocess
import sys
import time
import traceback
from datetime import datetime
from pathlib import Path

import yaml

from comun import DIR_AGENTES, RAIZ_REPO, SPEC_POR_DEFECTO, cargar_spec

DIR_EVALUACION = RAIZ_REPO / "results" / "evaluacion_pipeline"
CODIGO_INFRA = 2          # el hijo sale con este código si el fallo es del SDK/entorno
NIVELES = ["L1", "L2", "L3", "L4"]


class AbortarRun(BaseException):
    """Fallo de infraestructura (SDK/cuota/entorno). Hereda de BaseException a
    propósito: el orquestador captura `Exception` y lo trataría como un fallo
    transitorio más, quemando su presupuesto de iteraciones sin que el
    pipeline tenga culpa."""


# ===========================================================================
# PROCESO HIJO: un run del orquestador instrumentado
# ===========================================================================

class Tee:
    def __init__(self, *destinos):
        self.destinos = destinos

    def write(self, s):
        for d in self.destinos:
            d.write(s)
        return len(s)

    def flush(self):
        for d in self.destinos:
            d.flush()


def _parsear_salida_ejecutor(salida_cruda: str) -> list[dict]:
    """llamar_ejecutor concatena un JSON por nivel, uno por línea."""
    niveles = []
    for linea in salida_cruda.splitlines():
        linea = linea.strip()
        if not linea:
            continue
        try:
            d = json.loads(linea)
        except json.JSONDecodeError:
            continue
        if isinstance(d, dict) and "nivel" in d:
            niveles.append(d)
    return niveles


def ejecutar_run_unico(dir_run: Path, ruta_spec: Path, dir_agentes: Path) -> int:
    os.chdir(dir_agentes)  # allo_tools invoca l3_subproceso.py por ruta relativa
    sys.path.insert(0, str(dir_agentes))

    import orchestrator as orq  # noqa: E402
    from claude_agent_sdk import AssistantMessage, ResultMessage, TextBlock  # noqa: E402

    dir_iter = dir_run / "iteraciones"
    dir_iter.mkdir(parents=True, exist_ok=True)

    tele = {"iteraciones": [], "convergio": False, "uso_por_rol": {}}
    actual: dict = {}

    def guardar_progreso():
        (dir_run / "progreso.json").write_text(json.dumps(tele, indent=2, ensure_ascii=False, default=str))

    # --- query del SDK: tokens por rol + aborto ante fallos de infraestructura
    query_original = orq.query

    def rol_de(options) -> str:
        sp = getattr(options, "system_prompt", None)
        if sp == orq.SYSTEM_PROMPT_GENERADOR:
            return "generador"
        if sp == orq.SYSTEM_PROMPT_VALIDADOR:
            return "validador"
        return "otro"

    async def query_instrumentada(*args, **kwargs):
        options = kwargs.get("options")
        rol = rol_de(options)
        hubo_texto = False
        try:
            async for msg in query_original(*args, **kwargs):
                if isinstance(msg, AssistantMessage):
                    hubo_texto = hubo_texto or any(
                        isinstance(b, TextBlock) and b.text.strip() for b in msg.content)
                elif isinstance(msg, ResultMessage):
                    if getattr(msg, "is_error", False):
                        raise AbortarRun(f"SDK ({rol}): ResultMessage is_error: {getattr(msg, 'result', '')}")
                    uso = getattr(msg, "usage", None) or {}
                    for destino in (tele["uso_por_rol"].setdefault(rol, {}),
                                    actual.setdefault("uso", {}).setdefault(rol, {})):
                        destino["llamadas"] = destino.get("llamadas", 0) + 1
                        for k in ("input_tokens", "output_tokens", "cache_read_input_tokens",
                                  "cache_creation_input_tokens"):
                            destino[k] = destino.get(k, 0) + (uso.get(k) or 0)
                yield msg
        except AbortarRun:
            raise
        except Exception as e:  # noqa: BLE001 -- error del propio SDK
            raise AbortarRun(f"SDK ({rol}): {type(e).__name__}: {e}") from e
        if not hubo_texto:
            raise AbortarRun(f"SDK ({rol}): respuesta sin texto (¿cuota agotada?)")

    orq.query = query_instrumentada

    # --- Generador
    generador_original = orq.llamar_generador

    async def llamar_generador(spec, historial_errores, kernel_congelado=None):
        actual.clear()
        actual.update({
            "intento": len(tele["iteraciones"]) + 1,
            "modo": "schedule" if kernel_congelado else "kernel",
            "n_errores_en_contexto": len(historial_errores),
        })
        tele["iteraciones"].append(actual.copy())
        t0 = time.monotonic()
        codigo = await generador_original(spec, historial_errores, kernel_congelado)
        actual["t_generacion_s"] = round(time.monotonic() - t0, 1)
        (dir_iter / f"intento_{actual['intento']:02d}.txt").write_text(codigo)
        tele["iteraciones"][-1] = actual.copy()
        guardar_progreso()
        return codigo

    orq.llamar_generador = llamar_generador

    # --- Ejecutor (cascada L1-L4 real)
    ejecutor_original = orq.llamar_ejecutor

    async def llamar_ejecutor(codigo_allo, spec):
        t0 = time.monotonic()
        try:
            res = await ejecutor_original(codigo_allo, spec)
        except Exception as e:
            actual["excepcion_ejecutor"] = f"{type(e).__name__}: {e}"
            actual["t_ejecutor_s"] = round(time.monotonic() - t0, 1)
            tele["iteraciones"][-1] = actual.copy()
            guardar_progreso()
            raise
        niveles = _parsear_salida_ejecutor(res["salida_cruda"])
        primer_fallo = next((d["nivel"] for d in niveles if not d.get("ok")), None)
        l4 = next((d for d in niveles if d.get("nivel") == "L4"), None)
        actual.update({
            "t_ejecutor_s": round(time.monotonic() - t0, 1),
            "niveles_ok": {d["nivel"]: bool(d.get("ok")) for d in niveles},
            "primer_fallo_cascada": primer_fallo,
            "cascada_ok": len(niveles) == 4 and primer_fallo is None,
            "metricas_l4": (l4 or {}).get("metricas"),
            "l4_timeout": bool(l4 and "timeout" in str(l4.get("salida_cruda", "")).lower()),
            "salida_fallo": next((str(d.get("salida_cruda", ""))[:1500] for d in niveles if not d.get("ok")), None),
        })
        tele["iteraciones"][-1] = actual.copy()
        guardar_progreso()
        return res

    orq.llamar_ejecutor = llamar_ejecutor

    # --- Validador
    validador_original = orq.llamar_validador

    async def llamar_validador(resultado_ejecutor, fallos_l2_seguidos):
        t0 = time.monotonic()
        try:
            informe = await validador_original(resultado_ejecutor, fallos_l2_seguidos)
        except Exception as e:
            actual["excepcion_validador"] = f"{type(e).__name__}: {e}"
            actual["t_validador_s"] = round(time.monotonic() - t0, 1)
            tele["iteraciones"][-1] = actual.copy()
            guardar_progreso()
            raise
        actual.update({
            "t_validador_s": round(time.monotonic() - t0, 1),
            "validador_nivel_fallo": informe.nivel_fallo.value,
            "validador_decision": informe.decision_escalada.value,
            "validador_metricas": informe.metricas_hls,
        })
        tele["iteraciones"][-1] = actual.copy()
        guardar_progreso()
        return informe

    orq.llamar_validador = llamar_validador

    # --- Catálogo: a la carpeta del run, no al oficial
    orq.DIR_CATALOGO = str(dir_run)
    guardar_original = orq.guardar_en_catalogo

    def guardar_en_catalogo(spec, codigo, metricas):
        ruta = guardar_original(spec, codigo, metricas)
        tele["convergio"] = True
        tele["intento_exito"] = actual.get("intento")
        tele["ruta_kernel_final"] = ruta
        guardar_progreso()
        return ruta

    orq.guardar_en_catalogo = guardar_en_catalogo

    # --- Siempre desde cero
    orq.RUTA_KERNEL_VERIFICADO = str(dir_run / "_sin_kernel_verificado.txt")

    # --- Lanzar el orquestador tal cual
    sys.argv = ["orchestrator.py", str(ruta_spec)]
    t0 = time.monotonic()
    error_orquestador = None
    with open(dir_run / "orquestador.log", "w") as log, \
            contextlib.redirect_stdout(Tee(sys.__stdout__, log)):
        try:
            asyncio.run(orq.main())
        except AbortarRun as e:
            print(f"\n[!] Fallo de infraestructura: {e}")
            (dir_run / "infra.txt").write_text(str(e))
            return CODIGO_INFRA
        except Exception as e:  # noqa: BLE001 -- excepción que mata al orquestador = fallo del pipeline
            error_orquestador = f"{type(e).__name__}: {e}"
            traceback.print_exc()
    t_total = time.monotonic() - t0

    # --- Resultado del run
    its = tele["iteraciones"]
    final = its[-1] if its else {}
    metricas = final.get("metricas_l4") if tele["convergio"] else None
    fallos = {n: sum(1 for i in its if i.get("primer_fallo_cascada") == n) for n in NIVELES}
    discrepancias = [
        i["intento"] for i in its
        if "validador_nivel_fallo" in i and "primer_fallo_cascada" in i
        and (i["validador_nivel_fallo"] if i["validador_nivel_fallo"] != "ninguno" else None) != i["primer_fallo_cascada"]
    ]
    suma = lambda clave: round(sum(i.get(clave) or 0 for i in its), 1)  # noqa: E731

    if tele["convergio"] and final.get("cascada_ok"):
        motivo = "exito"
    elif tele["convergio"]:
        # El orquestador guardó el kernel porque el Validador dijo "ninguno",
        # pero la cascada cruda no pasó entera: éxito falso.
        motivo = "exito_falso_validador"
    elif error_orquestador:
        motivo = "excepcion_orquestador"
    elif len(its) >= orq.MAX_ITERACIONES_TOTAL:
        motivo = "tope_total"
    else:
        motivo = "presupuesto_agotado"

    resultado = {
        "convergio": tele["convergio"],
        # Éxito con el mismo criterio que el baseline: cascada cruda L1-L4 ok
        # (L2 = correcto contra golden; L4 = II <= objetivo).
        "exito": bool(tele["convergio"] and final.get("cascada_ok")),
        "exito_coherente_con_cascada": (not tele["convergio"]) or bool(final.get("cascada_ok")),
        "motivo_fin": motivo,
        "error_orquestador": error_orquestador,
        "n_iteraciones": len(its),
        "n_iteraciones_kernel": sum(i.get("modo") == "kernel" for i in its),
        "n_iteraciones_schedule": sum(i.get("modo") == "schedule" for i in its),
        "n_regeneraciones": sum(i.get("validador_decision") == "regenerar" for i in its),
        "n_congelados": sum(i.get("validador_decision") == "solo_schedule" for i in its),
        "fallos_por_nivel": fallos,
        "timeouts_l4": sum(bool(i.get("l4_timeout")) for i in its),
        "excepciones_validador": sum("excepcion_validador" in i for i in its),
        "excepciones_ejecutor": sum("excepcion_ejecutor" in i for i in its),
        "discrepancias_validador_vs_cascada": discrepancias,
        "metricas_hls": metricas,
        "metricas_segun_validador": final.get("validador_metricas") if tele["convergio"] else None,
        "t_total_s": round(t_total, 1),
        "t_generacion_s": suma("t_generacion_s"),
        "t_ejecutor_s": suma("t_ejecutor_s"),
        "t_validador_s": suma("t_validador_s"),
        "uso_por_rol": tele["uso_por_rol"],
        "presupuestos_orquestador": {
            "MAX_ITERACIONES": orq.MAX_ITERACIONES,
            "MAX_INTENTOS_SCHEDULE": orq.MAX_INTENTOS_SCHEDULE,
            "MAX_ITERACIONES_TOTAL": orq.MAX_ITERACIONES_TOTAL,
            "MAX_FALLOS_L2_SEGUIDOS": orq.MAX_FALLOS_L2_SEGUIDOS,
        },
        "iteraciones": its,
    }
    (dir_run / "resultado.json").write_text(json.dumps(resultado, indent=2, ensure_ascii=False, default=str))
    return 0


# ===========================================================================
# PROCESO PADRE: bucle de runs
# ===========================================================================

def _git_info() -> dict:
    def git(*a):
        try:
            return subprocess.run(["git", *a], cwd=RAIZ_REPO, capture_output=True, text=True,
                                  timeout=10).stdout.strip()
        except Exception:  # noqa: BLE001
            return None
    return {"commit": git("rev-parse", "HEAD"),
            "src_agentes_modificado": bool(git("status", "--porcelain", "--", "src/agentes"))}


def _descartar(dir_run: Path, etiqueta: str) -> Path:
    destino = dir_run.with_name(f"{dir_run.name}_descartado_{etiqueta}_{datetime.now():%Y%m%d_%H%M%S}")
    dir_run.rename(destino)
    return destino


def _matar_grupo(proc):
    try:
        os.killpg(proc.pid, signal.SIGKILL)
    except ProcessLookupError:
        pass


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--spec", type=Path, default=SPEC_POR_DEFECTO)
    ap.add_argument("--objetivo-ii", type=int, default=None)
    ap.add_argument("--runs", type=int, default=10, help="TOTAL de runs deseados en esta configuración")
    ap.add_argument("--timeout-run", type=float, default=None,
                    help="Horas máximas por run (por defecto sin límite: manda el presupuesto del orquestador). "
                         "Si se agota cuenta como fallo del pipeline.")
    ap.add_argument("--salida", type=Path, default=DIR_EVALUACION)
    ap.add_argument("--dir-agentes", type=Path, default=DIR_AGENTES)
    ap.add_argument("--run-unico", type=Path, help=argparse.SUPPRESS)
    ap.add_argument("--spec-run", type=Path, help=argparse.SUPPRESS)
    args = ap.parse_args()

    if args.run_unico:
        sys.exit(ejecutar_run_unico(args.run_unico.resolve(), args.spec_run.resolve(), args.dir_agentes.resolve()))

    if shutil.which("vitis_hls") is None:
        sys.exit("vitis_hls no está en el PATH. Carga antes el entorno: source <Vitis>/settings64.sh")
    if (args.dir_agentes / "kernel_verificado.txt").exists():
        print("[aviso] Existe src/agentes/kernel_verificado.txt; se ignora en la evaluación (todos los runs "
              "empiezan desde cero).")

    spec = cargar_spec(args.spec, args.objetivo_ii)
    objetivo_ii = spec["restricciones"]["objetivo_ii"]
    dir_config = (args.salida / spec["bloque"] / f"ii{objetivo_ii}").resolve()
    dir_config.mkdir(parents=True, exist_ok=True)
    (dir_config / "config.json").write_text(json.dumps({
        "spec_ruta": str(args.spec), "spec": spec, "timeout_run_h": args.timeout_run,
        "git": _git_info(), "fecha_creacion": datetime.now().isoformat(timespec="seconds"),
    }, indent=2, ensure_ascii=False))

    print(f"Evaluación pipeline {spec['bloque']} | objetivo_ii={objetivo_ii} | runs={args.runs}")
    print(f"Resultados en {dir_config}")

    for k in range(1, args.runs + 1):
        dir_run = dir_config / f"run_{k:02d}"
        if (dir_run / "resultado.json").exists():
            print(f"  run {k:02d}: ya hecho, se salta")
            continue
        if dir_run.exists():
            print(f"  run {k:02d}: había uno a medias -> {_descartar(dir_run, 'incompleto').name}")
        dir_run.mkdir(parents=True)
        ruta_spec = dir_run / "spec.yaml"
        ruta_spec.write_text(yaml.safe_dump(spec, allow_unicode=True, sort_keys=False))

        print(f"\n######## run {k:02d} ({datetime.now():%Y-%m-%d %H:%M:%S}) ########", flush=True)
        t0 = time.monotonic()
        proc = subprocess.Popen(
            [sys.executable, "-u", str(Path(__file__).resolve()), "--run-unico", str(dir_run),
             "--spec-run", str(ruta_spec), "--dir-agentes", str(args.dir_agentes.resolve())],
            start_new_session=True,
        )
        timeout_s = args.timeout_run * 3600 if args.timeout_run else None
        try:
            codigo = proc.wait(timeout=timeout_s)
        except subprocess.TimeoutExpired:
            _matar_grupo(proc)
            proc.wait()
            codigo = None
        except KeyboardInterrupt:
            _matar_grupo(proc)
            proc.wait()
            print(f"\nInterrumpido. Run {k:02d} -> {_descartar(dir_run, 'interrumpido').name}")
            sys.exit(130)

        resultado_json = dir_run / "resultado.json"
        if codigo == CODIGO_INFRA:
            destino = _descartar(dir_run, "infra")
            print(f"\n[!] Fallo de infraestructura (no del pipeline). Run {k:02d} NO registrado "
                  f"(guardado en {destino.name}). Relanza el mismo comando cuando se resuelva.")
            sys.exit(2)
        if not resultado_json.exists():
            progreso = dir_run / "progreso.json"
            its = json.loads(progreso.read_text()).get("iteraciones", []) if progreso.exists() else []
            if not its:
                destino = _descartar(dir_run, "entorno")
                print(f"\n[!] El run {k:02d} murió antes de la primera iteración (problema de entorno, "
                      f"no del pipeline). Revisa {destino}/orquestador.log y relanza.")
                sys.exit(2)
            # Murió a mitad (timeout del run o crash nativo): cuenta como fallo del pipeline.
            motivo = "timeout_run" if codigo is None else f"crash_proceso_codigo_{codigo}"
            resultado_json.write_text(json.dumps({
                "convergio": False, "exito": False, "exito_coherente_con_cascada": True,
                "motivo_fin": motivo, "n_iteraciones": len(its),
                "n_iteraciones_kernel": sum(i.get("modo") == "kernel" for i in its),
                "n_iteraciones_schedule": sum(i.get("modo") == "schedule" for i in its),
                "metricas_hls": None, "t_total_s": round(time.monotonic() - t0, 1),
                "uso_por_rol": json.loads(progreso.read_text()).get("uso_por_rol", {}),
                "iteraciones": its,
            }, indent=2, ensure_ascii=False, default=str))

        r = json.loads(resultado_json.read_text())
        r["objetivo_ii"] = objetivo_ii
        r["bloque"] = spec["bloque"]
        r["fecha"] = datetime.now().isoformat(timespec="seconds")
        resultado_json.write_text(json.dumps(r, indent=2, ensure_ascii=False, default=str))
        m = r.get("metricas_hls") or {}
        estado = ("CONVERGE" if r["exito"] else
                  "ÉXITO FALSO (el Validador lo dio por bueno, la cascada no)" if r.get("convergio") else "no converge")
        print(f"  run {k:02d}: {estado} ({r['motivo_fin']}) | "
              f"{r['n_iteraciones']} iteraciones ({r.get('n_iteraciones_kernel', 0)} kernel + "
              f"{r.get('n_iteraciones_schedule', 0)} schedule) | II={m.get('II')} | "
              f"{r['t_total_s'] / 60:.0f} min", flush=True)

    print("\nHecho. Tablas: python3 comparativa.py")


if __name__ == "__main__":
    main()
