#include "Instante.h"
#include <ctime>

Instante Instante::ahora() {
    std::time_t t = std::time(nullptr);
    std::tm* lt = std::localtime(&t);
    char buf[16];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d", lt);
    return Instante(buf, Hora(lt->tm_hour, lt->tm_min));
}
