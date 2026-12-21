#ifndef DOCENTE_H
#define DOCENTE_H
#include <string>

class Docente {
public:
    Docente() = default;
    Docente(const std::string& cedula, const std::string& nombre, const std::string& materia);
    const std::string& getCedula() const;
    const std::string& getNombre() const;
    const std::string& getMateria() const;

    std::string aLinea() const;                              // cedula;nombre;materia
    static bool desdeLinea(const std::string& l, Docente& d);// parsea con regex
private:
    std::string cedula;
    std::string nombre;
    std::string materia;
};
#endif
