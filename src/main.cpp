#include "grafo.h"
#include <iostream>
using namespace std;
int main() {
    Grafo g;
    if (!g.leerFichero("data/openflights.txt")) {
        cerr<<"Error al abrir el archivo"<<endl;
        return 1;
    }else{
        cout<<g.numAeropuertos()<< " aeropuertos"<<endl;
        cout<< g.numRutas()<< " rutas "<<endl;
        vector<int> dist, padre;
        int mad = g.buscar("MAD");
        g.bpa(mad, dist, padre);

        int alcanzables = 0;
        for (int i = 0; i < g.numAeropuertos(); i++) {
            if (dist[i] != -1) alcanzables++;          // ¿cuándo se puede llegar a i?
        }
        cout << "Alcanzables desde MAD: " << alcanzables << endl;

        int syd = g.buscar("SYD");
        cout << "MAD -> SYD: " << dist[syd] << " vuelos" << endl;
        cout << endl;

    }

}
