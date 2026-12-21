#include "TablaHash.h"
#include "Aula.h"

TablaHash::TablaHash(std::size_t capacidad) : casillas(capacidad ? capacidad : 1), n(0) {}

std::size_t TablaHash::capacidad() const { return casillas.size(); }
std::size_t TablaHash::tamanio() const { return n; }

std::size_t TablaHash::hash(const std::string& clave) const {
    std::size_t h = 0;
    for (unsigned char c : clave) h = (h * 31 + c) % casillas.size();
    return h;
}

int TablaHash::insertar(const Tutoria& t, const std::function<bool(std::size_t)>& bloqueada,
                        int* sondeos) {
    std::size_t cap = casillas.size();
    std::size_t inicio = hash(t.getCedula());
    for (std::size_t k = 0; k < cap; ++k) {
        std::size_t pos = (inicio + k) % cap;            // si está ocupada => siguiente (circular)
        if (sondeos) *sondeos = static_cast<int>(k + 1);
        bool ocupadaFuera = bloqueada && bloqueada(pos);
        if (!casillas[pos].ocupada && !ocupadaFuera) {
            Tutoria copia = t;
            copia.setAula(Aula::desdeIndice(static_cast<int>(pos)).getCodigo());
            casillas[pos].ocupada = true;
            casillas[pos].tutoria = copia;
            ++n;
            return static_cast<int>(pos);
        }
    }
    return -1;                                           // tabla/aulas llenas
}

// Recorre la misma secuencia de sondeo. No se detiene en una casilla vacía porque
// una casilla puede haberse saltado por estar bloqueada desde fuera (clase en curso).
int TablaHash::buscar(const std::string& cedula) const {
    std::size_t cap = casillas.size();
    std::size_t inicio = hash(cedula);
    for (std::size_t k = 0; k < cap; ++k) {
        std::size_t pos = (inicio + k) % cap;
        if (casillas[pos].ocupada && casillas[pos].tutoria.getCedula() == cedula)
            return static_cast<int>(pos);
    }
    return -1;
}

const Tutoria* TablaHash::obtener(std::size_t pos) const {
    if (pos >= casillas.size() || !casillas[pos].ocupada) return nullptr;
    return &casillas[pos].tutoria;
}

bool TablaHash::eliminar(const std::string& cedula) {
    int pos = buscar(cedula);
    if (pos < 0) return false;
    casillas[static_cast<std::size_t>(pos)].ocupada = false;
    --n;
    return true;
}

bool TablaHash::colocar(std::size_t pos, const Tutoria& t) {
    if (pos >= casillas.size() || casillas[pos].ocupada) return false;
    Tutoria copia = t;
    copia.setAula(Aula::desdeIndice(static_cast<int>(pos)).getCodigo());
    casillas[pos].ocupada = true;
    casillas[pos].tutoria = copia;
    ++n;
    return true;
}
