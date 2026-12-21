#include "Hora.h"
#include "Validador.h"
#include <cstdio>

Hora::Hora() : minutos(0) {}
Hora::Hora(int h, int m) : minutos(h * 60 + m) {}

bool Hora::parsear(const std::string& texto, Hora& salida) {
    if (!Validador::horaValida(texto)) return false;      // regex
    int h = 0, m = 0;
    if (std::sscanf(texto.c_str(), "%d:%d", &h, &m) != 2) return false;
    salida = Hora(h, m);
    return true;
}

int Hora::totalMinutos() const { return minutos; }

Hora Hora::sumarMinutos(int m) const {
    int r = minutos + m;
    if (r < 0) r = 0;
    if (r > 23 * 60 + 59) r = 23 * 60 + 59;
    return Hora(r / 60, r % 60);
}

std::string Hora::aTexto() const {
    char buf[16];
    std::snprintf(buf, sizeof(buf), "%02d:%02d", minutos / 60, minutos % 60);
    return buf;
}

bool Hora::operator<(const Hora& o) const { return minutos < o.minutos; }
bool Hora::operator<=(const Hora& o) const { return minutos <= o.minutos; }
bool Hora::operator==(const Hora& o) const { return minutos == o.minutos; }
