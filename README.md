# Simulador en C++ de mecanismos de asignación de archivos

Simula la gestión del almacenamiento secundario mediante tres mecanismos de asignación de archivos: **contigua**, **enlazada** e **indexada**.

**Integrantes:** Diego Valenzuela, Oscar Gutiérrez.

---

## Compilación

```bash
make
```

Se compila con:

```
g++ -Wall -Wextra -std=c++17 -lpthread
```

Para limpiar: `make clean`

## Ejecución

```bash
./simulador
```

El programa pide por entrada estándar:

| Parámetro | Unidad | Restricción |
|---|---|---|
| Tamaño del disco | MB | > 0 |
| Tamaño de bloque | KB | potencia de 2, menor que el disco; el disco debe quedar con entre 8 y 20.000.000 bloques |
| Mecanismo | 0 / 1 / 2 o nombre | 0 = contigua, 1 = enlazada, 2 = indexada |
| Tamaño mínimo de archivo | KB | > 0 |
| Tamaño máximo de archivo | KB | >= mínimo, <= tamaño del disco |

Ejemplo usado en el video de demostración: disco de **10 MB**, bloques de
**4 KB**, archivos entre **50 y 500 KB**.

## Qué hace la simulación

| Momento | Evento |
|---|---|
| cada 2 s | Se crea un archivo de tamaño aleatorio dentro del rango |
| desde el segundo 30, cada 5 s | Se elimina un archivo aleatorio y se liberan sus bloques |
| desde el segundo 30, cada 5 s | Se accede a una posición lógica aleatoria y se muestra el bloque físico y el costo en accesos |
| al no poder crear un archivo | Termina la simulación y se imprimen las estadísticas |

## Estructura del código

| Archivo | Contenido |
|---|---|
| `main.cpp` | Punto de entrada del programa |
| `entrada.cpp` | Ingreso de parámetros y validación |
| `disco.cpp` | Disco lógico, mapa de bloques, huecos, fragmentación |
| `asignacion.hpp` | Interfaz común de los tres mecanismos |
| `contigua.cpp` | Asignación contigua |
| `enlazada.cpp` | Asignación enlazada |
| `indexada.cpp` | Asignación indexada |
| `simulacion.cpp` | Reloj, creación, eliminación y acceso lógico |
| `estadisticas.cpp` | Informe final |

## Decisiones de diseño

1. **Reloj de un solo hilo.** La simulación usa un loop con `std::this_thread::sleep_for(1s)` y
   contadores por módulo en vez de hilos. El enunciado no exige concurrencia
   y así no existen condiciones de carrera sobre el mapa de bloques.

2. **Tamaño de puntero: 4 bytes** (`TAM_PUNTERO` en `disco.hpp`). En la
   asignación enlazada cada bloque reserva ese espacio para el puntero al
   bloque siguiente, por lo que el espacio útil por bloque es
   `tam_bloque - 4`. Esto hace que un mismo archivo requiera más bloques que
   en los otros dos mecanismos.

3. **Bloque índice de un solo nivel.** En la asignación indexada el archivo
   consume sus bloques de datos **más un bloque índice**. Un bloque índice
   almacena `tam_bloque / 4` punteros; si un archivo necesita más bloques que
   eso, no se puede crear.

4. **First fit en la asignación contigua.** Se toma el primer hueco contiguo
   suficientemente grande. Es la estrategia más simple y rápida: recorre el
   mapa una sola vez y se detiene en el primer hueco que sirve.

5. **Fragmentación externa.** Se calcula como
   `1 - (mayor_hueco_libre / total_bloques_libres)`. Vale 0 cuando todo el
   espacio libre es contiguo y tiende a 1 cuando está muy repartido. Solo
   bloquea la creación en el mecanismo contiguo.

6. **Mapa final limitado a 4096 bloques.** El mapa dibuja un carácter por
   bloque en filas de 64, por lo que en discos con muchos bloques generaba
   miles de líneas que desplazaban las estadísticas fuera de la terminal.
   Por eso solo se muestra cuando el disco tiene hasta 4096 bloques, que
   equivalen a 64 líneas. En discos más grandes se informa que se omitió,
   ya que la misma información queda en las estadísticas: bloques ocupados,
   huecos libres y mayor hueco contiguo.

## Costo de acceso por mecanismo

| Mecanismo | Accesos para llegar al bloque i | Por qué |
|---|---|---|
| Contigua | 1 | `inicio + i`, cálculo directo |
| Enlazada | i + 1 | hay que recorrer la cadena desde el primer bloque |
| Indexada | 2 | bloque índice + bloque de datos |


## Estadísticas finales

Al terminar la simulación se muestra:

| Estadística | Qué significa |
|---|---|
| Motivo de término | Si se acabó el espacio o si la fragmentación externa impidió crear el archivo (solo en contigua) |
| Creados / eliminados / en disco | Cantidad de archivos durante toda la simulación |
| Utilización | Bloques ocupados sobre el total de bloques |
| Fragmentación externa | `1 - mayor_hueco / bloques_libres`, al terminar, promedio (medida cada segundo) y máxima |
| Promedio de accesos | Total de accesos a bloques dividido por la cantidad de accesos simulados |
| Mapa final | `#` = bloque ocupado, `.` = bloque libre; se muestra en discos de hasta 4096 bloques |

## Video de demostración

https://www.youtube.com/@DiegoValenzuela-n7h
