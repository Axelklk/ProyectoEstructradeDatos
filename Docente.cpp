#include "Docente.h"
#include "Validador.h"
#include <regex>

Docente::Docente(const std::string& c, const std::string& n, const std::string& m)
    : cedula(c), nombre(n), materia(m) {}
const std::string& Docente::getCedula() const { return cedula; }
const std::string& Docente::getNombre() const { return nombre; }
const std::string& Docente::getMateria() const { return materia; }

std::string Docente::aLinea() const { return cedula + ";" + nombre + ";" + materia; }

bool Docente::desdeLinea(const std::string& l, Docente& d) {
    static const std::regex re("^([^;]+);([^;]+);([^;]+)$");
    std::smatch m;
    if (!std::regex_match(l, m, re)) return false;
    if (!Validador::cedulaValida(m[1].str()) || !Validador::nombreValido(m[2].str()) ||
        !Validador::materiaValida(m[3].str())) return false;
    d = Docente(m[1].str(), m[2].str(), m[3].str());
    return true;
}
