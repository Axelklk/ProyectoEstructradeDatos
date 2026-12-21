#ifndef INSTANTE_H
#define INSTANTE_H
#include "Hora.h"
#include <string>

// Momento exacto: fecha "YYYY-MM-DD" + hora. El sistema usa Instante::ahora()
// (reloj del computador); las pruebas inyectan instantes fijos.
struct Instante {
    std::string fecha;
    Hora hora;
    Instante() {}
    Instante(const std::string& f, const Hora& h) : fecha(f), hora(h) {}
    static Instante ahora();
};
#endif
