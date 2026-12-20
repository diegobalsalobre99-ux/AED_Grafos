import urllib.request
import os
import csv
import math
URL_AEROPUERTOS = "https://raw.githubusercontent.com/jpatokal/openflights/2e38b7b630b1ad1341e36357ede6eb8b8247d544/data/airports.dat"
URL_RUTAS = "https://raw.githubusercontent.com/jpatokal/openflights/2e38b7b630b1ad1341e36357ede6eb8b8247d544/data/routes.dat"
if not os.path.exists("data/airports.dat"):
    urllib.request.urlretrieve(URL_AEROPUERTOS,"data/airports.dat")
    print("airports descargados")
if not os.path.exists("data/routes.dat"):
    urllib.request.urlretrieve(URL_RUTAS,"data/routes.dat")
    print("routes descargados")


aeropuertos = {}
with open("data/airports.dat", encoding="utf-8", newline="") as f:
    for fila in csv.reader(f):
        id_aero = int(fila[0])
        codigo = fila[4]                    # IATA
        if codigo == "\\N":
            codigo = fila[5]                # ICAO
        aeropuertos[id_aero] = (codigo, fila[1], float(fila[6]), float(fila[7]), fila[3])

print(len(aeropuertos), "aeropuertos leídos")

rutas = set()

with open("data/routes.dat", encoding="utf-8", newline="") as f:
    for fila in csv.reader(f):
        origen = fila[3]
        destino = fila[5]
        if origen == "\\N" or destino == "\\N":
            continue
        origen = int (origen)
        destino = int (destino)
        if origen not in aeropuertos or destino not in aeropuertos:
            continue
        if origen==destino:
            continue
        rutas.add((origen,destino))
print(len(rutas), "rutas únicas")


def haversine(lat1, lon1, lat2, lon2):
    lat1 = math.radians(lat1)
    lon1 = math.radians(lon1)
    lat2 = math.radians(lat2)
    lon2 = math.radians(lon2)
    dlat = lat2 -lat1
    dlon = lon2 - lon1
    a = math.sin(dlat / 2) ** 2 + math.cos(lat1) * math.cos(lat2) * math.sin(dlon / 2) ** 2
    return 2 * 6371 * math.asin(math.sqrt(a))

def generar(rutas, salida):
    usados = set()
    #mete todos los aeropuertos en una lista
    for (origen, destino) in rutas:
        usados.add(origen)
        usados.add(destino)
    ids_ordenados = sorted(usados)
    #asignamos un indice a cada aeropuerto
    nuevo_indice ={}
    for i in range(len(ids_ordenados)):
        nuevo_indice[ids_ordenados[i]] = i
    #escribe linea por linea cada cosa empezando primero por los datos de los aeropuertos
    with open(salida, "w", encoding="utf-8") as f:
        f.write(f"{len(ids_ordenados)}\n")
        for i in range(len(ids_ordenados)):
            codigo, nombre, lat, lon, pais = aeropuertos[ids_ordenados[i]]
            f.write(f"{i} {codigo} {lat} {lon} {nombre}\n")
    #escribe los datos de las distancias en la parte de rutas
        f.write(f"{len(rutas)}\n")
        for (origen, destino) in sorted(rutas):
            _, _, lat1, lon1, _ = aeropuertos[origen]
            _, _, lat2, lon2, _ = aeropuertos[destino]
            km = haversine(lat1, lon1, lat2, lon2)
            f.write(f"{nuevo_indice[origen]} {nuevo_indice[destino]} {round(km, 1)}\n")

    print(f"Escrito {salida}: {len(ids_ordenados)} aeropuertos, {len(rutas)} rutas")

generar(rutas, "data/openflights.txt")

rutas_es = set()
for(origen, destino) in rutas:
    if aeropuertos[origen][4]== "Spain" and aeropuertos[destino][4] == "Spain":
        rutas_es.add((origen, destino))
generar(rutas_es, "data/openflights_es.txt")