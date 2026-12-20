#include "grafo.h"
#include <iostream>
#include <fstream>
using namespace std;
int Grafo::numAeropuertos(){
    return aeropuertos.size();
}
int Grafo::numRutas() {
    return numAristas;
}
void Grafo::mostrarAdyacencia(int v) {
    cout << "=====ADYACENCIA(destino distancia)====="<< endl;
    for (int i = 0; i < adyacencia[v].size(); i++) {
        cout<< adyacencia[v][i].indice<< " ";
        cout<< adyacencia[v][i].distancia_km<< "Km";
        cout<< endl;
    }
}
bool Grafo::leerFichero(std::string nombreFichero) {
    ifstream archivo(nombreFichero);
    if (!archivo.is_open()) {
        return false;
    }
    int n;
    archivo >> n;
    aeropuertos.resize(n);
    adyacencia.resize(n);

    for (int i = 0; i < n; i++) {
        int indice;
        string nombre;
        string codigo;
        double latitud;
        double longitud;
        archivo>>indice>>codigo>>latitud>>longitud ;
        archivo >> ws;
        getline(archivo, nombre);
        aeropuertos[indice].nombre = nombre;
        aeropuertos[indice].codigo = codigo;
        aeropuertos[indice].latitud = latitud;
        aeropuertos[indice].longitud = longitud;

    }
    int r;
    archivo >> r;
    numAristas= r;
    for (int i = 0; i < r; i++) {
        int origen;
        int destino;
        double distancia_km;
        Arista a;
        archivo >> origen>>destino>>distancia_km;
        a.indice = destino;
        a.distancia_km = distancia_km;
        adyacencia[origen].push_back(a);

    }

    return true;
}