CXX := g++
CXXFLAGS := -std=c++17 -Wall -O2
PROGRAMA := grafos
FUENTES := src/main.cpp src/grafo.cpp

.PHONY: all datos ejecutar graficas todo clean

all: $(PROGRAMA)

$(PROGRAMA): $(FUENTES) src/grafo.h
	$(CXX) $(CXXFLAGS) $(FUENTES) -o $(PROGRAMA)

datos:
	python3 scripts/preparar_datos.py

ejecutar: $(PROGRAMA)
	./$(PROGRAMA)

graficas:
	python3 scripts/graficas.py

todo: datos ejecutar graficas

clean:
	rm -f $(PROGRAMA)
	rm -f data/airports.dat data/routes.dat data/openflights.txt data/openflights_es.txt