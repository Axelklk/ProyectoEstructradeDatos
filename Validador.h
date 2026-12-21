#ifndef VALIDADOR_H
#define VALIDADOR_H
#include <string>

// Validaciones con expresiones regulares
namespace Validador {
    bool formatoCedula(const std::string& c);    // ^\d{10}$
    bool cedulaValida(const std::string& c);     // formato + provincia + módulo 10
    bool horaValida(const std::string& h);       // HH:MM
    bool fechaValida(const std::string& f);      // YYYY-MM-DD
    bool codigoAulaValido(const std::string& a); // A101..A410 / B101..B410
    bool nombreValido(const std::string& n);     // letras y espacios
    bool materiaValida(const std::string& m);    // letras, dígitos y espacios
}
#endif
