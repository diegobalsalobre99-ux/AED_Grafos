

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

    void bpa(int salida, std::vector<int>& dist,std::vector<int>& padre);
    void dijkstra(int salida, std::vector<double>& dist,std::vector<int>& padre);
    void floyd (std::vector<std::vector<double>>& tabla);

    std::string codigo(int v);
    std::vector<int> camino(int destino, std::vector<int>& padre);
    int buscar( std::string codigo);
    double distancia(std::vector<int> camino);
};


#endif //AED_GRAFOS_GRAFO_H