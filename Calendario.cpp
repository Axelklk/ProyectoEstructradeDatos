#include "Calendario.h"
#include "Validador.h"
#include <algorithm>
#include <cstdio>
#include <regex>

namespace {

// Calendario oficial del Viceministerio de Turismo (ya con traslados aplicados)
const char* const DEFECTO[][2] = {
    {"2026-01-01", "Anio Nuevo"},
    {"2026-02-16", "Carnaval"},
    {"2026-02-17", "Carnaval"},
    {"2026-04-03", "Viernes Santo"},
    {"2026-05-01", "Dia del Trabajo"},
    {"2026-05-25", "Batalla de Pichincha (trasladado)"},
    {"2026-08-10", "Primer Grito de Independencia"},
    {"2026-10-09", "Independencia de Guayaquil"},
    {"2026-11-02", "Dia de los Difuntos"},
    {"2026-11-03", "Independencia de Cuenca"},
    {"2026-12-25", "Navidad"},
    {"2027-01-01", "Anio Nuevo"},
    {"2027-02-08", "Carnaval"},
    {"2027-02-09", "Carnaval"},
    {"2027-03-26", "Viernes Santo"},
    {"2027-04-30", "Dia del Trabajo (trasladado)"},
    {"2027-05-24", "Batalla de Pichincha"},
    {"2027-08-09", "Primer Grito de Independencia (trasladado)"},
    {"2027-10-08", "Independencia de Guayaquil (trasladado)"},
    {"2027-11-01", "Dia de los Difuntos (trasladado)"},
    {"2027-11-02", "Independencia de Cuenca (trasladado)"},
    {"2027-12-25", "Navidad"}};

// Algoritmo de días desde 1970-01-01 (calendario gregoriano)
long long diasDesdeCivil(int y, int m, int d) {
    y -= (m <= 2);
    long long era = (y >= 0 ? y : y - 399) / 400;
    int yoe = static_cast<int>(y - era * 400);
    int doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
    int doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

void civilDesdeDias(long long z, int& y, int& m, int& d) {
    z += 719468;
    long long era = (z >= 0 ? z : z - 146096) / 146097;
    int doe = static_cast<int>(z - era * 146097);
    int yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    y = static_cast<int>(yoe + era * 400);
    int doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    int mp = (5 * doy + 2) / 153;
    d = doy - (153 * mp + 2) / 5 + 1;
    m = mp < 10 ? mp + 3 : mp - 9;
    if (m <= 2) y += 1;
}

bool leerFecha(const std::string& f, int& y, int& m, int& d) {
    if (!Validador::fechaValida(f)) return false;
    return std::sscanf(f.c_str(), "%d-%d-%d", &y, &m, &d) == 3;
}

} // namespace

Calendario::Calendario() {
    for (const auto& par : DEFECTO) feriados.push_back(Feriado{par[0], par[1]});
    ordenar();
}

void Calendario::ordenar() {
    std::sort(feriados.begin(), feriados.end(),
              [](const Feriado& a, const Feriado& b) { return a.fecha < b.fecha; });
    feriados.erase(std::unique(feriados.begin(), feriados.end(),
                               [](const Feriado& a, const Feriado& b) { return a.fecha == b.fecha; }),
                   feriados.end());
}

std::size_t Calendario::cargarDesdeLineas(const std::vector<std::string>& lineas) {
    static const std::regex re("^(\\d{4}-\\d{2}-\\d{2});([^;]+)$");
    std::vector<Feriado> nuevos;
    std::size_t malas = 0;
    for (const std::string& l : lineas) {
        std::smatch m;
        if (std::regex_match(l, m, re) && Validador::fechaValida(m[1].str()))
            nuevos.push_back(Feriado{m[1].str(), m[2].str()});
        else
            ++malas;
    }
    if (!nuevos.empty()) {
        feriados = nuevos;
        ordenar();
    }
    return malas;
}

std::vector<std::string> Calendario::aLineas() const {
    std::vector<std::string> v;
    for (const Feriado& f : feriados) v.push_back(f.fecha + ";" + f.nombre);
    return v;
}

const std::vector<Feriado>& Calendario::lista() const { return feriados; }
std::size_t Calendario::total() const { return feriados.size(); }

int Calendario::buscarBinario(const std::string& fecha, int* pasos) const {
    int lo = 0, hi = static_cast<int>(feriados.size()) - 1, p = 0;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        ++p;
        int c = fecha.compare(feriados[static_cast<std::size_t>(mid)].fecha);
        if (c == 0) { if (pasos) *pasos = p; return mid; }
        if (c < 0) hi = mid - 1; else lo = mid + 1;
    }
    if (pasos) *pasos = p;
    return -1;
}

bool Calendario::esFestivo(const std::string& fecha) const { return buscarBinario(fecha) >= 0; }

std::string Calendario::nombreFestivo(const std::string& fecha) const {
    int pos = buscarBinario(fecha);
    return pos < 0 ? "" : feriados[static_cast<std::size_t>(pos)].nombre;
}

bool Calendario::cubreAnio(const std::string& fecha) const {
    if (fecha.size() < 4) return false;
    std::string anio = fecha.substr(0, 4);
    for (const Feriado& f : feriados)
        if (f.fecha.compare(0, 4, anio) == 0) return true;
    return false;
}

std::vector<std::string> Calendario::siguientesDisponibles(const std::string& fecha, int cantidad) const {
    std::vector<std::string> v;
    std::string d = fecha;
    for (int i = 0; i < 400 && static_cast<int>(v.size()) < cantidad; ++i) {
        d = sumarDias(d, 1);
        if (esDiaHabil(d)) v.push_back(d);
    }
    return v;
}

std::string Calendario::sumarDias(const std::string& fecha, int dias) {
    int y, m, d;
    if (!leerFecha(fecha, y, m, d)) return fecha;
    civilDesdeDias(diasDesdeCivil(y, m, d) + dias, y, m, d);
    char buf[16];
    std::snprintf(buf, sizeof(buf), "%04d-%02d-%02d", y, m, d);
    return buf;
}

namespace {
// 0 = domingo ... 6 = sábado; -1 si la fecha no es válida
int indiceDiaSemana(const std::string& fecha) {
    int y, m, d;
    if (!leerFecha(fecha, y, m, d)) return -1;
    long long z = diasDesdeCivil(y, m, d);            // 1970-01-01 fue jueves
    return static_cast<int>(((z + 4) % 7 + 7) % 7);
}
} // namespace

std::string Calendario::diaSemana(const std::string& fecha) {
    static const char* const nombres[] = {"domingo", "lunes", "martes", "miercoles",
                                          "jueves", "viernes", "sabado"};
    int i = indiceDiaSemana(fecha);
    return i < 0 ? "" : nombres[i];
}

bool Calendario::esFinDeSemana(const std::string& fecha) {
    int i = indiceDiaSemana(fecha);
    return i == 0 || i == 6;
}

bool Calendario::esDiaHabil(const std::string& fecha) const {
    return !esFinDeSemana(fecha) && !esFestivo(fecha);
}
