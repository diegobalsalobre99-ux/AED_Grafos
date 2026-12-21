# AED_Grafos

## Requisitos e instalación previa

Antes de compilar y ejecutar el proyecto necesitas tener instalado un **compilador de C++17**, **Python 3** y la librería **`matplotlib`**

1. **Herramientas de compilación (`g++` y `make`), Python 3, `pip` y Git:**
   ```bash
   sudo apt update
   sudo apt install -y build-essential python3 python3-pip git
   ```
2. **Librería `matplotlib` (para `scripts/graficas.py`):**
   ```bash
   python3 -m pip install matplotlib
   ```

## Estructura del repositorio

```text
.
├── data/
│   ├── prueba.txt           # Grafo pequeño de verificación (5 aeropuertos, 10 rutas)
│   ├── prueba_cfc.txt       # Grafo pequeño preparado para pruebas de CFC (4 aeropuertos, 5 rutas)
│   ├── airports.dat         # (Generado por make datos) Datos brutos de OpenFlights
│   ├── routes.dat           # (Generado por make datos) Rutas brutas de OpenFlights
│   ├── openflights.txt      # (Generado por make datos) Grafo mundial procesado
│   └── openflights_es.txt   # (Generado por make datos) Subgrafo de vuelos internos de España
├── results/
│   ├── tiempos.csv          # Tiempos de ejecución de cada algoritmo
│   ├── rutas_mad.csv        # Comparativa BPA vs. Dijkstra desde MAD
│   ├── tiempos.png          # Gráfica de tiempos (escala logarítmica)
│   ├── km_extra.png         # Histograma de km de más al minimizar vuelos
│   └── escalas_extra.png    # Barras de escalas extra al minimizar distancia
├── scripts/
│   ├── preparar_datos.py    # Descarga y limpieza de OpenFlights + distancia Haversine
│   └── graficas.py          # Generación de las gráficas PNG con matplotlib
├── src/
│   ├── grafo.h              # Declaración de la clase Grafo y estructuras auxiliares
│   ├── grafo.cpp            # Implementación de carga y algoritmos de grafos
│   └── main.cpp             # Pruebas de verificación y ejecución de los experimentos
├── CMakeLists.txt           # Configuración alternativa para compilar con CMake / CLion
├── Makefile                 # Automatización de descarga, compilación, ejecución y gráficas
└── README.md
```

## Cómo ejecutar el proyecto

Sitúate siempre en la **raíz del repositorio**.

### Opción A: todo el flujo en un solo comando
```bash
make todo
```
Descarga y genera los datasets, compila `./grafos` (`-std=c++17 -Wall -O2`), ejecuta los experimentos y crea las gráficas en `results/`.

### Opción B: paso a paso con `Makefile`
```bash
make datos      # Descarga OpenFlights y genera openflights.txt y openflights_es.txt
make            # Compila ./grafos (equivale a make all o make grafos)
make ejecutar   # Ejecuta ./grafos (compila antes si hace falta) y crea los CSV
make graficas   # Genera las tres imágenes PNG en results/
make clean      # Borra ./grafos y los ficheros descargados/generados en data/
```
