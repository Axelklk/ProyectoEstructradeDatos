#ifndef TABLA_HASH_H
#define TABLA_HASH_H
#include "Tutoria.h"
#include <cstddef>
#include <functional>
#include <string>
#include <vector>

// Tabla hash CERRADA (direccionamiento abierto) con sondeo lineal.
// Casilla i  <=>  aula de índice i (A101 = 0 ... B410 = 79).
// La clave es la cédula del docente. Si la casilla que indica la función hash
// está ocupada (por otra tutoría o por una clase), se pasa a la SIGUIENTE casilla.
class TablaHash {
public:
    explicit TablaHash(std::size_t capacidad = 80);

    std::size_t capacidad() const;
    std::size_t tamanio() const;
    std::size_t hash(const std::string& clave) const;   // h = (h*31 + c) mod capacidad

    // Devuelve la casilla asignada o -1 si no hay lugar.
    // `bloqueada(pos)` permite marcar casillas ocupadas desde fuera (aula con clase).
    // `sondeos` = cantidad de casillas revisadas (1 = sin colisión).
    int insertar(const Tutoria& t,
                 const std::function<bool(std::size_t)>& bloqueada = nullptr,
                 int* sondeos = nullptr);
    int buscar(const std::string& cedula) const;         // casilla o -1
    const Tutoria* obtener(std::size_t pos) const;       // nullptr si está vacía
    bool eliminar(const std::string& cedula);
    bool colocar(std::size_t pos, const Tutoria& t);     // carga directa (desde archivo)
private:
    struct Casilla {
        bool ocupada;
        Tutoria tutoria;
        Casilla() : ocupada(false) {}
    };
    std::vector<Casilla> casillas;
    std::size_t n;
};
#endif
