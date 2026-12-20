#include "grafo.h"
#include <iostream>
#include <fstream>
#include <queue>
#include <algorithm>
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




void Grafo::bpa(int salida, vector<int>& dist, vector<int>& padre) {
    dist.resize(numAeropuertos());
    padre.resize(numAeropuertos());
    for(int i=0; i< numAeropuertos(); i++) {
        dist[i]=-1;
        padre[i]=-1;
    }
    queue<int> cola;
    dist[salida]=0;
    cola.push(salida);
    while(!cola.empty()) {
        int v;
        v=cola.front();
        cola.pop();
        for (int i = 0; i < adyacencia[v].size(); i++) {
            int w=adyacencia[v][i].indice;
            if (dist[w]==-1) {
                dist[w]=dist[v]+1;
                padre[w]=v;
                cola.push(w);
            }
        }
    }
}
vector<int> Grafo::camino(int destino, std::vector<int>& padre) {
    vector<int> resultado;
    int actual=destino;
    while (actual != -1) {
        resultado.push_back(actual);
        actual = padre[actual];
    }
    reverse(resultado.begin(), resultado.end());
    return resultado;
}
int Grafo::buscar( std::string codigo) {
    for (int i = 0; i < numAeropuertos(); i++) {
        if (aeropuertos[i].codigo == codigo) {
            return i;
        }

    }
    return -1;
}