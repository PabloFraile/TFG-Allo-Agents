# Comandos ejecución

## 1. Pipeline

`orchestrator.py` solo acepta un argumento: la ruta de la spec. El `objetivo_ii` se lee de la spec; no hay opción `--objetivo-ii`.

```bash
cd ~/TFG/src/agentes
python3 -u orchestrator.py                                   # FFT radix-2 (spec_example.yaml)
python3 -u orchestrator.py ../../specs/spec_fft_radix4.yaml  # FFT radix-4
```

En segundo plano (corridas largas):

```bash
cd ~/TFG/src/agentes
LOG=salida_$(date +%Y%m%d_%H%M).log
nohup python3 -u orchestrator.py ../../specs/spec_fft_radix4.yaml > "$LOG" 2>&1 & disown
tail -f "$LOG"
```

El resultado se guarda en `results/catalogo/<bloque>.json` y **se sobreescribe** en cada éxito. Cópialo a `<bloque>_ii<N>.json` antes de la siguiente corrida: es el nombre que leen `resumir.py` y `comparativa.py`.

## 2. Baseline

```bash
cd ~/TFG/baseline
python3 -u generar_baseline.py --runs 5 --objetivo-ii 10                    # pass@1 (oneshot)
python3 -u generar_baseline.py --runs 5 --objetivo-ii 10 --modo feedback    # con lazo del compilador
python3 -u generar_baseline.py --spec ../specs/spec_fft_radix4.yaml --runs 5 --objetivo-ii 5
```

| Opción | Por defecto | Para qué |
| --- | --- | --- |
| `--spec` | `specs/spec_example.yaml` | Bloque a generar |
| `--objetivo-ii` | el de la spec | Sobrescribe el II objetivo |
| `--runs` | 5 | Runs independientes por punto |
| `--modo` | `oneshot` | `oneshot` o `feedback` |
| `--max-iter` | 6 | Intentos por run (solo `feedback`) |
| `--n-vectores` | 1 | Vectores de csim (endurece el criterio) |
| `--timeout` | 1800 s | Timeout de Vitis |
| `--conservar-proyecto` | no | No borrar `proj/` (ocupa mucho) |

Es reanudable: los runs con `resultado.json` se saltan. Si falla el SDK (cuota de Pro), el script sale con código 2 sin contar el run como fallo; relanza el mismo comando.
