*Este proyecto ha sido creado como parte del currículo de 42 por alopez-t, alluther.*

# Push_swap

Push_swap es un proyecto algorítmico fundamental de la escuela 42 cuyo objetivo es ordenar un conjunto de enteros únicos en una pila (`Stack A`) utilizando una pila auxiliar (`Stack B`) y un repertorio limitado de operaciones sobre pilas, minimizando la cantidad total de movimientos ejecutados.

---

## Índice
- [Descripción](#descripción)
- [Estructura del Proyecto](#estructura-del-proyecto)
- [Instrucciones](#instrucciones)
  - [Compilación](#compilación)
  - [Ejecución de Push_swap](#ejecución-de-push_swap)
  - [Banderas (Flags) Disponibles](#banderas-flags-disponibles)
  - [Ejecución del Checker (Bonus)](#ejecución-del-checker-bonus)
- [Explicación y Justificación de los Algoritmos](#explicación-y-justificación-de-los-algoritmos)
  - [1. Indexación previa](#1-indexación-previa)
  - [2. Métrica de Desorden (Compute Disorder)](#2-métrica-de-desorden-compute-disorder)
  - [3. Algoritmo Simple (N ≤ 5)](#3-algoritmo-simple-n--5)
  - [4. Algoritmo Medium (Chunk Sort / Bloques)](#4-algoritmo-medium-chunk-sort--bloques)
  - [5. Algoritmo Complex (Radix Sort Binario)](#5-algoritmo-complex-radix-sort-binario)
  - [6. Enrutamiento Adaptativo](#6-enrutamiento-adaptativo)
- [Operaciones de la Pila](#operaciones-de-la-pila)
- [Recursos y Uso de IA](#recursos-y-uso-de-ia)

---

## Descripción

El proyecto consiste en dos programas principales:
1. **`push_swap`**: Calcula y escribe en la salida estándar la secuencia más corta de instrucciones necesarias para ordenar los números enteros recibidos como argumentos en orden ascendente en la pila `A`.
2. **`checker` (Bonus)**: Lee las instrucciones generadas por `push_swap` (o introducidas manualmente) desde la entrada estándar, las ejecuta sobre las pilas y valida si la pila `A` queda correctamente ordenada y la pila `B` vacía, respondiendo `OK` o `KO`.

### Restricciones
- Solo se permite el uso de enteros válidos dentro del rango de un entero con signo de 32 bits (`[-2147483648, 2147483647]`).
- No se permiten números duplicados.
- En caso de argumentos inválidos, desbordamientos o sintaxis incorrecta, el programa muestra `Error\n` en la salida estándar de errores (`stderr` / fd 2).

---

## Estructura del Proyecto

El código fuente se organiza de forma modular y estricta bajo la **Norminette de 42**:

```
.
├── Makefile                # Reglas de compilación y enlace
├── includes/               # Cabeceras principales
│   ├── push_swap.h         # Prototipos, structs y macros de push_swap
│   └── checker.h           # Prototipos y tipos para el checker bonus
├── srcs/                   # Código fuente principal
│   ├── main.c              # Punto de entrada y orquestador
│   ├── parsing/            # Validación de argumentos, tratamiento de espacios y atoi
│   ├── stack/              # Manejo de la lista circular, memoria, utilidades y benchmark
│   ├── moves/              # Implementación de las operaciones canónicas (sa, pb, ra, etc.)
│   └── algorithms/         # Algoritmos de ordenación (simple, three, medium, complex, adaptative)
├── bonus/                  # Implementación del verificador checker
│   ├── checker.c           # Orquestador del checker bonus
│   ├── execute_op.c        # Intérprete y ejecutor de operaciones leídas
│   └── moves_bonus/        # Operaciones silenciosas para el checker
└── libft/                  # Biblioteca modular (Libft, ft_printf, get_next_line)
```

---

## Instrucciones

### Compilación

El proyecto incluye un `Makefile` con todas las reglas exigidas:

```bash
# Compilar el ejecutable principal push_swap
make

# Compilar el programa bonus checker
make bonus

# Recompilar completamente desde cero
make re

# Limpiar archivos objeto temporales
make clean

# Limpiar archivos objeto y ejecutables
make fclean
```

### Ejecución de Push_swap

```bash
# Ejecución estándar
./push_swap 2 1 3 6 5 8

# Con valores negativos y positivos
./push_swap -50 42 0 -100 25

# Redirigiendo a un contador de líneas de comandos
./push_swap 5 2 3 1 4 | wc -l
```

### Banderas (Flags) Disponibles

Push_swap cuenta con banderas opcionales que permiten inspeccionar o forzar estrategias específicas de ordenación:

| Bandera | Descripción |
| :--- | :--- |
| *(sin bandera)* | **Adaptativo por defecto**: analiza el tamaño y desorden para elegir la mejor estrategia. |
| `--simple` | Fuerza el uso del algoritmo de inserción simple. |
| `--medium` | Fuerza el algoritmo de ordenación por bloques / ventanas (`Chunk Sort`). |
| `--complex` | Fuerza el algoritmo Radix Sort binario. |
| `--adaptative` | Ejecuta explícitamente el seleccionador heurístico adaptativo. |
| `--bench` | Imprime estadísticas detalladas del conteo de cada movimiento ejecutado. |

**Ejemplo con `--bench`:**
```bash
./push_swap --bench 3 2 1
```
*Salida:*
```
ra
sa
Algorithm: ADAPTATIVE
sa = 1		sb = 0		ss = 0
pa = 0		pb = 0
ra = 1		rb = 0		rr = 0
rra = 0		rrb = 0		rrr = 0
```

### Ejecución del Checker (Bonus)

El verificador `checker` comprueba si el conjunto de operaciones ordena la lista:

```bash
# Canalización directa (pipe)
ARG="4 67 3 87 23"; ./push_swap $ARG | ./checker $ARG
# Salida esperada: OK

# Caso con orden erróneo introducido manualmente
./checker 3 2 1
ra
# (Ctrl + D para enviar EOF)
# Salida esperada: KO

# Caso de error en parámetros
./checker 1 2 abc
# Salida esperada en stderr: Error
```

---

## Explicación y Justificación de los Algoritmos

El reto de `push_swap` es la eficiencia en cantidad de movimientos. Ningún algoritmo único es óptimo para todos los tamaños de entrada, por lo que se diseñó un sistema multialgorítmico segmentado:

### 1. Indexación previa
Antes de ordenar, el programa asigna a cada nodo un índice normalizado de `0` a `N - 1` de menor a mayor valor. Esto desacopla el algoritmo del rango absoluto de los números (ej. `[-2147483648, 2147483647]` pasa a ser simplemente `[0, 1]`), permitiendo manipular índices contiguos y facilitando operaciones a nivel de bits.

### 2. Métrica de Desorden (`compute_disorder`)
Se implementó una función que evalúa la proporción de inversiones existentes en la pila frente al total posible de pares:
$$\text{Disorder} = \frac{\text{Número de inversiones}}{\frac{N(N - 1)}{2}}$$
Permite identificar si una lista ya está parcialmente ordenada (desorden < 0.2), moderadamente desordenada o totalmente invertida, sirviendo de base para la toma de decisiones heurísticas.

### 3. Algoritmo Simple ($N \le 5$)
Para listas pequeñas, los algoritmos complejos añaden una sobrecarga innecesaria:
- **$N = 2$:** Una simple comparación; si el primer elemento es mayor que el segundo, se ejecuta `sa`.
- **$N = 3$ (`sort_three`):** Se resuelven las 5 permutaciones desordenadas posibles en un máximo de **2 movimientos** evaluando los tres elementos con combinaciones de `ra`, `rra` y `sa`.
- **$N = 4$ y $N = 5$ (`sort_simple`):** Se localizan los elementos con los índices menores (`0` y `1`) y se envían a la pila `B` calculando si es más económico rotar hacia adelante (`ra`) o hacia atrás (`rra`). Una vez quedan 3 elementos en `A`, se ordenan con `sort_three` y se devuelven los elementos de `B` con `pa`. Cumple holgadamente el requisito de la escuela de ordenar 5 números en **menos de 12 movimientos**.

### 4. Algoritmo Medium (Chunk Sort / Bloques)
Para tamaños intermedios o listas moderadamente desordenadas:
- Se divide la pila en bloques de tamaño dinámico calculado mediante $\sqrt{N}$.
- Se transfieren elementos de la pila `A` a la pila `B` si su índice pertenece al bloque actual (`current_max`). Si no, se rota la pila `A` hacia el candidato más cercano.
- Una vez todos los números están distribuidos en `B`, se extrae sucesivamente el elemento máximo de `B` hacia `A`, calculando si se encuentra en la mitad superior (`rb`) o inferior (`rrb`).
- **Justificación:** Al agrupar los datos en rangos reducidos, la búsqueda del máximo en la fase de retorno minimiza drásticamente las rotaciones completas de la pila.

### 5. Algoritmo Complex (Radix Sort Binario)
Diseñado para conjuntos grandes ($100$ y $500$ números):
- Aprovecha los índices contiguos de `0` a `N - 1`.
- Para cada posición de bit $i$ (desde `0` hasta $\lceil\log_2 N\rceil - 1$):
  - Se recorren todos los elementos de la pila `A`:
    - Si el bit $i$-ésimo del índice es `0`, el número se envía a la pila `B` (`pb`).
    - Si el bit $i$-ésimo es `1`, el número se mantiene en `A` rotándolo (`ra`).
  - Al completar la pasada, se devuelven todos los elementos de `B` a `A` (`pa`).
- **Justificación:** Es un algoritmo no comparativo con una complejidad estrictamente determinista de $O(N \cdot B)$ (donde $B$ es el número de bits, $B \le 9$ para $N=500$). No tiene casos desfavorables catastróficos y garantiza un comportamiento predecible y consistente.

### 6. Enrutamiento Adaptativo
El módulo `sort_adaptative` une todas las estrategias:
- Si $N \le 5 \rightarrow$ Invoca directamente `sort_simple`.
- Si $N > 5$:
  - Si el desorden es bajo ($< 0.2$) $\rightarrow$ Inserción dirigida.
  - Si el desorden es medio ($< 0.5$) $\rightarrow$ Chunk Sort.
  - Si el desorden es alto ($\ge 0.5$) $\rightarrow$ Radix Sort.

---

## Operaciones de la Pila

| Instrucción | Operación | Explicación |
| :--- | :--- | :--- |
| `sa` | Swap A | Intercambia los dos primeros elementos en la cima de la pila A. |
| `sb` | Swap B | Intercambia los dos primeros elementos en la cima de la pila B. |
| `ss` | Swap A + B | Ejecuta `sa` y `sb` simultáneamente. |
| `pa` | Push A | Mueve el elemento en la cima de B a la cima de A. |
| `pb` | Push B | Mueve el elemento en la cima de A a la cima de B. |
| `ra` | Rotate A | Desplaza todos los elementos de A una posición hacia arriba (el primero pasa a ser el último). |
| `rb` | Rotate B | Desplaza todos los elementos de B una posición hacia arriba. |
| `rr` | Rotate A + B | Ejecuta `ra` y `rb` simultáneamente. |
| `rra` | Reverse Rotate A | Desplaza todos los elementos de A una posición hacia abajo (el último pasa a ser el primero). |
| `rrb` | Reverse Rotate B | Desplaza todos los elementos de B una posición hacia abajo. |
| `rrr` | Rev Rotate A + B | Ejecuta `rra` y `rrb` simultáneamente. |

---

## Recursos y Uso de IA

### Bibliografía y Referencias
- [Hoja de trucos Big-O (FreeCodeCamp)](https://www.freecodecamp.org/espanol/news/hoja-de-trucos-big-o/)
- [Big-O Notation Guide (Superlative Guide)](https://superlative.guide/big-o-notation/)
- [Big-O Cheat Sheet](https://www.bigocheatsheet.com/)
- [Sorting Algorithms (GeeksforGeeks)](https://www.geeksforgeeks.org/dsa/sorting-algorithms/)
- [Sorting Algorithm (Wikipedia)](https://en.wikipedia.org/wiki/Sorting_algorithm)
- [Comparison Sort (Wikipedia)](https://en.wikipedia.org/wiki/Comparison_sort)
- [Analysis of Algorithms (Wikipedia)](https://en.wikipedia.org/wiki/Analysis_of_algorithms)
- [Insertion Sort (alg0.dev)](https://alg0.dev/es/insertion-sort/)
- [Quicksort (Wikipedia)](https://en.wikipedia.org/wiki/Quicksort)
- [Algoritmo de mezcla / Merge (ConClase)](https://conclase.net/blog/item/mezcla)
- [Sorting Visualization (VisuAlgo)](https://visualgo.net/en/sorting?slide=1)
- [List Abstract Data Type (Wikipedia)](https://en.wikipedia.org/wiki/List_(abstract_data_type))
- [Sort a Stack using Recursion (GeeksforGeeks)](https://www.geeksforgeeks.org/dsa/sort-a-stack-using-recursion/)
- [Program to check if an array is sorted (GeeksforGeeks)](https://www.geeksforgeeks.org/dsa/program-check-array-sorted-not-iterative-recursive/)
- *Introduction to Algorithms* (CLRS) — Cormen, Leiserson, Rivest, Stein.
- Especificación oficial de la escuela 42 para el proyecto *push_swap*.

### Declaración de Uso de Inteligencia Artificial (IA)
En conformidad con las directrices de 42 sobre el uso responsable y transparente de asistentes de IA:
- **Refactorización y arquitectura modular:** Asistencia en la reorganización del árbol de carpetas (`srcs/parsing/`, `srcs/stack/`, `srcs/moves/`, `srcs/algorithms/`, `includes/`) y en la actualización del `Makefile` y de la cabecera `push_swap.h` para el cumplimiento íntegro de la **Norminette**.
- **Pruebas y verificación:** Generación de scripts de prueba automatizados sobre rangos de números aleatorios y verificación del pipeline entre `push_swap` y `checker`.
