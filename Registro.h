#ifndef REGISTRO_H
#define REGISTRO_H
#include "Hora.h"
#include <string>

// Ocupación de un aula por un docente en una franja de un día.
// Abierto = el docente sigue en el aula (aún no hizo salida).
class Registro {
public:
    Registro() : franja(0), abierto(false) {}
    Registro(const std::string& fecha, const std::string& cedula, const std::string& nombre,
             const std::string& materia, const std::string& aula, int franja, const Hora& entrada);

    const std::string& getFecha() const;
    const std::string& getCedula() const;
    const std::string& getNombre() const;
    const std::string& getMateria() const;
    const std::string& getAula() const;
    int getFranja() const;
    const Hora& getEntrada() const;
    const Hora& getSalida() const;
    bool estaAbierto() const;
    void cerrar(const Hora& salida);          // libera el aula

    std::string aTexto() const;
    std::string aLinea() const;   // fecha;cedula;nombre;materia;aula;franja;entrada;salida|--:--
    static bool desdeLinea(const std::string& l, Registro& r);  // regex
private:
    std::string fecha, cedula, nombre, materia, aula;
    int franja;
    Hora entrada, salida;
    bool abierto;
};
#endif
