#include "GrafoAulas.h"
#include "Aula.h"
#include "Archivo.h"
#include <algorithm>
#include <climits>
#include <map>
#include <set>
#include <sstream>
#include <utility>

namespace {
const int X0 = 70, PASO_X = 46, SEP_BLOQUES = 560, Y0 = 90, PASO_Y = 110, DESV_ESCALERA = 46;

std::string idEscalera(char bloque, int piso) {
    return std::string("ESC-") + bloque + std::to_string(piso);
}

bool contiene(const std::vector<std::string>& v, const std::string& x) {
    return std::find(v.begin(), v.end(), x) != v.end();
}
} // namespace

GrafoAulas::GrafoAulas() {
    for (int b = 0; b < 2; ++b) {
        char bloque = static_cast<char>('A' + b);
        for (int p = 1; p <= 4; ++p) {
            int cy = Y0 + (4 - p) * PASO_Y;
            int base = X0 + b * SEP_BLOQUES;
            for (int n = 1; n <= 10; ++n) {
                NodoGrafo nodo;
                nodo.id = Aula(bloque, p, n).getCodigo();
                nodo.x = base + (n - 1) * PASO_X;
                nodo.y = cy;
                nodo.escalera = false;
                nodos.insertarFinal(nodo);
            }
            NodoGrafo esc;
            esc.id = idEscalera(bloque, p);
            esc.x = base + 4 * PASO_X + PASO_X / 2;      // entre el aula 05 y la 06
            esc.y = cy + DESV_ESCALERA;
            esc.escalera = true;
            nodos.insertarFinal(esc);

            for (int n = 1; n < 10; ++n)                  // pasillo
                agregarArista(Aula(bloque, p, n).getCodigo(), Aula(bloque, p, n + 1).getCodigo(), PASO_PASILLO);
            agregarArista(esc.id, Aula(bloque, p, 5).getCodigo(), ACCESO_ESCALERA);
            agregarArista(esc.id, Aula(bloque, p, 6).getCodigo(), ACCESO_ESCALERA);
            if (p < 4) agregarArista(esc.id, idEscalera(bloque, p + 1), SUBIDA_PISO);
        }
    }
    agregarArista(idEscalera('A', 1), idEscalera('B', 1), PASILLO_BLOQUES);
}

void GrafoAulas::agregarArista(const std::string& a, const std::string& b, int peso) {
    Arista e;
    e.a = a; e.b = b; e.peso = peso;
    aristas.insertarFinal(e);
}

std::size_t GrafoAulas::totalNodos() const { return nodos.tamanio(); }
std::size_t GrafoAulas::totalAristas() const { return aristas.tamanio(); }

bool GrafoAulas::existeNodo(const std::string& id) const {
    return nodos.buscar([&](const NodoGrafo& n) { return n.id == id; }) != nullptr;
}

Camino GrafoAulas::caminoMasCorto(const std::string& origen, const std::string& destino) const {
    Camino res;
    std::vector<std::string> ids;
    nodos.recorrerAdelante([&](const NodoGrafo& n) { ids.push_back(n.id); });
    auto indice = [&](const std::string& id) -> int {
        for (std::size_t i = 0; i < ids.size(); ++i)
            if (ids[i] == id) return static_cast<int>(i);
        return -1;
    };
    int s = indice(origen), t = indice(destino);
    if (s < 0 || t < 0) return res;

    std::size_t n = ids.size();
    std::vector<std::vector<std::pair<int, int> > > ady(n);
    aristas.recorrerAdelante([&](const Arista& e) {
        int u = indice(e.a), v = indice(e.b);
        ady[static_cast<std::size_t>(u)].push_back(std::make_pair(v, e.peso));
        ady[static_cast<std::size_t>(v)].push_back(std::make_pair(u, e.peso));
    });

    const int INF = INT_MAX / 2;
    std::vector<int> dist(n, INF), previo(n, -1);
    std::vector<bool> visitado(n, false);
    dist[static_cast<std::size_t>(s)] = 0;
    for (std::size_t it = 0; it < n; ++it) {
        int u = -1;
        for (std::size_t i = 0; i < n; ++i)
            if (!visitado[i] && (u < 0 || dist[i] < dist[static_cast<std::size_t>(u)])) u = static_cast<int>(i);
        if (u < 0 || dist[static_cast<std::size_t>(u)] >= INF) break;
        visitado[static_cast<std::size_t>(u)] = true;
        if (u == t) break;
        for (const auto& par : ady[static_cast<std::size_t>(u)]) {
            int alt = dist[static_cast<std::size_t>(u)] + par.second;
            if (alt < dist[static_cast<std::size_t>(par.first)]) {
                dist[static_cast<std::size_t>(par.first)] = alt;
                previo[static_cast<std::size_t>(par.first)] = u;
            }
        }
    }
    if (dist[static_cast<std::size_t>(t)] >= INF) return res;

    for (int v = t; v != -1; v = previo[static_cast<std::size_t>(v)])
        res.nodos.push_back(ids[static_cast<std::size_t>(v)]);
    std::reverse(res.nodos.begin(), res.nodos.end());
    res.existe = true;
    res.distancia = dist[static_cast<std::size_t>(t)];
    return res;
}

std::string GrafoAulas::aTexto(const Camino& c) const {
    if (!c.existe) return "(sin camino)";
    std::string s;
    for (std::size_t i = 0; i < c.nodos.size(); ++i) {
        if (i) s += " -> ";
        s += c.nodos[i];
    }
    return s + "  (" + std::to_string(c.distancia) + " m)";
}

std::string GrafoAulas::generarHTML(const Camino& c, const std::vector<std::string>& ocupadas,
                                    const std::vector<std::string>& conTutoria) const {
    std::map<std::string, NodoGrafo> pos;
    nodos.recorrerAdelante([&](const NodoGrafo& n) { pos[n.id] = n; });

    std::set<std::string> aristasCamino, nodosCamino;
    std::string origen, destino;
    if (c.existe) {
        origen = c.nodos.front();
        destino = c.nodos.back();
        for (std::size_t i = 0; i < c.nodos.size(); ++i) {
            nodosCamino.insert(c.nodos[i]);
            if (i + 1 < c.nodos.size()) {
                aristasCamino.insert(c.nodos[i] + "|" + c.nodos[i + 1]);
                aristasCamino.insert(c.nodos[i + 1] + "|" + c.nodos[i]);
            }
        }
    }

    std::ostringstream h;
    h << "<!DOCTYPE html>\n<html lang=\"es\">\n<head>\n<meta charset=\"utf-8\">\n"
      << "<title>Mapa de aulas</title>\n<style>\n"
      << "body{font-family:Segoe UI,Arial,sans-serif;margin:24px;color:#2C2C2A;background:#fff}\n"
      << "h1{font-size:22px;font-weight:500;margin:0 0 8px}\n"
      << ".res{margin:0 0 14px;line-height:1.6}\n"
      << ".leyenda span{display:inline-block;margin-right:18px;font-size:14px}\n"
      << ".leyenda i{display:inline-block;width:14px;height:14px;margin-right:6px;vertical-align:-2px;border:2px solid}\n"
      << "svg{width:100%;max-width:1200px;height:auto;border:1px solid #D3D1C7;border-radius:8px}\n"
      << "</style>\n</head>\n<body>\n<h1>Mapa de aulas &mdash; camino m&aacute;s corto</h1>\n<div class=\"res\">\n";
    if (c.existe) {
        h << "<b>Origen:</b> " << origen << " &nbsp; <b>Destino:</b> " << destino
          << " &nbsp; <b>Distancia:</b> " << c.distancia << " m<br>\n<b>Ruta:</b> ";
        for (std::size_t i = 0; i < c.nodos.size(); ++i) {
            if (i) h << " &rarr; ";
            h << c.nodos[i];
        }
        h << "\n";
    } else {
        h << "Sin ruta seleccionada: se muestra el mapa completo.\n";
    }
    h << "</div>\n<svg viewBox=\"0 0 1110 520\" xmlns=\"http://www.w3.org/2000/svg\" role=\"img\">\n"
      << "<title>Mapa de aulas de los bloques A y B</title>\n";

    // rótulos de bloque y de piso
    for (int b = 0; b < 2; ++b) {
        int cx = X0 + b * SEP_BLOQUES + 4 * PASO_X + PASO_X / 2;
        h << "<text x=\"" << cx << "\" y=\"38\" text-anchor=\"middle\" font-size=\"16\" font-weight=\"600\">Bloque "
          << static_cast<char>('A' + b) << "</text>\n";
    }
    for (int p = 1; p <= 4; ++p)
        h << "<text x=\"8\" y=\"" << (Y0 + (4 - p) * PASO_Y + 4) << "\" font-size=\"13\" fill=\"#5F5E5A\">Piso "
          << p << "</text>\n";

    // aristas normales y luego las del camino (encima)
    aristas.recorrerAdelante([&](const Arista& e) {
        if (aristasCamino.count(e.a + "|" + e.b)) return;
        const NodoGrafo& u = pos[e.a];
        const NodoGrafo& v = pos[e.b];
        h << "<line x1=\"" << u.x << "\" y1=\"" << u.y << "\" x2=\"" << v.x << "\" y2=\"" << v.y
          << "\" stroke=\"#B4B2A9\" stroke-width=\"1.5\"/>\n";
    });
    aristas.recorrerAdelante([&](const Arista& e) {
        if (!aristasCamino.count(e.a + "|" + e.b)) return;
        const NodoGrafo& u = pos[e.a];
        const NodoGrafo& v = pos[e.b];
        h << "<line x1=\"" << u.x << "\" y1=\"" << u.y << "\" x2=\"" << v.x << "\" y2=\"" << v.y
          << "\" stroke=\"#E8590C\" stroke-width=\"5\" stroke-linecap=\"round\"/>\n";
    });

    const NodoGrafo& ea = pos["ESC-A1"];
    const NodoGrafo& eb = pos["ESC-B1"];
    h << "<text x=\"" << (ea.x + eb.x) / 2 << "\" y=\"" << (ea.y - 8)
      << "\" text-anchor=\"middle\" font-size=\"12\" fill=\"#5F5E5A\">Pasillo entre bloques (piso 1) &#183; "
      << PASILLO_BLOQUES << " m</text>\n";

    // nodos
    nodos.recorrerAdelante([&](const NodoGrafo& n) {
        std::string estado = "libre", fill = "#E6F1FB", stroke = "#185FA5";
        int grosor = 1;
        if (n.escalera) { estado = "escalera"; fill = "#EEEDFE"; stroke = "#534AB7"; }
        else if (contiene(ocupadas, n.id)) { estado = "ocupada"; fill = "#FAEEDA"; stroke = "#854F0B"; }
        else if (contiene(conTutoria, n.id)) { estado = "tutoria"; fill = "#FBEAF0"; stroke = "#993556"; }
        if (nodosCamino.count(n.id)) { stroke = "#E8590C"; grosor = 3; }
        if (c.existe && n.id == origen) { estado = "origen"; fill = "#C0DD97"; stroke = "#3B6D11"; grosor = 3; }
        if (c.existe && n.id == destino) { estado = "destino"; fill = "#F7C1C1"; stroke = "#A32D2D"; grosor = 3; }

        int w = n.escalera ? 48 : 40, alto = n.escalera ? 20 : 26;
        h << "<g><title>" << n.id << " (" << estado << ")</title><rect data-estado=\"" << estado
          << "\" x=\"" << (n.x - w / 2) << "\" y=\"" << (n.y - alto / 2) << "\" width=\"" << w
          << "\" height=\"" << alto << "\" rx=\"" << (n.escalera ? 10 : 4) << "\" fill=\"" << fill
          << "\" stroke=\"" << stroke << "\" stroke-width=\"" << grosor << "\"/><text x=\"" << n.x
          << "\" y=\"" << n.y << "\" text-anchor=\"middle\" dominant-baseline=\"central\" font-size=\"11\" fill=\"#2C2C2A\">"
          << (n.escalera ? "ESC" : n.id) << "</text></g>\n";
    });

    h << "</svg>\n<p class=\"leyenda\">\n"
      << "<span><i style=\"background:#E6F1FB;border-color:#185FA5\"></i>Libre</span>"
      << "<span><i style=\"background:#FAEEDA;border-color:#854F0B\"></i>Ocupada</span>"
      << "<span><i style=\"background:#FBEAF0;border-color:#993556\"></i>Tutor&iacute;a</span>"
      << "<span><i style=\"background:#EEEDFE;border-color:#534AB7\"></i>Escalera</span>"
      << "<span><i style=\"background:#C0DD97;border-color:#3B6D11\"></i>Origen</span>"
      << "<span><i style=\"background:#F7C1C1;border-color:#A32D2D\"></i>Destino</span>"
      << "<span><i style=\"background:#fff;border-color:#E8590C\"></i>Camino m&aacute;s corto</span>\n"
      << "</p>\n</body>\n</html>\n";
    return h.str();
}

bool GrafoAulas::exportarHTML(const std::string& ruta, const Camino& c,
                              const std::vector<std::string>& ocupadas,
                              const std::vector<std::string>& conTutoria) const {
    return Archivo::escribirTexto(ruta, generarHTML(c, ocupadas, conTutoria));
}
