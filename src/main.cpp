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
        g.mostrarAdyacencia(0);

    }

}
