#ifndef TUTORIA_H
#define TUTORIA_H
#include <string>

// Reserva de un aula para una tutoría (fecha + franja + docente)
class Tutoria {
public:
    Tutoria() : franja(0) {}
    Tutoria(const std::string& fecha, int franja, const std::string& cedula,
            const std::string& nombre, const std::string& materia, const std::string& aula);
    const std::string& getFecha() const;
    int getFranja() const;
    const std::string& getCedula() const;
    const std::string& getNombre() const;
    const std::string& getMateria() const;
    const std::string& getAula() const;
    void setAula(const std::string& aula);

    std::string aTexto() const;
    std::string aLinea() const;   // fecha;franja;cedula;nombre;materia;aula
    static bool desdeLinea(const std::string& l, Tutoria& t);   // regex
private:
    std::string fecha;
    int franja;
    std::string cedula, nombre, materia, aula;
};
#endif
