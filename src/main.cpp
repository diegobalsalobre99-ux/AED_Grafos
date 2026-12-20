#include "grafo.h"
#include <iostream>
#include <vector>
using namespace std;

int main() {
    // ---- Prueba pequeña: prueba.txt ----
    Grafo g;
    if (!g.leerFichero("data/prueba.txt")) {
        cerr << "Error al abrir el archivo" << endl;
        return 1;
    }
    int mad = g.buscar("MAD");
    int lba = g.buscar("LBA");

    vector<int> vuelos, padre;
    g.bpa(mad, vuelos, padre);
    cout << "BPA MAD -> LBA: " << vuelos[lba] << " vuelos, camino: ";
    vector<int> c = g.camino(lba, padre);
    for(int i = 0; i < c.size(); i++) {
        cout << c[i] << " ";
    }
    cout << endl;

    vector<double> dist;
    g.dijkstra(mad, dist, padre);
    cout << "Dijkstra MAD -> LBA: " << dist[lba] << " km, camino: ";
    c = g.camino(lba, padre);
    for (int i = 0; i < c.size(); i++) {
        cout << c[i] << " ";
    }
    cout << endl;

    vector<vector<double>> tabla;
    g.floyd(tabla);
    cout << "Floyd MAD -> LBA: " << tabla[mad][lba] << " km" << endl;

    // ---- Datos reales: mundo ----
    Grafo mundo;
    mundo.leerFichero("data/openflights.txt");
    mad = mundo.buscar("MAD");
    int syd = mundo.buscar("SYD");
    mundo.bpa(mad, vuelos, padre);
    mundo.dijkstra(mad, dist, padre);
    cout << "Mundo MAD -> SYD: " << vuelos[syd] << " vuelos, " << dist[syd] << " km" << endl;

    return 0;
}