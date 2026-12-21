#ifndef FRANJA_H
#define FRANJA_H
#include "Hora.h"
#include <string>

// Franja horaria fija de 2 horas (07-09, 09-11, ... 19-21).
// El docente solo puede registrarse entre [inicio, inicio + TOLERANCIA].
class Franja {
public:
    static const int TOLERANCIA = 10;   // minutos permitidos DESPUÉS del inicio

    Franja() : indice(0) {}
    Franja(int indice, const Hora& inicio, const Hora& fin);

    int getIndice() const;
    const Hora& getInicio() const;
    const Hora& getFin() const;
    Hora cierreTolerancia() const;           // inicio + 10 min
    bool contiene(const Hora& h) const;      // inicio <= h < fin
    bool enTolerancia(const Hora& h) const;  // inicio <= h <= inicio + 10
    std::string aTexto() const;              // "07:00-09:00"
private:
    int indice;
    Hora inicio;
    Hora fin;
};
#endif
