# Baseline vs pipeline — fft_radix2

- **Baseline** (oneshot): Claude escribe HLS C++ directamente, sin agentes. 20 runs independientes por objetivo.
- **Pipeline**: orquestador de 3 agentes sobre Allo (cascada L1–L4), lanzado desde cero en cada run; todavía sin runs repetidos, se usa el kernel del catálogo (n=1). Mismo dispositivo y reloj objetivo (3.33 ns), mismo golden model y tolerancia.

## 1. Resumen

| Objetivo | Éxito baseline | Éxito pipeline | p (Fisher) | t_FFT µs baseline | t_FFT µs pipeline | LUT baseline | LUT pipeline | min/éxito baseline | min/éxito pipeline |
|---|---|---|---|---|---|---|---|---|---|
| II ≤ 20 | 16/20 (80 %; IC95 58–92 %) | (catálogo, n=1) | – | 324.8 [43.6–324.8] | 243.8 | 2 041 [1 951–2 309] | 16 299 | 9 | – |
| II ≤ 10 | 6/20 (30 %; IC95 15–52 %) | (catálogo, n=1) | – | 41.0 [32.8–49.6] | 125.8 | 2 493 [2 060–2 926] | 22 075 | 36 | – |
| II ≤ 5 | 4/20 (20 %; IC95 8–42 %) | (catálogo, n=1) | – | 41.1 [36.9–41.3] | 66.7 | 2 637 [2 108–36 253] | 37 624 | 66 | – |

t_FFT y LUT: mediana [P25–P75] sobre los runs con éxito. min/éxito: tiempo total de todos los runs dividido entre el número de éxitos (coste esperado de obtener un diseño válido).

## 2. Detalle por objetivo

### II ≤ 20

| Métrica | Baseline | Pipeline |
|---|---|---|
| Runs | 20 | 1 (catálogo) |
| **Éxito** (correcto + II ≤ objetivo) | **16/20 (80 %; IC95 58–92 %)** | – |
| Éxito estricto (+ timing + latencia acotada) | 5/20 (25 %; IC95 11–47 %) | – |
| Diseño final funcionalmente correcto | 20/20 (100 %; IC95 84–100 %) | – |
| Runs con algún timeout de síntesis | 15 % (3/20) | – |
| Éxitos que no cierran timing | 10/16 | 0/1 |
| II (éxitos) | 14 [2–14] | 20 |
| Latencia, ciclos (éxitos) | 73 741 [13 100–73 741] | 73 205 |
| Reloj estimado, ns (éxitos) | 4.405 [2.419–4.405] | 2.846 |
| **t_FFT, µs (éxitos)** | 324.8 [43.6–324.8] | 243.8 |
| Mejor t_FFT, µs | 24.7 | 243.8 |
| LUT (éxitos) | 2 041 [1 951–2 309] | 16 299 |
| FF (éxitos) | 1 666 [1 460–2 999] | 17 542 |
| DSP (éxitos) | 12 | 19 |
| BRAM (éxitos) | 6 [6–8] | 0 |
| Llamadas al LLM por run, mediana | 1 | – |
| Tokens de salida por run, mediana | 12 640 | – |
| Tiempo por run, mediana (min) | 3.3 | – |
| Tiempo total de la tanda (h) | 2.5 | – |
| Tiempo esperado por éxito (min) | 9.4 | – |

### II ≤ 10

| Métrica | Baseline | Pipeline |
|---|---|---|
| Runs | 20 | 1 (catálogo) |
| **Éxito** (correcto + II ≤ objetivo) | **6/20 (30 %; IC95 15–52 %)** | – |
| Éxito estricto (+ timing + latencia acotada) | 3/20 (15 %; IC95 5–36 %) | – |
| Diseño final funcionalmente correcto | 20/20 (100 %; IC95 84–100 %) | – |
| Runs con algún timeout de síntesis | 25 % (5/20) | – |
| Éxitos que no cierran timing | 0/6 | 0/1 |
| II (éxitos) | 2 | 10 |
| Latencia, ciclos (éxitos) | 12 321 [9 863–14 881] | 37 770 |
| Reloj estimado, ns (éxitos) | 2.400 | 2.673 |
| **t_FFT, µs (éxitos)** | 41.0 [32.8–49.6] | 125.8 |
| Mejor t_FFT, µs | 24.7 | 125.8 |
| LUT (éxitos) | 2 493 [2 060–2 926] | 22 075 |
| FF (éxitos) | 2 914 [2 448–3 458] | 28 526 |
| DSP (éxitos) | 12 | 38 |
| BRAM (éxitos) | 10 [7–12] | 0 |
| Llamadas al LLM por run, mediana | 1 | – |
| Tokens de salida por run, mediana | 14 124 | – |
| Tiempo por run, mediana (min) | 3.5 | – |
| Tiempo total de la tanda (h) | 3.6 | – |
| Tiempo esperado por éxito (min) | 35.9 | – |

### II ≤ 5

| Métrica | Baseline | Pipeline |
|---|---|---|
| Runs | 20 | 1 (catálogo) |
| **Éxito** (correcto + II ≤ objetivo) | **4/20 (20 %; IC95 8–42 %)** | – |
| Éxito estricto (+ timing + latencia acotada) | 4/20 (20 %; IC95 8–42 %) | – |
| Diseño final funcionalmente correcto | 20/20 (100 %; IC95 84–100 %) | – |
| Runs con algún timeout de síntesis | 30 % (6/20) | – |
| Éxitos que no cierran timing | 0/4 | 0/1 |
| II (éxitos) | 2 [2–2] | 5 |
| Latencia, ciclos (éxitos) | 12 329 [11 093–12 393] | 20 032 |
| Reloj estimado, ns (éxitos) | 2.400 [2.400–2.405] | 2.633 |
| **t_FFT, µs (éxitos)** | 41.1 [36.9–41.3] | 66.7 |
| Mejor t_FFT, µs | 24.7 | 66.7 |
| LUT (éxitos) | 2 637 [2 108–36 253] | 37 624 |
| FF (éxitos) | 3 514 [2 807–81 693] | 46 981 |
| DSP (éxitos) | 18 [12–24] | 76 |
| BRAM (éxitos) | 7 [6–9] | 0 |
| Llamadas al LLM por run, mediana | 1 | – |
| Tokens de salida por run, mediana | 12 986 | – |
| Tiempo por run, mediana (min) | 3.7 | – |
| Tiempo total de la tanda (h) | 4.4 | – |
| Tiempo esperado por éxito (min) | 66.0 | – |

## 4. ¿El objetivo de II guía el diseño?

Si el objetivo condujera el diseño, la latencia debería bajar al endurecerlo. Se miran todos los diseños con métricas de síntesis, hayan cumplido o no el objetivo.

| Métrica | II ≤ 20 | II ≤ 10 | II ≤ 5 |
|---|---|---|---|
| Baseline: latencia, mediana [IQR] | 73 741 [23 952–73 741] | 73 741 [43 030–75 288] | 73 741 [12 565–73 742] |
| Baseline: t_FFT µs, mediana [IQR] | 324.8 [94.9–324.8] | 324.8 [180.2–338.0] | 324.8 [41.8–324.8] |
| Baseline: diseño más repetido (II, reloj) y frecuencia | II=14, 4.405 ns: 9/20 | II=14, 4.405 ns: 6/20 | II=14, 4.405 ns: 10/20 |
| Pipeline (catálogo): t_FFT µs | 243.8 | 125.8 | 66.7 |

## Definiciones y advertencias

- **Éxito**: diseño correcto contra el mismo golden model y vector (|diff| < 1e-3; csim en el baseline, L2 en el pipeline) + síntesis terminada en < 30 min + peor PipelineII ≤ objetivo. Mismo criterio que L4.
- **Éxito estricto**: además reloj estimado ≤ periodo objetivo y latencia acotada por Vitis.
- **t_FFT** = latencia × max(3.33 ns, reloj estimado). Estimaciones de csynth, antes de place & route.
- El **II** es solo el del peor bucle pipelineado; por eso la comparación de rendimiento se hace con t_FFT.
- **IC95**: Wilson. **p (Fisher)**: test exacto bilateral sobre las tasas de éxito. **pass@k**: Chen et al. (2021).
- En el pipeline, las métricas se toman de la salida cruda de L4, no de lo que transcribe el Validador.
- El prompt del Generador del pipeline incluye reglas de diseño aprendidas durante el desarrollo (partición, desenrollado, recurrencias); el baseline recibe solo la spec. Es parte de la propuesta, pero conviene declararlo.

- **Asimetría**: sin runs repetidos del pipeline, su tasa de éxito y su coste no están medidos (ver evaluar_pipeline.py).
