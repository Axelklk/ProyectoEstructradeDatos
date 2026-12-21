#include "SistemaRegistro.h"
#include "GrafoAulas.h"
#include "Calendario.h"
#include "Instante.h"
#include "Validador.h"
#include "Archivo.h"
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <regex>
#include <string>
#include <vector>
using namespace std;

static string leer(const string& msg) {
    cout << msg;
    string s;
    if (!getline(cin, s)) { cout << "\n"; exit(0); }
    return s;
}

static string recortar(const string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

static string mayusculas(string s) {
    transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return toupper(c); });
    return s;
}

static void guardarCambios(const SistemaRegistro& sis) {
    if (!sis.guardar()) cout << "[Aviso] No se pudieron escribir los archivos .txt\n";
}

// Muestra por qué no se puede ingresar y las próximas fechas laborables disponibles
static void mostrarDiasDisponibles(const SistemaRegistro& sis, const string& fecha) {
    if (sis.calendario().esFestivo(fecha))
        cout << "Feriado: " << sis.calendario().nombreFestivo(fecha) << " ("
             << Calendario::diaSemana(fecha) << " " << fecha << ")\n";
    else
        cout << "Fin de semana: " << Calendario::diaSemana(fecha) << " " << fecha << "\n";
    cout << "Proximos dias disponibles para ingresar a las aulas (lunes a viernes):\n";
    for (const string& d : sis.diasDisponibles(fecha, 5))
        cout << "  " << d << " (" << Calendario::diaSemana(d) << ")\n";
}

static void abrirEnNavegador(const string& ruta) {
#if defined(_WIN32)
    string cmd = "start \"\" \"" + ruta + "\"";
#elif defined(__APPLE__)
    string cmd = "open \"" + ruta + "\"";
#else
    string cmd = "xdg-open \"" + ruta + "\" >/dev/null 2>&1 &";
#endif
    int rc = system(cmd.c_str());
    (void)rc;
}

static void mostrarMenu() {
    cout << "\n=========== REGISTRO DE CURSOS ===========\n"
         << " 1. Registrar profesor (cedula, nombre, materia)\n"
         << " 2. Registrarse en un curso (entrada)\n"
         << " 3. Salida del curso (liberar)\n"
         << " 4. Ver cursos disponibles / ocupados\n"
         << " 5. Ver historial de registros\n"
         << " 6. Ver profesores\n"
         << " 7. Agendar tutoria (hash cerrado)\n"
         << " 8. Cancelar tutoria\n"
         << " 9. Ver tutorias\n"
         << "10. Mapa de aulas y camino mas corto (grafo)\n"
         << "11. Consultar una fecha (busqueda binaria de feriados)\n"
         << "12. Ver feriados cargados\n"
         << " 0. Salir\n";
}

int main() {
    SistemaRegistro sis("docentes.txt", "registros.txt", "tutorias.txt", "feriados.txt");
    GrafoAulas grafo;

    size_t invalidas = sis.cargar();
    if (invalidas) cout << "[Aviso] " << invalidas << " linea(s) invalida(s) ignorada(s) al cargar\n";
    vector<string> existente;
    if (!Archivo::leerLineas("feriados.txt", existente)) sis.guardarFeriados();   // crea feriados.txt
    sis.cerrarVencidos(Instante::ahora());
    guardarCambios(sis);

    static const regex reOpcion("^(1[0-2]|[0-9])$");
    static const regex reFranja("^[1-7]$");
    int op = -1;
    do {
        mostrarMenu();
        string entrada = recortar(leer("Opcion: "));
        op = regex_match(entrada, reOpcion) ? stoi(entrada) : -1;

        switch (op) {
        case 1: {
            string ced = recortar(leer("Cedula: "));
            string nom = recortar(leer("Nombre: "));
            string mat = recortar(leer("Materia: "));
            cout << resultadoATexto(sis.agregarDocente(ced, nom, mat)) << "\n";
            guardarCambios(sis);
            break;
        }
        case 2: {
            string ced = recortar(leer("Cedula: "));
            string aula = mayusculas(recortar(leer("Curso (ej. A101): ")));
            Instante ahora = Instante::ahora();          // hora del computador
            Registro reg;
            Resultado r = sis.registrarEntrada(ced, aula, ahora, &reg);
            cout << "[" << ahora.fecha << " " << ahora.hora.aTexto() << "] "
                 << resultadoATexto(r) << "\n";
            if (r == Resultado::OK) cout << reg.aTexto() << "\n";
            if (r == Resultado::AULA_OCUPADA)
                cout << "Ocupado por: " << sis.ocupanteDe(aula, ahora) << "\n";
            if (r == Resultado::DIA_FESTIVO || r == Resultado::FIN_DE_SEMANA)
                mostrarDiasDisponibles(sis, ahora.fecha);
            guardarCambios(sis);
            break;
        }
        case 3: {
            string ced = recortar(leer("Cedula: "));
            Instante ahora = Instante::ahora();
            Registro reg;
            Resultado r = sis.registrarSalida(ced, ahora, &reg);
            cout << "[" << ahora.fecha << " " << ahora.hora.aTexto() << "] "
                 << resultadoATexto(r) << "\n";
            if (r == Resultado::OK)
                cout << "Curso " << reg.getAula() << " disponible para el siguiente profesor.\n";
            guardarCambios(sis);
            break;
        }
        case 4:
            cout << sis.reporteAulas(Instante::ahora());
            break;
        case 5:
            cout << sis.reporteRegistros();
            break;
        case 6:
            cout << sis.reporteDocentes();
            break;
        case 7: {
            string ced = recortar(leer("Cedula del docente: "));
            Instante ahora = Instante::ahora();
            string fecha = recortar(leer("Fecha YYYY-MM-DD (ENTER = hoy " + ahora.fecha + "): "));
            if (fecha.empty()) fecha = ahora.fecha;
            cout << "Franjas:";
            for (int i = 1; i <= SistemaRegistro::NUM_FRANJAS; ++i)
                cout << "  " << i << ") " << sis.franjaPorIndice(i)->aTexto();
            cout << "\n";
            string fr = recortar(leer("Franja (1-7): "));
            int franja = regex_match(fr, reFranja) ? stoi(fr) : 0;
            if (Validador::fechaValida(fecha) && fecha < ahora.fecha) {
                cout << "Esa fecha ya paso\n";
                break;
            }
            Tutoria t;
            int sondeos = 0;
            Resultado r = sis.agendarTutoria(ced, fecha, franja, &t, &sondeos);
            cout << resultadoATexto(r) << "\n";
            if (r == Resultado::OK) {
                cout << t.aTexto() << "\n";
                cout << "Hash -> " << sis.aulaPorHash(ced);
                if (sondeos > 1)
                    cout << " (ocupada; se avanzo " << (sondeos - 1) << " aula(s) hasta " << t.getAula() << ")\n";
                else
                    cout << " (libre, sin colision)\n";
            }
            if (r == Resultado::DIA_FESTIVO || r == Resultado::FIN_DE_SEMANA)
                mostrarDiasDisponibles(sis, fecha);
            guardarCambios(sis);
            break;
        }
        case 8: {
            string ced = recortar(leer("Cedula del docente: "));
            string fecha = recortar(leer("Fecha YYYY-MM-DD: "));
            string fr = recortar(leer("Franja (1-7): "));
            int franja = regex_match(fr, reFranja) ? stoi(fr) : 0;
            cout << resultadoATexto(sis.cancelarTutoria(ced, fecha, franja)) << "\n";
            guardarCambios(sis);
            break;
        }
        case 9:
            cout << sis.reporteTutorias();
            break;
        case 10: {
            Instante ahora = Instante::ahora();
            string o = mayusculas(recortar(leer("Origen (ej. A101, ENTER = solo ver el mapa): ")));
            Camino camino;
            if (!o.empty()) {
                string d = mayusculas(recortar(leer("Destino (ej. B410): ")));
                if (!grafo.existeNodo(o) || !grafo.existeNodo(d)) {
                    cout << "Curso invalido (A101-A410 o B101-B410)\n";
                    break;
                }
                camino = grafo.caminoMasCorto(o, d);
                cout << "Camino mas corto: " << grafo.aTexto(camino) << "\n";
            }
            const string archivo = "mapa_aulas.html";
            if (grafo.exportarHTML(archivo, camino, sis.aulasOcupadas(ahora), sis.aulasConTutoria(ahora))) {
                cout << "Mapa generado: " << archivo << " (abriendo en el navegador...)\n";
                abrirEnNavegador(archivo);
            } else {
                cout << "[Aviso] No se pudo escribir " << archivo << "\n";
            }
            break;
        }
        case 11: {
            Instante ahora = Instante::ahora();
            string fecha = recortar(leer("Fecha YYYY-MM-DD (ENTER = hoy " + ahora.fecha + "): "));
            if (fecha.empty()) fecha = ahora.fecha;
            if (!Validador::fechaValida(fecha)) {
                cout << resultadoATexto(Resultado::FECHA_INVALIDA) << "\n";
                break;
            }
            int pasos = 0;
            bool festivo = sis.calendario().buscarBinario(fecha, &pasos) >= 0;
            cout << fecha << " (" << Calendario::diaSemana(fecha) << "): ";
            if (festivo) {
                cout << "FESTIVO, no se puede ingresar a las aulas\n";
                mostrarDiasDisponibles(sis, fecha);
            } else if (Calendario::esFinDeSemana(fecha)) {
                cout << "FIN DE SEMANA, no se puede ingresar a las aulas\n";
                mostrarDiasDisponibles(sis, fecha);
            } else {
                cout << "dia habil, se puede ingresar\n";
            }
            cout << "Busqueda binaria: " << pasos << " paso(s) sobre "
                 << sis.calendario().total() << " feriados\n";
            if (!sis.calendario().cubreAnio(fecha))
                cout << "[Aviso] No hay feriados cargados para ese anio: agreguelos en feriados.txt\n";
            break;
        }
        case 12:
            cout << sis.reporteFeriados();
            break;
        case 0:
            cout << "Hasta luego.\n";
            break;
        default:
            cout << "Opcion invalida\n";
        }
    } while (op != 0);
    return 0;
}
