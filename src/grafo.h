

#ifndef AED_GRAFOS_GRAFO_H
#define AED_GRAFOS_GRAFO_H
#include <string>
#include <vector>
struct Aeropuerto {
    std::string codigo;
    std::string nombre;
    double latitud;
    double longitud;

};
struct Arista {
    int indice;
    double distancia_km;
};
class Grafo {
private:
    int numAristas;
    std::vector<Aeropuerto> aeropuertos;
    std::vector<std::vector <Arista>> adyacencia;
public:
    bool leerFichero(std::string nombreFichero);
    int numAeropuertos();
    int numRutas();
    void mostrarAdyacencia(int v);
};


#endif //AED_GRAFOS_GRAFO_H