#include "grafo.h"
#include <iostream>
#include <vector>

#include <chrono>
#include <fstream>
#include <random>
using namespace std;

int main() {
    // ---- Prueba pequeña: prueba.txt ----
    cout<<"===PRUEBA PEQUENIA==="<<endl;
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
    for(size_t i = 0; i < c.size(); i++) {
        cout << c[i] << " ";
    }
    cout << endl;

    vector<double> dist;
    g.dijkstra(mad, dist, padre);
    cout << "Dijkstra MAD -> LBA: " << dist[lba] << " km, camino: ";
    c = g.camino(lba, padre);
    for (size_t i = 0; i < c.size(); i++) {
        cout << c[i] << " ";
    }
    cout << endl;

    vector<vector<double>> tabla;
    g.floyd(tabla);
    cout << "Floyd MAD -> LBA: " << tabla[mad][lba] << " km" << endl;

    // ---- Datos reales: mundo ----
    cout<<"===OPENFLIGHTS==="<<endl;
    Grafo mundo;
    mundo.leerFichero("data/openflights.txt");
    mad = mundo.buscar("MAD");
    int syd = mundo.buscar("SYD");
    mundo.bpa(mad, vuelos, padre);
    mundo.dijkstra(mad, dist, padre);
    cout << "Mundo MAD -> SYD: " << vuelos[syd] << " vuelos, " << dist[syd] << " km" << endl;

    // =====================================================
    // EXPERIMENTO 1: tiempos de cada algoritmo -> results/tiempos.csv
    // =====================================================
    Grafo espana;
    espana.leerFichero("data/openflights_es.txt");

    ofstream tiempos("results/tiempos.csv");
    tiempos << "dataset,algoritmo,aeropuertos,rutas,ms" << endl;

    // 20 origenes al azar, siempre los mismos (semilla 42) para que sea reproducible
    mt19937 azar(42);

    // BPA y Dijkstra en el mundo: media de 20 ejecuciones
    double totalBPA = 0, totalDij = 0;
    for (int r = 0; r < 20; r++) {
        int origen = azar() % mundo.numAeropuertos();

        auto inicio = chrono::high_resolution_clock::now();
        mundo.bpa(origen, vuelos, padre);
        auto fin = chrono::high_resolution_clock::now();
        totalBPA += chrono::duration<double, milli>(fin - inicio).count();

        inicio = chrono::high_resolution_clock::now();
        mundo.dijkstra(origen, dist, padre);
        fin = chrono::high_resolution_clock::now();
        totalDij += chrono::duration<double, milli>(fin - inicio).count();
    }
    tiempos << "mundo,bpa," << mundo.numAeropuertos() << "," << mundo.numRutas() << "," << totalBPA / 20 << endl;
    tiempos << "mundo,dijkstra," << mundo.numAeropuertos() << "," << mundo.numRutas() << "," << totalDij / 20 << endl;

    // BPA y Dijkstra en Espana: media de 20 ejecuciones
    totalBPA = 0;
    totalDij = 0;
    for (int r = 0; r < 20; r++) {
        int origen = azar() % espana.numAeropuertos();

        auto inicio = chrono::high_resolution_clock::now();
        espana.bpa(origen, vuelos, padre);
        auto fin = chrono::high_resolution_clock::now();
        totalBPA += chrono::duration<double, milli>(fin - inicio).count();

        inicio = chrono::high_resolution_clock::now();
        espana.dijkstra(origen, dist, padre);
        fin = chrono::high_resolution_clock::now();
        totalDij += chrono::duration<double, milli>(fin - inicio).count();
    }
    tiempos << "espana,bpa," << espana.numAeropuertos() << "," << espana.numRutas() << "," << totalBPA / 20 << endl;
    tiempos << "espana,dijkstra," << espana.numAeropuertos() << "," << espana.numRutas() << "," << totalDij / 20 << endl;

    // Todos los pares en Espana: Floyd frente a Dijkstra desde los 40 aeropuertos
    auto inicio = chrono::high_resolution_clock::now();
    espana.floyd(tabla);
    auto fin = chrono::high_resolution_clock::now();
    tiempos << "espana,floyd," << espana.numAeropuertos() << "," << espana.numRutas() << ","
            << chrono::duration<double, milli>(fin - inicio).count() << endl;

    inicio = chrono::high_resolution_clock::now();
    for (int o = 0; o < espana.numAeropuertos(); o++) {
        espana.dijkstra(o, dist, padre);
    }
    fin = chrono::high_resolution_clock::now();
    tiempos << "espana,dijkstra_todos_los_origenes," << espana.numAeropuertos() << "," << espana.numRutas() << ","
            << chrono::duration<double, milli>(fin - inicio).count() << endl;

    tiempos.close();
    cout << "Escrito results/tiempos.csv" << endl;



    // =====================================================
    // EXPERIMENTO 2: menos vuelos (BPA) frente a menos km (Dijkstra) -> results/rutas_mad.csv
    // =====================================================
    ofstream rutas("results/rutas_mad.csv");
    rutas << "destino,vuelos_bpa,km_bpa,vuelos_dijkstra,km_dijkstra" << endl;

    mad = mundo.buscar("MAD");
    vector<int> padreBPA, padreDij;
    mundo.bpa(mad, vuelos, padreBPA);
    mundo.dijkstra(mad, dist, padreDij);

    for (int d = 0; d < mundo.numAeropuertos(); d++) {
        if (d != mad && vuelos[d] != -1) {                  // solo destinos alcanzables
            vector<int> caminoBPA = mundo.camino(d, padreBPA);
            vector<int> caminoDij = mundo.camino(d, padreDij);
            rutas << mundo.codigo(d) << ","
                  << vuelos[d] << "," << mundo.distancia(caminoBPA) << ","
                  << caminoDij.size() - 1 << "," << dist[d] << endl;
        }
    }
    rutas.close();
    cout << "Escrito results/rutas_mad.csv" << endl;


    return 0;
}
