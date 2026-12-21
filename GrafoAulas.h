#ifndef GRAFO_AULAS_H
#define GRAFO_AULAS_H
#include "ListaDoble.h"
#include <cstddef>
#include <string>
#include <vector>

// Nodo del mapa: un aula (A101...) o una escalera (ESC-A1...)
struct NodoGrafo {
    std::string id;
    int x;          // posición para dibujar
    int y;
    bool escalera;
};

// Arista no dirigida con peso en metros
struct Arista {
    std::string a;
    std::string b;
    int peso;
};

struct Camino {
    bool existe;
    int distancia;                    // metros
    std::vector<std::string> nodos;   // origen ... destino
    Camino() : existe(false), distancia(0) {}
};

// Mapa de los 2 bloques (A y B), 4 pisos, 10 aulas por piso + escaleras.
//  - aulas contiguas ........ 4 m
//  - aula 05/06 <-> escalera . 3 m
//  - escalera de un piso a otro 12 m
//  - pasillo entre bloques (piso 1) 30 m
class GrafoAulas {
public:
    static constexpr int PASO_PASILLO = 4;
    static constexpr int ACCESO_ESCALERA = 3;
    static constexpr int SUBIDA_PISO = 12;
    static constexpr int PASILLO_BLOQUES = 30;

    GrafoAulas();

    std::size_t totalNodos() const;
    std::size_t totalAristas() const;
    bool existeNodo(const std::string& id) const;

    Camino caminoMasCorto(const std::string& origen, const std::string& destino) const;  // Dijkstra
    std::string aTexto(const Camino& c) const;

    // Página HTML con el mapa en SVG (se abre en cualquier navegador, sin instalar nada)
    std::string generarHTML(const Camino& c, const std::vector<std::string>& ocupadas,
                            const std::vector<std::string>& conTutoria) const;
    bool exportarHTML(const std::string& ruta, const Camino& c,
                      const std::vector<std::string>& ocupadas,
                      const std::vector<std::string>& conTutoria) const;
private:
    void agregarArista(const std::string& a, const std::string& b, int peso);
    ListaDoble<NodoGrafo> nodos;
    ListaDoble<Arista> aristas;
};
#endif
