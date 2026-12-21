#include "grafo.h"
#include <iostream>
#include <fstream>
#include <queue>
#include <algorithm>
#include <limits>
using namespace std;
int Grafo::numAeropuertos(){
    return aeropuertos.size();
}
int Grafo::numRutas() {
    return numAristas;
}
void Grafo::mostrarAdyacencia(int v) {
    cout << "=====ADYACENCIA(destino distancia)====="<< endl;
    for (size_t i = 0; i < adyacencia[v].size(); i++) {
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


//========================================================================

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
        for (size_t i = 0; i < adyacencia[v].size(); i++) {
            int w=adyacencia[v][i].indice;
            if (dist[w]==-1) {
                dist[w]=dist[v]+1;
                padre[w]=v;
                cola.push(w);
            }
        }
    }
}
//------------------------------------------------------------------

void Grafo::dijkstra(int salida, std::vector<double>& dist,std::vector<int>& padre) {
    dist.resize(numAeropuertos());
    padre.resize(numAeropuertos());
    vector<bool> visitado;
    visitado.resize(numAeropuertos());
    for(int i=0; i< numAeropuertos(); i++) {
        dist[i]=numeric_limits<double>::infinity();
        padre[i]= -1;
        visitado[i]=false;
    }

    dist[salida]=0;
    for(int j=0; j< numAeropuertos(); j++) {
        int v= -1;
        for (int z=0; z<numAeropuertos(); z++) {
            if (visitado[z]==false) {
                if (v == -1 || dist[z] < dist[v]) {
                    v=z;
                }
            }
        }
        if (v != -1 && dist[v] != numeric_limits<double>::infinity()) {
            visitado[v]=true;
            for(size_t t=0; t<adyacencia[v].size(); t++) {
                int w=adyacencia[v][t].indice;
                double km =adyacencia[v][t].distancia_km;
                if (visitado[w] == false && dist[v] + km < dist[w]) {
                    dist[w]=dist[v]+km;
                    padre[w]=v;
                }
            }
        }
    }
}
//---------------------------------------------------------------
void Grafo::floyd (std::vector<std::vector<double>>& tabla) {
    tabla.resize(numAeropuertos());
    for (int i = 0; i < numAeropuertos(); i++) {
        tabla[i].resize(numAeropuertos());
        for (int j = 0; j < numAeropuertos(); j++) {
            if (i == j) {
                tabla[i][j] = 0;
            } else {
                tabla[i][j] = numeric_limits<double>::infinity();
            }
        }
    }
    for (int v = 0; v < numAeropuertos(); v++) {
        for (size_t t = 0; t < adyacencia[v].size(); t++) {
            int w = adyacencia[v][t].indice;
            double km =adyacencia[v][t].distancia_km;
            tabla[v][w] = km;
        }
    }
    for (int e = 0; e < numAeropuertos(); e++) {
        for (int o = 0; o < numAeropuertos(); o++) {
            for (int d = 0; d < numAeropuertos(); d++) {
                if (tabla[o][e] + tabla[e][d]  < tabla[o][d]) {
                    tabla[o][d] = tabla[o][e]+tabla[e][d];
                }
            }
        }
    }
}
//-------------------------------------------------------------------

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
string Grafo::codigo(int v) {
    return aeropuertos[v].codigo;
}
double Grafo::distancia(vector<int> trayecto) {
    double total = 0;
    for (size_t i = 0; i + 1 < trayecto.size(); i++) {
        int a = trayecto[i];
        int b = trayecto[i + 1];
        for (size_t t = 0; t < adyacencia[a].size(); t++) {
            if (adyacencia[a][t].indice == b) {
                total += adyacencia[a][t].distancia_km;
            }
        }
    }
    return total;
}
