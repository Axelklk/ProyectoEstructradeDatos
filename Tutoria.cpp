#include "Tutoria.h"
#include "Validador.h"
#include <regex>

Tutoria::Tutoria(const std::string& f, int fr, const std::string& c, const std::string& n,
                 const std::string& m, const std::string& a)
    : fecha(f), franja(fr), cedula(c), nombre(n), materia(m), aula(a) {}

const std::string& Tutoria::getFecha() const { return fecha; }
int Tutoria::getFranja() const { return franja; }
const std::string& Tutoria::getCedula() const { return cedula; }
const std::string& Tutoria::getNombre() const { return nombre; }
const std::string& Tutoria::getMateria() const { return materia; }
const std::string& Tutoria::getAula() const { return aula; }
void Tutoria::setAula(const std::string& a) { aula = a; }

std::string Tutoria::aTexto() const {
    return "[" + fecha + "] Franja " + std::to_string(franja) + " | Aula " + aula + " | " + nombre +
           " (" + materia + ") CI " + cedula;
}

std::string Tutoria::aLinea() const {
    return fecha + ";" + std::to_string(franja) + ";" + cedula + ";" + nombre + ";" + materia + ";" + aula;
}

bool Tutoria::desdeLinea(const std::string& l, Tutoria& t) {
    static const std::regex re("^(\\d{4}-\\d{2}-\\d{2});([1-7]);(\\d{10});([^;]+);([^;]+);([AB][1-4]\\d{2})$");
    std::smatch m;
    if (!std::regex_match(l, m, re)) return false;
    if (!Validador::fechaValida(m[1].str()) || !Validador::cedulaValida(m[3].str()) ||
        !Validador::nombreValido(m[4].str()) || !Validador::materiaValida(m[5].str()) ||
        !Validador::codigoAulaValido(m[6].str())) return false;
    t = Tutoria(m[1].str(), std::stoi(m[2].str()), m[3].str(), m[4].str(), m[5].str(), m[6].str());
    return true;
}
