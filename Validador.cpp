#include "Validador.h"
#include <regex>

namespace Validador {

bool formatoCedula(const std::string& c) {
    static const std::regex re("^\\d{10}$");
    return std::regex_match(c, re);
}

bool cedulaValida(const std::string& c) {
    if (!formatoCedula(c)) return false;
    int prov = (c[0] - '0') * 10 + (c[1] - '0');
    if (!((prov >= 1 && prov <= 24) || prov == 30)) return false;
    if (c[2] - '0' >= 6) return false;               // tercer dígito < 6 (persona natural)
    int suma = 0;
    for (int i = 0; i < 9; ++i) {                    // algoritmo módulo 10
        int v = (c[i] - '0') * ((i % 2 == 0) ? 2 : 1);
        if (v > 9) v -= 9;
        suma += v;
    }
    int verif = (10 - (suma % 10)) % 10;
    return verif == (c[9] - '0');
}

bool horaValida(const std::string& h) {
    static const std::regex re("^([01]?\\d|2[0-3]):([0-5]\\d)$");
    return std::regex_match(h, re);
}

bool fechaValida(const std::string& f) {
    static const std::regex re("^(\\d{4})-(0[1-9]|1[0-2])-(0[1-9]|[12]\\d|3[01])$");
    std::smatch m;
    if (!std::regex_match(f, m, re)) return false;
    int anio = std::stoi(m[1].str()), mes = std::stoi(m[2].str()), dia = std::stoi(m[3].str());
    static const int dm[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int maximo = dm[mes - 1];
    if (mes == 2 && ((anio % 4 == 0 && anio % 100 != 0) || anio % 400 == 0)) maximo = 29;
    return dia <= maximo;                       // rechaza 30 de febrero, 31 de abril, etc.
}

// Bloque A o B, piso 1-4, curso 01-10  =>  A101 ... A110, A201 ... B410
bool codigoAulaValido(const std::string& a) {
    static const std::regex re("^[AB][1-4](0[1-9]|10)$");
    return std::regex_match(a, re);
}

bool nombreValido(const std::string& n) {
    static const std::regex re("^[A-Za-z]+(?: [A-Za-z]+)*$");
    return n.size() >= 3 && n.size() <= 60 && std::regex_match(n, re);
}

bool materiaValida(const std::string& m) {
    static const std::regex re("^[A-Za-z0-9]+(?: [A-Za-z0-9]+)*$");
    return m.size() >= 3 && m.size() <= 60 && std::regex_match(m, re);
}

} // namespace Validador
