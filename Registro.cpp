#include "Registro.h"
#include "Validador.h"
#include <regex>

Registro::Registro(const std::string& f, const std::string& c, const std::string& n,
                   const std::string& m, const std::string& a, int fr, const Hora& e)
    : fecha(f), cedula(c), nombre(n), materia(m), aula(a), franja(fr), entrada(e), abierto(true) {}

const std::string& Registro::getFecha() const { return fecha; }
const std::string& Registro::getCedula() const { return cedula; }
const std::string& Registro::getNombre() const { return nombre; }
const std::string& Registro::getMateria() const { return materia; }
const std::string& Registro::getAula() const { return aula; }
int Registro::getFranja() const { return franja; }
const Hora& Registro::getEntrada() const { return entrada; }
const Hora& Registro::getSalida() const { return salida; }
bool Registro::estaAbierto() const { return abierto; }

void Registro::cerrar(const Hora& s) { salida = s; abierto = false; }

std::string Registro::aTexto() const {
    return "[" + fecha + "] " + aula + " | Franja " + std::to_string(franja) + " | " + nombre +
           " (" + materia + ") CI " + cedula + " | Entrada " + entrada.aTexto() +
           " | Salida " + (abierto ? std::string("--:--") : salida.aTexto());
}

std::string Registro::aLinea() const {
    return fecha + ";" + cedula + ";" + nombre + ";" + materia + ";" + aula + ";" +
           std::to_string(franja) + ";" + entrada.aTexto() + ";" +
           (abierto ? std::string("--:--") : salida.aTexto());
}

bool Registro::desdeLinea(const std::string& l, Registro& out) {
    static const std::regex re(
        "^(\\d{4}-\\d{2}-\\d{2});(\\d{10});([^;]+);([^;]+);([AB][1-4]\\d{2});([1-7]);"
        "(\\d{2}:\\d{2});(\\d{2}:\\d{2}|--:--)$");
    std::smatch m;
    if (!std::regex_match(l, m, re)) return false;
    if (!Validador::fechaValida(m[1].str()) || !Validador::cedulaValida(m[2].str()) ||
        !Validador::nombreValido(m[3].str()) || !Validador::materiaValida(m[4].str()) ||
        !Validador::codigoAulaValido(m[5].str())) return false;
    Hora e, s;
    if (!Hora::parsear(m[7].str(), e)) return false;
    Registro r(m[1].str(), m[2].str(), m[3].str(), m[4].str(), m[5].str(), std::stoi(m[6].str()), e);
    if (m[8].str() != "--:--") {
        if (!Hora::parsear(m[8].str(), s)) return false;
        r.cerrar(s);
    }
    out = r;
    return true;
}
