#ifndef ARCHIVO_H
#define ARCHIVO_H
#include <string>
#include <vector>

// Lectura/escritura de archivos de texto
namespace Archivo {
    bool escribirLineas(const std::string& ruta, const std::vector<std::string>& lineas);
    bool leerLineas(const std::string& ruta, std::vector<std::string>& lineas); // false si no existe
    bool escribirTexto(const std::string& ruta, const std::string& texto);      // archivo completo
}
#endif
