#include "Franja.h"

Franja::Franja(int i, const Hora& ini, const Hora& f) : indice(i), inicio(ini), fin(f) {}
int Franja::getIndice() const { return indice; }
const Hora& Franja::getInicio() const { return inicio; }
const Hora& Franja::getFin() const { return fin; }
Hora Franja::cierreTolerancia() const { return inicio.sumarMinutos(TOLERANCIA); }
bool Franja::contiene(const Hora& h) const { return inicio <= h && h < fin; }
bool Franja::enTolerancia(const Hora& h) const { return inicio <= h && h <= cierreTolerancia(); }
std::string Franja::aTexto() const { return inicio.aTexto() + "-" + fin.aTexto(); }
