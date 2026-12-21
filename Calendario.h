#ifndef CALENDARIO_H
#define CALENDARIO_H
#include <cstddef>
#include <string>
#include <vector>

struct Feriado {
    std::string fecha;    // YYYY-MM-DD
    std::string nombre;
};

// Feriados nacionales de Ecuador, ordenados por fecha para usar BÚSQUEDA BINARIA.
// (La búsqueda binaria necesita acceso directo por posición, por eso se usa un
//  arreglo ordenado y no una lista enlazada.)
class Calendario {
public:
    Calendario();   // carga la lista por defecto (2026 y 2027)

    // Reemplaza la lista con las líneas "YYYY-MM-DD;Nombre". Devuelve líneas inválidas.
    // Si ninguna línea es válida se conserva la lista actual.
    std::size_t cargarDesdeLineas(const std::vector<std::string>& lineas);
    std::vector<std::string> aLineas() const;
    const std::vector<Feriado>& lista() const;
    std::size_t total() const;

    // Búsqueda binaria: devuelve la posición o -1. `pasos` = comparaciones hechas.
    int buscarBinario(const std::string& fecha, int* pasos = nullptr) const;
    bool esFestivo(const std::string& fecha) const;
    std::string nombreFestivo(const std::string& fecha) const;
    bool cubreAnio(const std::string& fecha) const;   // hay feriados cargados de ese año

    // Día laborable = lunes a viernes que no sea feriado
    static bool esFinDeSemana(const std::string& fecha);     // sábado o domingo
    bool esDiaHabil(const std::string& fecha) const;

    // Próximas fechas (después de `fecha`) laborables en las que SÍ se puede ingresar
    std::vector<std::string> siguientesDisponibles(const std::string& fecha, int cantidad) const;

    static std::string sumarDias(const std::string& fecha, int dias);
    static std::string diaSemana(const std::string& fecha);   // "lunes" ... "domingo"
private:
    void ordenar();
    std::vector<Feriado> feriados;
};
#endif
