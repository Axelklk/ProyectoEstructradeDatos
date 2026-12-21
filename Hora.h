#ifndef HORA_H
#define HORA_H
#include <string>

// Hora del día almacenada como minutos desde las 00:00
class Hora {
public:
    Hora();                          // 00:00
    Hora(int horas, int minutos);
    static bool parsear(const std::string& texto, Hora& salida); // "HH:MM" (regex)

    int totalMinutos() const;
    Hora sumarMinutos(int m) const;  // acotada a [00:00, 23:59]
    std::string aTexto() const;      // "HH:MM"

    bool operator<(const Hora& o) const;
    bool operator<=(const Hora& o) const;
    bool operator==(const Hora& o) const;
private:
    int minutos;
};
#endif
