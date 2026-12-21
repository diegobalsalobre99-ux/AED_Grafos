# graficas.py - Genera las graficas de la memoria a partir de los CSV de results/
# Uso (desde la carpeta del proyecto):  py scripts/graficas.py
# Necesita matplotlib:                  py -m pip install matplotlib
import csv
import matplotlib.pyplot as plt

AZUL = "#257de0"
GRIS = "#666666"

plt.rcParams.update({"font.size": 11, "axes.spines.top": False, "axes.spines.right": False})

# ---------- 1. Tiempos de cada algoritmo ----------
nombres = []
ms = []
with open("results/tiempos.csv", encoding="utf-8") as f:
    for fila in csv.DictReader(f):
        nombres.append(fila["dataset"] + " - " + fila["algoritmo"].replace("_", " "))
        ms.append(float(fila["ms"]))

fig, ax = plt.subplots(figsize=(8, 4))
ax.barh(nombres, ms, color=AZUL, height=0.6)
ax.set_xscale("log")                                   # los tiempos van de 0,005 a 300 ms
ax.set_xlabel("Tiempo (ms, escala logarítmica)")
ax.set_title("Tiempo de cada algoritmo (media de 20 orígenes)")
ax.invert_yaxis()
for i in range(len(ms)):
    ax.text(ms[i] * 1.15, i, f"{ms[i]:.3g} ms", va="center", color=GRIS, fontsize=9)
ax.grid(axis="x", color="#dddddd", linewidth=0.5)
ax.set_axisbelow(True)
fig.tight_layout()
fig.savefig("results/tiempos.png", dpi=150)
print("Escrito results/tiempos.png")

# ---------- 2 y 3. Menos vuelos (BPA) frente a menos km (Dijkstra) desde MAD ----------
km_extra = []        # km de mas que tiene la ruta de menos vuelos
vuelos_extra = []    # vuelos de mas que tiene la ruta de menos km
with open("results/rutas_mad.csv", encoding="utf-8") as f:
    for fila in csv.DictReader(f):
        km_extra.append(float(fila["km_bpa"]) - float(fila["km_dijkstra"]))
        vuelos_extra.append(int(fila["vuelos_dijkstra"]) - int(fila["vuelos_bpa"]))

total = len(km_extra)
iguales = sum(1 for k in km_extra if k < 0.05)

# Grafica 2: histograma de los km de mas
fig, ax = plt.subplots(figsize=(8, 4))
ax.hist([k for k in km_extra if k >= 0.05], bins=40, color=AZUL, edgecolor="white", linewidth=0.5)
ax.set_xlabel("Km de más de la ruta de menos vuelos frente a la de menos km")
ax.set_ylabel("Número de destinos")
ax.set_title(f"Desde MAD: en {iguales} de {total} destinos las dos rutas miden lo mismo;\n"
             f"en el resto, la de menos vuelos es más larga (media {sum(km_extra)/total:.0f} km de más)")
ax.grid(axis="y", color="#dddddd", linewidth=0.5)
ax.set_axisbelow(True)
fig.tight_layout()
fig.savefig("results/km_extra.png", dpi=150)
print("Escrito results/km_extra.png")

# Grafica 3: cuantos vuelos de mas necesita la ruta mas corta en km
maximo = max(vuelos_extra)
valores = list(range(0, maximo + 1))
cuantos = [vuelos_extra.count(v) for v in valores]

fig, ax = plt.subplots(figsize=(8, 4))
ax.bar(valores, cuantos, color=AZUL, width=0.6)
ax.set_xticks(valores)
ax.set_xlabel("Vuelos de más de la ruta de menos km respecto a la de menos vuelos")
ax.set_ylabel("Número de destinos")
ax.set_title("Desde MAD: ¿cuántas escalas extra cuesta ir por la ruta más corta?")
for v, c in zip(valores, cuantos):
    if c > 0:
        ax.text(v, c, str(c), ha="center", va="bottom", color=GRIS, fontsize=9)
ax.grid(axis="y", color="#dddddd", linewidth=0.5)
ax.set_axisbelow(True)
fig.tight_layout()
fig.savefig("results/escalas_extra.png", dpi=150)
print("Escrito results/escalas_extra.png")