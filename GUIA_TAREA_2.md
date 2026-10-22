# Guía de trabajo — Tarea 2 de Algoritmos y Complejidad

Esta guía reordena y explica en lenguaje directo el enunciado de `assignment_statement/`, las indicaciones de `report/` y el material inicial de `code/`. **El enunciado oficial y los avisos en aula.usm.cl tienen prioridad** si se publica una corrección. Aquí no se desarrolla ninguno de los algoritmos ni se presentan resultados de la tarea.

## 1. Qué se busca hacer

El trabajo es **individual**. Hay que estudiar un problema de caminos en una grilla con tres enfoques en C++: fuerza bruta, programación dinámica y greedy. Los dos primeros buscan el mejor puntaje posible; el tercero sigue una regla local fija. Después se comparan tiempo, memoria y calidad de las soluciones, se generan gráficos con Python y se redacta un mini-informe en LaTeX.

La entrega indicada es un **`.zip` con todo el proyecto** (código, informe, datos, gráficos, etc.) en **aula.usm.cl**. La fecha que figura en `assignment_statement/assignment.tex` es el **23 de noviembre de 2026**; conviene confirmar en aula que no haya cambios posteriores.

## 2. Entender primero el problema

- La grilla tiene `N` filas y `M` columnas. Se parte en `(1,1)` con `V` vidas y se debe llegar a `(N,M)`.
- Solo se puede avanzar a la **derecha (`R`)** o **hacia abajo (`D`)**. Un camino completo tiene exactamente `M−1` movimientos `R` y `N−1` movimientos `D`.
- Celda normal (`1`): aporta su valor entero, que puede ser positivo, cero o negativo. **La celda inicial también cuenta en el puntaje**.
- Muralla (`0`): no se puede atravesar.
- Mina (`−1`): al entrar, resta **una vida** y **`P` puntos**. Si las vidas llegan a cero, el camino es inválido. El valor escrito para una mina se ignora.
- El objetivo de los métodos exactos es maximizar el **puntaje total de un camino válido**. En los casos suministrados se garantizan inicio y meta normales y al menos un camino válido; greedy aun así puede fallar.

Cada algoritmo debe informar puntaje, camino y vidas restantes, o `SIN SOLUCION` si no encontró un camino válido. El criterio de desempate entre caminos óptimos **no está especificado** para fuerza bruta y programación dinámica; sí se exige que coincidan sus **puntajes** cuando ambos se ejecutan.

## 3. Ruta de desarrollo sugerida

### Paso 1 — Revisar el material y preparar el proyecto

Lee el enunciado en `assignment_statement/assignment.pdf` o en sus fuentes `.tex`, identifica la estructura de `code/grid_pathfinding/` y revisa el formato de una entrada pequeña. La plantilla ya trae las firmas de funciones en `grid_pathfinding.cpp`, pero el programa principal, los tres archivos de algoritmos y el `makefile` están sin implementar. El generador de grillas ya contiene código; el generador de gráficos es todavía un esqueleto.

Decide y documenta cómo representarás una grilla, un resultado válido y uno fallido, cómo leerás archivos y cómo comprobarás puntajes y vidas. Antes de programar, ten presentes los casos con valores negativos, minas, murallas y callejones sin salida.

### Paso 2 — Leer entradas y definir salidas

Cada archivo `code/grid_pathfinding/data/grid_input/{n}_{m}_{t}_{d}_{s}.txt` contiene:

1. Primera línea: `N M V P`.
2. Siguientes `N` líneas: `M` identificadores de tipo por línea (`1`, `0`, `-1`).
3. Siguientes `N` líneas: `M` valores por línea. Los valores de murallas y minas aparecen como `0` y se ignoran.

Por cada algoritmo ejecutado, la salida va en `code/grid_pathfinding/data/grid_output/{n}_{m}_{t}_{d}_{s}_{a}_out.txt`, donde `a` es `bruteforce`, `dp` o `greedy`. Debe tener tres líneas: **puntaje**, **secuencia de movimientos** y **vidas restantes**. Si falla, debe tener solo `SIN SOLUCION`. La secuencia de un camino completo mide `N+M−2` caracteres.

### Paso 3 — Implementar y comprobar los tres enfoques

1. **Fuerza bruta** (`algorithms/brute_force.cpp`): enumerar exhaustivamente los caminos. Se puede detener una rama al chocar con una muralla o quedarse sin vidas. No usar memorización ni otras podas, como límites sobre el puntaje. Ejecutarla **solo si `N+M ≤ 32`**.
2. **Programación dinámica** (`algorithms/dynamic_programming.cpp`): obtener el óptimo considerando las **vidas restantes como parte del estado**. Se admite enfoque top-down o bottom-up; se debe reconstruir el camino óptimo.
3. **Greedy** (`algorithms/greedy.cpp`): en cada posición, mirar únicamente la celda de la derecha y la de abajo. Descartar murallas y minas si solo queda una vida. Comparar la ganancia inmediata: valor de la celda normal o `−P` de una mina. Elegir la mayor y, en empate, **derecha**. Si no hay candidata segura, devolver `SIN SOLUCION`. No cambiar esta regla para anticipar callejones sin salida.

Valida el formato del resultado, que el camino respete los movimientos permitidos y que puntaje y vidas concuerden con las celdas visitadas. Cuando ambos métodos exactos se ejecuten, comprueba rigurosamente en el programa principal que sus **puntajes** sean iguales.

### Paso 4 — Automatizar experimentos y mediciones

Completa `grid_pathfinding.cpp` y el `makefile` para procesar sistemáticamente las instancias, ejecutar los algoritmos que correspondan y guardar las salidas. Registra por instancia y algoritmo **tiempo de ejecución, consumo de memoria y puntaje** (o indicador de falla) en archivos de texto bajo `code/grid_pathfinding/data/measurements/`. Documenta las unidades y cómo se midió la memoria para que los resultados sean reproducibles.

Para los casos donde greedy sí llega a la meta, calcula la **brecha** `Δ = puntaje óptimo − puntaje greedy` (no negativa). Calcula también la **tasa de falla** como proporción de casos donde greedy devuelve `SIN SOLUCION`, indicando claramente el grupo de casos usado como denominador. No uses la razón porcentual de puntajes: estos pueden ser cero o negativos.

### Paso 5 — Usar los casos de prueba y generar gráficos

El conjunto descrito en el enunciado combina `N ∈ {4, 8, 16, 64, 256, 1024}`, `M ∈ {N, 2N}`, cuatro tipos de grilla (`libre`, `murallas`, `minas`, `mixta`), dos dominios (`D10`, `D1000`) y tres muestras (`a`, `b`, `c`). Todas usan `V=3`; para `D10` se usa `P=10` y para `D1000`, `P=1000`. En las grillas con obstáculos se ubican `K=⌊√(N·M)⌋` murallas, minas o ambas según el tipo. El repositorio local **solo trae una parte de las entradas, de tamaños 4×4 y 4×8**; `scripts/grid_generator.py` permite generar las demás. Documenta la semilla si regeneras casos para facilitar la reproducción.

Completa `scripts/plot_generator.py` para leer las mediciones y guardar **PNG** en `code/grid_pathfinding/data/plots/`. Se esperan comparaciones de tiempo frente a tamaño, memoria, brecha `Δ` y tasa de falla de greedy. La fuerza bruta aparecerá únicamente en tamaños permitidos.

### Paso 6 — Documentar y redactar el mini-informe

Completa `code/README.md` con la forma de compilar, ejecutar, reproducir mediciones y generar gráficos. Al inicio de cada fuente, deja las referencias consultadas y las decisiones de diseño. Cita cualquier código, idea o contenido externo **en el lugar donde se utiliza** y detalla material adicional al visto en clases.

Usa la plantilla de `report/`: completa `author.tex` con tus datos; escribe en `sections/introduccion.tex`, `experiment_intro.tex`, `experiment_results.tex` y `conclusions.tex`; agrega fuentes a `references.bib` si corresponde. Su README pide **no modificar** `preamble.tex` ni `report.tex`, y sustituir las figuras de ejemplo por las generadas. La introducción y la conclusión admiten hasta **¼ de página cada una**; el entorno experimental, **½ página**; resultados y análisis, **4 páginas** como máximo.

En el informe describe equipo y software usados, presenta tablas y gráficos citados en el texto, relaciona tiempo y memoria observados con la complejidad teórica, y discute la brecha y la tasa de falla de greedy por tamaño, tipo y dominio de grilla. Las figuras deben provenir del script y de las mediciones entregadas, de modo que se puedan reproducir.

### Paso 7 — Revisar y entregar

Antes de crear el `.zip`, comprueba que el proyecto se pueda compilar y ejecutar según tu README, que estén las salidas y mediciones necesarias, que los gráficos se regeneren desde los datos, y que el PDF del informe muestre correctamente tablas, figuras, citas y datos personales. Incluye número de tarea, ramo, semestre, nombre y rol en la entrega. Sube el `.zip` por aula antes del plazo vigente. El enunciado advierte que pueden llamar a interrogación y que no presentarse sin justificación previa implica nota 0.

## 4. Aclaraciones sobre la plantilla recibida

- `code/README.md` todavía menciona **multiplicación de matrices** y **ordenamiento**: son restos de una plantilla; el problema de esta tarea es **grid pathfinding**.
- `report/sections/introduccion.tex` pide hablar de ordenamiento y matrices, y `experiment_results.tex` señala rutas de gráficos de esos problemas. Son instrucciones genéricas desactualizadas para esta tarea; reemplaza ese contenido al redactar, siguiendo el enunciado de Tarea 2 y las rutas `code/grid_pathfinding/data/plots/`.
- `report/author.tex` trae un **nombre y rol de ejemplo** y una fecha de **9 de abril de 2026**, distinta de la del enunciado. Sustitúyelos por tus datos y la fecha oficial vigente.
- Las carpetas `grid_output/`, `measurements/` y `plots/` ya existen, aunque sus archivos aún no estén generados. Los archivos vacíos de algoritmos y `makefile` son puntos de partida, no soluciones.

## 5. Fuentes internas consultadas

Enunciado: `assignment_statement/assignment.tex` y `assignment_statement/sections/`. Plantilla e indicaciones del informe: `report/README.md`, `report/author.tex` y `report/sections/`. Código y datos iniciales: `code/README.md`, `code/grid_pathfinding/`, `scripts/grid_generator.py` y ejemplos de `data/grid_input/`.
