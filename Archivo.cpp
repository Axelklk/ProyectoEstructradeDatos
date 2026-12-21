#include "Archivo.h"
#include <fstream>

namespace Archivo {

bool escribirLineas(const std::string& ruta, const std::vector<std::string>& lineas) {
    std::ofstream f(ruta.c_str(), std::ios::trunc);
    if (!f.is_open()) return false;
    for (const std::string& l : lineas) f << l << "\n";
    return f.good();
}

bool leerLineas(const std::string& ruta, std::vector<std::string>& lineas) {
    std::ifstream f(ruta.c_str());
    if (!f.is_open()) return false;
    lineas.clear();
    std::string l;
    while (std::getline(f, l)) {
        if (!l.empty() && l.back() == '\r') l.pop_back();
        if (!l.empty()) lineas.push_back(l);
    }
    return true;
}

bool escribirTexto(const std::string& ruta, const std::string& texto) {
    std::ofstream f(ruta.c_str(), std::ios::trunc | std::ios::binary);
    if (!f.is_open()) return false;
    f << texto;
    return f.good();
}

} // namespace Archivo
