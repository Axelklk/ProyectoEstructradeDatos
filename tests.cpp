// Pruebas unitarias (sin dependencias externas): una o más por función
#include "ListaDoble.h"
#include "Hora.h"
#include "Instante.h"
#include "Validador.h"
#include "Docente.h"
#include "Aula.h"
#include "Franja.h"
#include "Registro.h"
#include "Tutoria.h"
#include "TablaHash.h"
#include "Calendario.h"
#include "GrafoAulas.h"
#include "Archivo.h"
#include "SistemaRegistro.h"
#include <cstdio>
#include <fstream>
#include <iostream>
#include <vector>

static int total = 0, fallos = 0;
#define CHECK(c) do { ++total; if (!(c)) { ++fallos; \
    std::cout << "  [FALLA] " << #c << " (linea " << __LINE__ << ")\n"; } } while (0)
#define TEST(nombre) std::cout << "- " << nombre << "\n";

const std::string C1 = "1710034065", C2 = "0926687856", C3 = "1700000001", C4 = "0100000009";
const std::string HOY = "2026-11-05";   // jueves, no festivo

static Instante T(const std::string& hhmm, const std::string& fecha = HOY) {
    Hora h; Hora::parsear(hhmm, h);
    return Instante(fecha, h);
}

// Sistema con 3 docentes registrados (C4 es válida pero NO está registrada)
static void cargarDocentes(SistemaRegistro& s) {
    s.agregarDocente(C1, "Ana Torres", "Calculo 1");
    s.agregarDocente(C2, "Luis Mora", "Fisica 2");
    s.agregarDocente(C3, "Marta Rios", "Quimica");
}

// Genera cédulas válidas distintas: 170 + 6 dígitos + verificador
static std::string cedulaNum(int n) {
    char base[16];
    std::snprintf(base, sizeof(base), "170%06d", n);
    int suma = 0;
    for (int i = 0; i < 9; ++i) {
        int v = (base[i] - '0') * ((i % 2 == 0) ? 2 : 1);
        if (v > 9) v -= 9;
        suma += v;
    }
    return std::string(base) + static_cast<char>('0' + (10 - suma % 10) % 10);
}

// ---------- ListaDoble ----------
void test_ListaDoble() {
    TEST("ListaDoble::insertarFinal / insertarInicio / tamanio / vacia");
    ListaDoble<int> l;
    CHECK(l.vacia());
    l.insertarFinal(2); l.insertarFinal(3); l.insertarInicio(1);
    CHECK(l.tamanio() == 3 && !l.vacia());

    TEST("ListaDoble::recorrerAdelante / recorrerAtras");
    std::vector<int> a, b;
    l.recorrerAdelante([&](const int& x) { a.push_back(x); });
    l.recorrerAtras([&](const int& x) { b.push_back(x); });
    CHECK((a == std::vector<int>{1, 2, 3}));
    CHECK((b == std::vector<int>{3, 2, 1}));

    TEST("ListaDoble::recorrerAdelanteMod");
    l.recorrerAdelanteMod([](int& x) { x *= 10; });
    std::vector<int> c;
    l.recorrerAdelante([&](const int& x) { c.push_back(x); });
    CHECK((c == std::vector<int>{10, 20, 30}));

    TEST("ListaDoble::buscar (const y no const)");
    CHECK(l.buscar([](const int& x) { return x == 20; }) != nullptr);
    CHECK(l.buscar([](const int& x) { return x == 9; }) == nullptr);
    const ListaDoble<int>& cl = l;
    CHECK(cl.buscar([](const int& x) { return x == 30; }) != nullptr);

    TEST("ListaDoble::eliminarSi (medio, inicio, final, inexistente)");
    CHECK(l.eliminarSi([](const int& x) { return x == 20; }));
    CHECK(l.eliminarSi([](const int& x) { return x == 10; }));
    CHECK(l.eliminarSi([](const int& x) { return x == 30; }));
    CHECK(!l.eliminarSi([](const int& x) { return x == 30; }));
    CHECK(l.vacia());

    TEST("ListaDoble::limpiar");
    l.insertarFinal(5); l.insertarFinal(6); l.limpiar();
    CHECK(l.tamanio() == 0);
}

// ---------- Hora / Instante ----------
void test_Hora() {
    TEST("Hora::parsear");
    Hora h;
    CHECK(Hora::parsear("07:30", h) && h.totalMinutos() == 450);
    CHECK(Hora::parsear("7:05", h) && h.totalMinutos() == 425);
    CHECK(!Hora::parsear("24:00", h));
    CHECK(!Hora::parsear("12:60", h));
    CHECK(!Hora::parsear("abc", h));

    TEST("Hora::constructor / totalMinutos / aTexto");
    CHECK(Hora().totalMinutos() == 0);
    CHECK(Hora(8, 5).totalMinutos() == 485);
    CHECK(Hora(8, 5).aTexto() == "08:05");

    TEST("Hora::sumarMinutos");
    CHECK(Hora(8, 0).sumarMinutos(10) == Hora(8, 10));
    CHECK(Hora(8, 0).sumarMinutos(-10) == Hora(7, 50));
    CHECK(Hora(0, 5).sumarMinutos(-30) == Hora(0, 0));
    CHECK(Hora(23, 50).sumarMinutos(30) == Hora(23, 59));

    TEST("Hora::operadores");
    CHECK(Hora(8, 0) < Hora(8, 1));
    CHECK(!(Hora(8, 1) < Hora(8, 0)));
    CHECK(Hora(8, 0) <= Hora(8, 0));
    CHECK(Hora(8, 0) == Hora(8, 0));
}

void test_Instante() {
    TEST("Instante::constructor");
    Instante i("2026-11-05", Hora(7, 5));
    CHECK(i.fecha == "2026-11-05" && i.hora == Hora(7, 5));

    TEST("Instante::ahora (reloj del computador)");
    Instante a = Instante::ahora();
    CHECK(Validador::fechaValida(a.fecha));
    CHECK(a.hora.totalMinutos() >= 0 && a.hora.totalMinutos() < 1440);
}

// ---------- Validador ----------
void test_Validador() {
    TEST("Validador::formatoCedula");
    CHECK(Validador::formatoCedula("1234567890"));
    CHECK(!Validador::formatoCedula("12345"));
    CHECK(!Validador::formatoCedula("12345678a0"));

    TEST("Validador::cedulaValida");
    CHECK(Validador::cedulaValida(C1));
    CHECK(Validador::cedulaValida(C2));
    CHECK(Validador::cedulaValida(C3));
    CHECK(Validador::cedulaValida(C4));
    CHECK(Validador::cedulaValida(cedulaNum(123)));
    CHECK(!Validador::cedulaValida("1710034066")); // dígito verificador
    CHECK(!Validador::cedulaValida("9910034065")); // provincia
    CHECK(!Validador::cedulaValida("1760034065")); // tercer dígito
    CHECK(!Validador::cedulaValida("abc"));

    TEST("Validador::horaValida");
    CHECK(Validador::horaValida("23:59"));
    CHECK(Validador::horaValida("7:00"));
    CHECK(!Validador::horaValida("25:00"));

    TEST("Validador::fechaValida (formato, meses y bisiestos)");
    CHECK(Validador::fechaValida("2026-11-05"));
    CHECK(Validador::fechaValida("2028-02-29"));
    CHECK(!Validador::fechaValida("2027-02-29"));
    CHECK(!Validador::fechaValida("2026-04-31"));
    CHECK(!Validador::fechaValida("2026-13-05"));
    CHECK(!Validador::fechaValida("05/11/2026"));

    TEST("Validador::codigoAulaValido");
    CHECK(Validador::codigoAulaValido("A101"));
    CHECK(Validador::codigoAulaValido("A110"));
    CHECK(Validador::codigoAulaValido("B410"));
    CHECK(!Validador::codigoAulaValido("A111"));
    CHECK(!Validador::codigoAulaValido("A100"));
    CHECK(!Validador::codigoAulaValido("A501"));
    CHECK(!Validador::codigoAulaValido("C101"));
    CHECK(!Validador::codigoAulaValido("a101"));

    TEST("Validador::nombreValido");
    CHECK(Validador::nombreValido("Maria Lopez"));
    CHECK(!Validador::nombreValido("Ma"));
    CHECK(!Validador::nombreValido("Juan123"));
    CHECK(!Validador::nombreValido("Juan  Perez"));
    CHECK(!Validador::nombreValido("Juan;Perez"));

    TEST("Validador::materiaValida");
    CHECK(Validador::materiaValida("Calculo 2"));
    CHECK(!Validador::materiaValida("ab"));
    CHECK(!Validador::materiaValida("Fisica;2"));
}

// ---------- Docente / Aula ----------
void test_Docente_Aula() {
    TEST("Docente::getters");
    Docente d(C1, "Ana Torres", "Calculo 1");
    CHECK(d.getCedula() == C1 && d.getNombre() == "Ana Torres" && d.getMateria() == "Calculo 1");

    TEST("Docente::aLinea / desdeLinea");
    CHECK(d.aLinea() == C1 + ";Ana Torres;Calculo 1");
    Docente e;
    CHECK(Docente::desdeLinea(d.aLinea(), e) && e.getNombre() == "Ana Torres");
    CHECK(!Docente::desdeLinea("1;a;b", e));
    CHECK(!Docente::desdeLinea("1710034066;Ana Torres;Calculo 1", e));
    CHECK(!Docente::desdeLinea("solo texto", e));

    TEST("Aula::getCodigo / getters");
    CHECK(Aula('A', 1, 1).getCodigo() == "A101");
    CHECK(Aula('A', 2, 10).getCodigo() == "A210");
    CHECK(Aula('B', 4, 10).getCodigo() == "B410");
    Aula a('B', 3, 7);
    CHECK(a.getBloque() == 'B' && a.getPiso() == 3 && a.getNumero() == 7);

    TEST("Aula::indice / desdeIndice / indiceDeCodigo");
    CHECK(Aula('A', 1, 1).indice() == 0);
    CHECK(Aula('A', 2, 1).indice() == 10);
    CHECK(Aula('B', 1, 1).indice() == 40);
    CHECK(Aula('B', 4, 10).indice() == 79);
    CHECK(Aula::desdeIndice(9).getCodigo() == "A110");
    CHECK(Aula::desdeIndice(40).getCodigo() == "B101");
    bool ida_vuelta = true;
    for (int i = 0; i < Aula::TOTAL; ++i) {
        Aula x = Aula::desdeIndice(i);
        if (x.indice() != i || Aula::indiceDeCodigo(x.getCodigo()) != i) ida_vuelta = false;
    }
    CHECK(ida_vuelta);
    CHECK(Aula::indiceDeCodigo("xx") == -1);
}

// ---------- Franja ----------
void test_Franja() {
    Franja f(1, Hora(7, 0), Hora(9, 0));
    TEST("Franja::getters");
    CHECK(f.getIndice() == 1 && f.getInicio() == Hora(7, 0) && f.getFin() == Hora(9, 0));

    TEST("Franja::cierreTolerancia");
    CHECK(f.cierreTolerancia() == Hora(7, 10));

    TEST("Franja::contiene");
    CHECK(f.contiene(Hora(7, 0)));
    CHECK(f.contiene(Hora(8, 59)));
    CHECK(!f.contiene(Hora(9, 0)));
    CHECK(!f.contiene(Hora(6, 59)));

    TEST("Franja::enTolerancia (limites)");
    CHECK(f.enTolerancia(Hora(7, 0)));
    CHECK(f.enTolerancia(Hora(7, 10)));
    CHECK(!f.enTolerancia(Hora(7, 11)));
    CHECK(!f.enTolerancia(Hora(6, 59)));

    TEST("Franja::aTexto");
    CHECK(f.aTexto() == "07:00-09:00");
}

// ---------- Registro ----------
void test_Registro() {
    Registro r(HOY, C1, "Ana Torres", "Calculo 1", "A101", 1, Hora(7, 5));
    TEST("Registro::getters / estaAbierto");
    CHECK(r.getFecha() == HOY && r.getCedula() == C1 && r.getNombre() == "Ana Torres");
    CHECK(r.getMateria() == "Calculo 1" && r.getAula() == "A101" && r.getFranja() == 1);
    CHECK(r.getEntrada() == Hora(7, 5));
    CHECK(r.estaAbierto());

    TEST("Registro::aLinea (abierto) / aTexto");
    CHECK(r.aLinea() == HOY + ";" + C1 + ";Ana Torres;Calculo 1;A101;1;07:05;--:--");
    CHECK(r.aTexto().find("Salida --:--") != std::string::npos);

    TEST("Registro::cerrar / getSalida");
    r.cerrar(Hora(7, 30));
    CHECK(!r.estaAbierto() && r.getSalida() == Hora(7, 30));
    CHECK(r.aLinea() == HOY + ";" + C1 + ";Ana Torres;Calculo 1;A101;1;07:05;07:30");
    CHECK(r.aTexto().find("Salida 07:30") != std::string::npos);

    TEST("Registro::desdeLinea");
    Registro x;
    CHECK(Registro::desdeLinea(r.aLinea(), x) && !x.estaAbierto() && x.getSalida() == Hora(7, 30));
    CHECK(Registro::desdeLinea(HOY + ";" + C1 + ";Ana Torres;Calculo 1;A101;1;07:05;--:--", x) && x.estaAbierto());
    CHECK(!Registro::desdeLinea(HOY + ";" + C1 + ";Ana Torres;Calculo 1;A101;8;07:05;--:--", x));
    CHECK(!Registro::desdeLinea(HOY + ";" + C1 + ";Ana Torres;Calculo 1;C101;1;07:05;--:--", x));
    CHECK(!Registro::desdeLinea(HOY + ";" + C1 + ";Ana Torres;A101;1;07:05;--:--", x));
    CHECK(!Registro::desdeLinea("basura", x));
}

// ---------- Tutoria ----------
void test_Tutoria() {
    Tutoria t(HOY, 2, C1, "Ana Torres", "Calculo 1", "A103");
    TEST("Tutoria::getters / setAula");
    CHECK(t.getFecha() == HOY && t.getFranja() == 2 && t.getCedula() == C1);
    CHECK(t.getNombre() == "Ana Torres" && t.getMateria() == "Calculo 1" && t.getAula() == "A103");
    t.setAula("A104");
    CHECK(t.getAula() == "A104");

    TEST("Tutoria::aTexto / aLinea");
    CHECK(t.aTexto().find("A104") != std::string::npos);
    CHECK(t.aLinea() == HOY + ";2;" + C1 + ";Ana Torres;Calculo 1;A104");

    TEST("Tutoria::desdeLinea");
    Tutoria x;
    CHECK(Tutoria::desdeLinea(t.aLinea(), x) && x.getAula() == "A104" && x.getFranja() == 2);
    CHECK(!Tutoria::desdeLinea(HOY + ";9;" + C1 + ";Ana Torres;Calculo 1;A104", x));
    CHECK(!Tutoria::desdeLinea(HOY + ";2;" + C1 + ";Ana Torres;Calculo 1;Z104", x));
    CHECK(!Tutoria::desdeLinea("basura", x));
}

// ---------- TablaHash (hash cerrado) ----------
void test_TablaHash() {
    // Con capacidad 80: hash("A")=65, hash("Bc")=65, hash("CD")=65 (colisión triple)
    // hash("O")=79 y hash("A@")=79 (para probar el salto circular)
    auto tut = [](const std::string& ced) { return Tutoria(HOY, 1, ced, "Nombre Prueba", "Materia Uno", ""); };

    TEST("TablaHash::constructor / capacidad / tamanio");
    TablaHash t;
    CHECK(t.capacidad() == 80 && t.tamanio() == 0);

    TEST("TablaHash::hash");
    CHECK(t.hash("") == 0);
    CHECK(t.hash("A") == 65);
    CHECK(t.hash("AB") == 1);
    CHECK(t.hash("Bc") == 65 && t.hash("CD") == 65);
    CHECK(t.hash(C1) < 80);

    TEST("TablaHash::insertar (sin colision y con colision: pasa a la siguiente)");
    int s = 0;
    CHECK(t.insertar(tut("A"), nullptr, &s) == 65 && s == 1);
    CHECK(t.insertar(tut("Bc"), nullptr, &s) == 66 && s == 2);
    CHECK(t.insertar(tut("CD"), nullptr, &s) == 67 && s == 3);
    CHECK(t.tamanio() == 3);
    CHECK(t.obtener(65)->getAula() == Aula::desdeIndice(65).getCodigo());

    TEST("TablaHash::insertar (salto circular al final de la tabla)");
    CHECK(t.insertar(tut("O")) == 79);
    CHECK(t.insertar(tut("A@")) == 0);

    TEST("TablaHash::insertar (casillas bloqueadas desde fuera)");
    TablaHash u;
    s = 0;
    CHECK(u.insertar(tut("A"), [](std::size_t p) { return p == 65 || p == 66; }, &s) == 67 && s == 3);

    TEST("TablaHash::insertar (tabla llena => -1)");
    TablaHash chica(3);
    CHECK(chica.insertar(tut("a")) >= 0 && chica.insertar(tut("b")) >= 0 && chica.insertar(tut("c")) >= 0);
    CHECK(chica.insertar(tut("d")) == -1);

    TEST("TablaHash::buscar / obtener");
    CHECK(t.buscar("A") == 65 && t.buscar("Bc") == 66 && t.buscar("CD") == 67);
    CHECK(t.buscar("zz") == -1);
    CHECK(t.obtener(65)->getCedula() == "A");
    CHECK(t.obtener(1) == nullptr && t.obtener(500) == nullptr);

    TEST("TablaHash::eliminar (lo demas sigue encontrandose)");
    CHECK(t.eliminar("A"));
    CHECK(t.buscar("A") == -1 && t.buscar("Bc") == 66 && t.buscar("CD") == 67);
    CHECK(!t.eliminar("A"));
    CHECK(t.tamanio() == 4);

    TEST("TablaHash::colocar");
    TablaHash c;
    CHECK(c.colocar(10, tut("X")) && c.obtener(10)->getAula() == "A201");
    CHECK(!c.colocar(10, tut("Y")));
    CHECK(!c.colocar(999, tut("Y")));
}

// ---------- Calendario (feriados + busqueda binaria) ----------
void test_Calendario() {
    Calendario c;
    TEST("Calendario::constructor / total / lista");
    CHECK(c.total() == 22 && c.lista().size() == 22);
    bool ordenada = true;
    for (std::size_t i = 1; i < c.lista().size(); ++i)
        if (!(c.lista()[i - 1].fecha < c.lista()[i].fecha)) ordenada = false;
    CHECK(ordenada);

    TEST("Calendario::buscarBinario");
    int pasos = 0;
    CHECK(c.buscarBinario("2027-02-08", &pasos) >= 0 && pasos >= 1 && pasos <= 5);
    CHECK(c.buscarBinario("2026-01-01") == 0);                         // primero
    CHECK(c.buscarBinario("2027-12-25") == 21);                        // ultimo
    CHECK(c.buscarBinario("2027-02-10", &pasos) == -1 && pasos <= 5);
    CHECK(c.buscarBinario("2020-01-01") == -1 && c.buscarBinario("2030-01-01") == -1);

    TEST("Calendario::esFestivo / nombreFestivo");
    CHECK(c.esFestivo("2026-12-25") && c.esFestivo("2027-02-09") && c.esFestivo("2027-04-30"));
    CHECK(!c.esFestivo("2026-11-05") && !c.esFestivo("2027-05-01"));   // 1 de mayo 2027 se traslado
    CHECK(c.nombreFestivo("2027-02-08") == "Carnaval");
    CHECK(c.nombreFestivo("2026-11-05").empty());

    TEST("Calendario::cubreAnio");
    CHECK(c.cubreAnio("2026-05-05") && c.cubreAnio("2027-07-01"));
    CHECK(!c.cubreAnio("2030-01-01"));

    TEST("Calendario::sumarDias");
    CHECK(Calendario::sumarDias("2026-12-31", 1) == "2027-01-01");
    CHECK(Calendario::sumarDias("2028-02-28", 1) == "2028-02-29");
    CHECK(Calendario::sumarDias("2027-03-01", -1) == "2027-02-28");
    CHECK(Calendario::sumarDias("2027-01-01", 365) == "2028-01-01");
    CHECK(Calendario::sumarDias("mala", 1) == "mala");

    TEST("Calendario::diaSemana");
    CHECK(Calendario::diaSemana("2027-01-01") == "viernes");
    CHECK(Calendario::diaSemana("2026-12-25") == "viernes");
    CHECK(Calendario::diaSemana("2027-02-08") == "lunes");
    CHECK(Calendario::diaSemana("2026-11-05") == "jueves");
    CHECK(Calendario::diaSemana("2027-12-25") == "sabado");
    CHECK(Calendario::diaSemana("mala").empty());

    TEST("Calendario::siguientesDisponibles (salta feriados seguidos)");
    std::vector<std::string> a = c.siguientesDisponibles("2027-02-08", 3);
    CHECK((a == std::vector<std::string>{"2027-02-10", "2027-02-11", "2027-02-12"}));
    std::vector<std::string> b = c.siguientesDisponibles("2027-11-01", 2);
    CHECK((b == std::vector<std::string>{"2027-11-03", "2027-11-04"}));

    TEST("Calendario::esFinDeSemana / esDiaHabil");
    CHECK(Calendario::esFinDeSemana("2026-11-07") && Calendario::esFinDeSemana("2026-11-08"));   // sab, dom
    CHECK(!Calendario::esFinDeSemana("2026-11-06") && !Calendario::esFinDeSemana("2026-11-09")); // vie, lun
    CHECK(!Calendario::esFinDeSemana("mala"));
    CHECK(c.esDiaHabil("2026-11-05"));                    // jueves normal
    CHECK(!c.esDiaHabil("2026-11-07"));                   // sabado
    CHECK(!c.esDiaHabil("2027-02-08"));                   // lunes feriado
    CHECK(!c.esDiaHabil("2027-12-25"));                   // feriado que cae sabado

    TEST("Calendario::siguientesDisponibles (salta fines de semana)");
    std::vector<std::string> e = c.siguientesDisponibles("2027-02-12", 3);   // viernes
    CHECK((e == std::vector<std::string>{"2027-02-15", "2027-02-16", "2027-02-17"}));
    CHECK(c.siguientesDisponibles("2027-10-08", 1)[0] == "2027-10-11");      // vie feriado -> lunes
    for (const std::string& f : c.siguientesDisponibles("2027-01-01", 30))
        CHECK(!Calendario::esFinDeSemana(f) && !c.esFestivo(f));

    TEST("Calendario::cargarDesdeLineas / aLineas");
    Calendario d;
    std::size_t malas = d.cargarDesdeLineas({"2027-05-01;Dia B", "2027-01-01;Dia A", "mala", "2027-01-01;Repetido"});
    CHECK(malas == 1 && d.total() == 2);
    CHECK(d.esFestivo("2027-01-01") && d.esFestivo("2027-05-01") && !d.esFestivo("2027-02-08"));
    CHECK(d.aLineas()[0] == "2027-01-01;Dia A");
    d.cargarDesdeLineas({"basura"});          // sin lineas validas: conserva la lista
    CHECK(d.total() == 2);
}

// ---------- GrafoAulas ----------
void test_Grafo() {
    GrafoAulas g;
    TEST("GrafoAulas::constructor / totalNodos / totalAristas / existeNodo");
    CHECK(g.totalNodos() == 88);      // 80 aulas + 8 escaleras
    CHECK(g.totalAristas() == 95);    // 72 pasillos + 16 accesos + 6 subidas + 1 pasillo entre bloques
    CHECK(g.existeNodo("A101") && g.existeNodo("B410") && g.existeNodo("ESC-B4"));
    CHECK(!g.existeNodo("Z999") && !g.existeNodo("A111"));

    TEST("GrafoAulas::caminoMasCorto (mismo piso)");
    Camino c0 = g.caminoMasCorto("A101", "A101");
    CHECK(c0.existe && c0.distancia == 0 && c0.nodos.size() == 1);
    Camino c1 = g.caminoMasCorto("A101", "A102");
    CHECK(c1.existe && c1.distancia == 4 && c1.nodos.size() == 2);
    CHECK(g.caminoMasCorto("A101", "A110").distancia == 36);
    CHECK(g.caminoMasCorto("A105", "A106").distancia == 4);            // directo, no por la escalera

    TEST("GrafoAulas::caminoMasCorto (distinto piso, mismo bloque)");
    Camino c2 = g.caminoMasCorto("A101", "A201");
    CHECK(c2.existe && c2.distancia == 50);
    CHECK(c2.nodos.front() == "A101" && c2.nodos.back() == "A201");
    bool porEscalera = false;
    for (const std::string& n : c2.nodos) if (n == "ESC-A1") porEscalera = true;
    CHECK(porEscalera);

    TEST("GrafoAulas::caminoMasCorto (distinto bloque y piso)");
    CHECK(g.caminoMasCorto("A101", "B101").distancia == 68);
    Camino c3 = g.caminoMasCorto("A101", "B410");
    CHECK(c3.existe && c3.distancia == 104);
    CHECK(g.caminoMasCorto("B410", "A101").distancia == 104);          // simetrico

    TEST("GrafoAulas::caminoMasCorto (nodos invalidos)");
    CHECK(!g.caminoMasCorto("Z999", "A101").existe);
    CHECK(!g.caminoMasCorto("A101", "Z999").existe);

    TEST("GrafoAulas::aTexto");
    CHECK(g.aTexto(c1) == "A101 -> A102  (4 m)");
    CHECK(g.aTexto(Camino()) == "(sin camino)");

    TEST("GrafoAulas::generarHTML");
    std::string h = g.generarHTML(c3, {"A103"}, {"B206"});
    CHECK(h.find("<svg") != std::string::npos && h.find("104 m") != std::string::npos);
    CHECK(h.find("data-estado=\"origen\"") != std::string::npos);
    CHECK(h.find("data-estado=\"destino\"") != std::string::npos);
    CHECK(h.find("data-estado=\"ocupada\"") != std::string::npos);
    CHECK(h.find("data-estado=\"tutoria\"") != std::string::npos);
    CHECK(h.find("data-estado=\"escalera\"") != std::string::npos);
    std::string vacio = g.generarHTML(Camino(), {}, {});
    CHECK(vacio.find("data-estado=\"ocupada\"") == std::string::npos);
    CHECK(vacio.find("data-estado=\"origen\"") == std::string::npos);
    CHECK(vacio.find("Sin ruta seleccionada") != std::string::npos);

    TEST("GrafoAulas::exportarHTML");
    const std::string ruta = "tmp_test_mapa.html";
    CHECK(g.exportarHTML(ruta, c3, {}, {}));
    std::vector<std::string> lineas;
    CHECK(Archivo::leerLineas(ruta, lineas) && lineas.size() > 50);
    std::remove(ruta.c_str());
    CHECK(!g.exportarHTML("/ruta/que/no/existe/m.html", c3, {}, {}));
}

// ---------- Archivo ----------
void test_Archivo() {
    const std::string ruta = "tmp_test_archivo.txt";
    TEST("Archivo::escribirLineas / leerLineas");
    std::vector<std::string> in{"uno;1", "dos;2"}, out;
    CHECK(Archivo::escribirLineas(ruta, in));
    CHECK(Archivo::leerLineas(ruta, out));
    CHECK(in == out);
    std::remove(ruta.c_str());
    CHECK(!Archivo::leerLineas("no_existe_registro_aulas.txt", out));
    CHECK(!Archivo::escribirLineas("/ruta/que/no/existe/x.txt", in));

    TEST("Archivo::escribirTexto");
    CHECK(Archivo::escribirTexto(ruta, "hola\nmundo\n"));
    CHECK(Archivo::leerLineas(ruta, out) && out.size() == 2 && out[1] == "mundo");
    std::remove(ruta.c_str());
    CHECK(!Archivo::escribirTexto("/ruta/que/no/existe/x.txt", "x"));
}

// ---------- SistemaRegistro ----------
void test_Sistema_catalogo() {
    TEST("SistemaRegistro::constructor (80 aulas, 7 franjas)");
    SistemaRegistro s;
    CHECK(s.totalAulas() == 80);
    CHECK(s.totalFranjas() == 7);

    TEST("SistemaRegistro::existeAula");
    CHECK(s.existeAula("A101") && s.existeAula("A110") && s.existeAula("A410"));
    CHECK(s.existeAula("B101") && s.existeAula("B410"));
    CHECK(!s.existeAula("A111") && !s.existeAula("C101") && !s.existeAula("A501"));

    TEST("SistemaRegistro::franjaPorIndice / franjaDe");
    CHECK(s.franjaPorIndice(1)->aTexto() == "07:00-09:00");
    CHECK(s.franjaPorIndice(7)->aTexto() == "19:00-21:00");
    CHECK(s.franjaPorIndice(8) == nullptr);
    CHECK(s.franjaDe(Hora(7, 0))->getIndice() == 1);
    CHECK(s.franjaDe(Hora(8, 59))->getIndice() == 1);
    CHECK(s.franjaDe(Hora(9, 0))->getIndice() == 2);
    CHECK(s.franjaDe(Hora(20, 59))->getIndice() == 7);
    CHECK(s.franjaDe(Hora(21, 0)) == nullptr);
    CHECK(s.franjaDe(Hora(6, 59)) == nullptr);
}

void test_Sistema_docentes() {
    SistemaRegistro s;
    TEST("SistemaRegistro::agregarDocente");
    CHECK(s.agregarDocente(C1, "Ana Torres", "Calculo 1") == Resultado::OK);
    CHECK(s.agregarDocente(C1, "Ana Torres", "Calculo 1") == Resultado::DOCENTE_DUPLICADO);
    CHECK(s.agregarDocente("123", "Ana Torres", "Calculo 1") == Resultado::CEDULA_INVALIDA);
    CHECK(s.agregarDocente(C2, "X1", "Fisica") == Resultado::NOMBRE_INVALIDO);
    CHECK(s.agregarDocente(C2, "Luis Mora", "@@") == Resultado::MATERIA_INVALIDA);
    CHECK(s.agregarDocente(C2, "Luis Mora", "Fisica 2") == Resultado::OK);

    TEST("SistemaRegistro::buscarDocente / totalDocentes");
    CHECK(s.buscarDocente(C1) != nullptr && s.buscarDocente(C1)->getMateria() == "Calculo 1");
    CHECK(s.buscarDocente(C3) == nullptr);
    CHECK(s.totalDocentes() == 2);

    TEST("SistemaRegistro::reporteDocentes");
    CHECK(s.reporteDocentes().find("Ana Torres | Calculo 1") != std::string::npos);
    SistemaRegistro v;
    CHECK(v.reporteDocentes() == "(sin docentes)\n");
}

void test_Sistema_entrada() {
    SistemaRegistro t; cargarDocentes(t);
    TEST("SistemaRegistro::registrarEntrada (dentro de tolerancia)");
    Registro reg;
    CHECK(t.registrarEntrada(C1, "A101", T("07:05"), &reg) == Resultado::OK);
    CHECK(reg.getAula() == "A101" && reg.getFranja() == 1 && reg.getEntrada() == Hora(7, 5) && reg.estaAbierto());
    CHECK(t.totalRegistros() == 1);

    TEST("SistemaRegistro::registrarEntrada (mismo curso, otro docente => ocupado)");
    CHECK(t.registrarEntrada(C2, "A101", T("07:06")) == Resultado::AULA_OCUPADA);

    TEST("SistemaRegistro::registrarEntrada (repetido / otro curso)");
    CHECK(t.registrarEntrada(C1, "A101", T("07:07")) == Resultado::YA_REGISTRADO);
    CHECK(t.registrarEntrada(C1, "A102", T("07:07")) == Resultado::DOCENTE_EN_OTRA_AULA);

    TEST("SistemaRegistro::registrarEntrada (limite exacto 10 min y 11 min)");
    CHECK(t.registrarEntrada(C2, "A102", T("07:10")) == Resultado::OK);
    CHECK(t.registrarEntrada(C3, "A103", T("07:11")) == Resultado::FUERA_DE_TOLERANCIA);
    CHECK(t.registrarEntrada(C3, "A103", T("08:30")) == Resultado::FUERA_DE_TOLERANCIA);

    TEST("SistemaRegistro::registrarEntrada (fuera del horario 07:00-21:00)");
    CHECK(t.registrarEntrada(C3, "A103", T("06:59")) == Resultado::FUERA_DE_HORARIO);
    CHECK(t.registrarEntrada(C3, "A103", T("21:00")) == Resultado::FUERA_DE_HORARIO);

    TEST("SistemaRegistro::registrarEntrada (validaciones)");
    CHECK(t.registrarEntrada(C3, "A111", T("07:05")) == Resultado::AULA_INVALIDA);
    CHECK(t.registrarEntrada(C3, "xx", T("07:05")) == Resultado::AULA_INVALIDA);
    CHECK(t.registrarEntrada("1", "A103", T("07:05")) == Resultado::CEDULA_INVALIDA);
    CHECK(t.registrarEntrada(C4, "A103", T("07:05")) == Resultado::DOCENTE_NO_EXISTE);
    CHECK(t.registrarEntrada(C3, "A103", T("07:05", "mala")) == Resultado::FECHA_INVALIDA);
    CHECK(t.registrarEntrada(C3, "B410", T("07:05")) == Resultado::OK);

    TEST("SistemaRegistro::registrarEntrada (franjas seguidas: se registra en cada una)");
    SistemaRegistro u; cargarDocentes(u);
    CHECK(u.registrarEntrada(C1, "A101", T("07:05")) == Resultado::OK);
    CHECK(u.registrarEntrada(C1, "A101", T("08:55")) == Resultado::FUERA_DE_TOLERANCIA);
    CHECK(u.registrarEntrada(C1, "A101", T("09:03")) == Resultado::OK);
    CHECK(u.totalRegistros() == 2);
    CHECK(u.reporteRegistros().find("Salida 09:00") != std::string::npos);
}

void test_Sistema_feriados() {
    SistemaRegistro s; cargarDocentes(s);
    TEST("SistemaRegistro::registrarEntrada (feriado: no se puede ingresar)");
    CHECK(s.registrarEntrada(C1, "A101", T("07:05", "2027-02-08")) == Resultado::DIA_FESTIVO);   // Carnaval
    CHECK(s.registrarEntrada(C1, "A101", T("07:05", "2026-12-25")) == Resultado::DIA_FESTIVO);   // Navidad
    CHECK(s.registrarEntrada(C1, "A101", T("07:05", "2027-04-30")) == Resultado::DIA_FESTIVO);   // trasladado
    CHECK(s.totalRegistros() == 0);

    TEST("SistemaRegistro::registrarEntrada (dia siguiente al feriado si se puede)");
    CHECK(s.registrarEntrada(C1, "A101", T("07:05", "2027-02-10")) == Resultado::OK);

    TEST("SistemaRegistro::registrarEntrada (sabado y domingo no se puede ingresar)");
    CHECK(s.registrarEntrada(C1, "A102", T("07:05", "2026-11-07")) == Resultado::FIN_DE_SEMANA);   // sabado
    CHECK(s.registrarEntrada(C1, "A102", T("07:05", "2026-11-08")) == Resultado::FIN_DE_SEMANA);   // domingo
    CHECK(s.registrarEntrada(C1, "A102", T("07:05", "2027-12-25")) == Resultado::DIA_FESTIVO);     // feriado en sabado
    CHECK(s.registrarEntrada(C1, "A102", T("07:05", "2026-11-09")) == Resultado::OK);              // lunes

    TEST("SistemaRegistro::diasDisponibles / calendario");
    std::vector<std::string> d = s.diasDisponibles("2027-02-08", 3);
    CHECK((d == std::vector<std::string>{"2027-02-10", "2027-02-11", "2027-02-12"}));
    CHECK(s.calendario().esFestivo("2027-02-08") && !s.calendario().esFestivo("2027-02-10"));
}

void test_Sistema_salida() {
    SistemaRegistro v; cargarDocentes(v);
    TEST("SistemaRegistro::registrarSalida (libera el curso para el siguiente docente)");
    CHECK(v.registrarEntrada(C1, "A101", T("07:02")) == Resultado::OK);
    CHECK(!v.aulaDisponible("A101", T("07:04")));
    Registro cerrado;
    CHECK(v.registrarSalida(C1, T("07:05"), &cerrado) == Resultado::OK);
    CHECK(cerrado.getAula() == "A101" && !cerrado.estaAbierto() && cerrado.getSalida() == Hora(7, 5));
    CHECK(v.aulaDisponible("A101", T("07:06")));
    CHECK(v.registrarEntrada(C2, "A101", T("07:08")) == Resultado::OK);
    CHECK(v.totalRegistros() == 2);

    TEST("SistemaRegistro::registrarSalida (errores)");
    CHECK(v.registrarSalida(C1, T("07:09")) == Resultado::SIN_REGISTRO_ACTIVO);
    CHECK(v.registrarSalida(C3, T("07:09")) == Resultado::SIN_REGISTRO_ACTIVO);
    CHECK(v.registrarSalida(C2, T("22:00")) == Resultado::SIN_REGISTRO_ACTIVO);
    CHECK(v.registrarSalida(C4, T("07:09")) == Resultado::DOCENTE_NO_EXISTE);
    CHECK(v.registrarSalida("1", T("07:09")) == Resultado::CEDULA_INVALIDA);
    CHECK(v.registrarSalida(C2, T("07:09", "mala")) == Resultado::FECHA_INVALIDA);
}

void test_Sistema_tutorias() {
    TablaHash ref;
    SistemaRegistro s; cargarDocentes(s);

    TEST("SistemaRegistro::aulaPorHash");
    CHECK(s.aulaPorHash(C1) == Aula::desdeIndice(static_cast<int>(ref.hash(C1))).getCodigo());

    TEST("SistemaRegistro::agendarTutoria (aula que indica el hash)");
    Tutoria t; int sondeos = 0;
    CHECK(s.agendarTutoria(C1, HOY, 1, &t, &sondeos) == Resultado::OK);
    CHECK(t.getAula() == s.aulaPorHash(C1) && sondeos == 1);
    CHECK(s.totalTutorias() == 1);

    TEST("SistemaRegistro::agendarTutoria (duplicada y validaciones)");
    CHECK(s.agendarTutoria(C1, HOY, 1) == Resultado::TUTORIA_DUPLICADA);
    CHECK(s.agendarTutoria(C1, HOY, 2) == Resultado::OK);             // otra franja si se puede
    CHECK(s.agendarTutoria("1", HOY, 1) == Resultado::CEDULA_INVALIDA);
    CHECK(s.agendarTutoria(C2, "mala", 1) == Resultado::FECHA_INVALIDA);
    CHECK(s.agendarTutoria(C2, HOY, 0) == Resultado::FRANJA_INVALIDA);
    CHECK(s.agendarTutoria(C2, HOY, 8) == Resultado::FRANJA_INVALIDA);
    CHECK(s.agendarTutoria(C4, HOY, 1) == Resultado::DOCENTE_NO_EXISTE);

    TEST("SistemaRegistro::agendarTutoria (feriado)");
    CHECK(s.agendarTutoria(C2, "2027-02-08", 1) == Resultado::DIA_FESTIVO);

    TEST("SistemaRegistro::agendarTutoria (fin de semana)");
    CHECK(s.agendarTutoria(C2, "2026-11-07", 1) == Resultado::FIN_DE_SEMANA);
    CHECK(s.agendarTutoria(C2, "2026-11-08", 1) == Resultado::FIN_DE_SEMANA);

    TEST("SistemaRegistro::agendarTutoria (aula con clase => pasa a la siguiente)");
    SistemaRegistro b; cargarDocentes(b);
    std::string casa = b.aulaPorHash(C2);
    CHECK(b.registrarEntrada(C3, casa, T("07:05")) == Resultado::OK);   // clase en el aula del hash
    Tutoria t2; sondeos = 0;
    CHECK(b.agendarTutoria(C2, HOY, 1, &t2, &sondeos) == Resultado::OK);
    int idxCasa = Aula::indiceDeCodigo(casa);
    CHECK(t2.getAula() == Aula::desdeIndice((idxCasa + 1) % 80).getCodigo() && sondeos == 2);

    TEST("SistemaRegistro::agendarTutoria (colision entre tutorias: pasa a la siguiente aula)");
    SistemaRegistro c;
    std::string p1, p2;                       // dos cédulas distintas con el mismo hash
    for (int i = 1; i <= 300 && p2.empty(); ++i)
        for (int j = i + 1; j <= 300 && p2.empty(); ++j)
            if (ref.hash(cedulaNum(i)) == ref.hash(cedulaNum(j))) { p1 = cedulaNum(i); p2 = cedulaNum(j); }
    CHECK(!p2.empty());
    c.agregarDocente(p1, "Docente Uno", "Materia Uno");
    c.agregarDocente(p2, "Docente Dos", "Materia Dos");
    Tutoria ta, tb; int s1 = 0, s2 = 0;
    CHECK(c.agendarTutoria(p1, HOY, 3, &ta, &s1) == Resultado::OK && s1 == 1);
    CHECK(c.agendarTutoria(p2, HOY, 3, &tb, &s2) == Resultado::OK && s2 == 2);
    CHECK(ta.getAula() == c.aulaPorHash(p1) && c.aulaPorHash(p1) == c.aulaPorHash(p2));
    CHECK(tb.getAula() == Aula::desdeIndice((Aula::indiceDeCodigo(ta.getAula()) + 1) % 80).getCodigo());
    CHECK(c.reporteTutorias().find("saltos: 1") != std::string::npos);

    TEST("SistemaRegistro::registrarEntrada (aula reservada por tutoria)");
    SistemaRegistro r; cargarDocentes(r);
    Tutoria tr;
    CHECK(r.agendarTutoria(C1, HOY, 1, &tr) == Resultado::OK);
    CHECK(r.registrarEntrada(C2, tr.getAula(), T("07:05")) == Resultado::AULA_RESERVADA);
    CHECK(r.registrarEntrada(C1, tr.getAula(), T("07:05")) == Resultado::OK);   // su propia reserva

    TEST("SistemaRegistro::cancelarTutoria");
    SistemaRegistro k; cargarDocentes(k);
    Tutoria tk;
    k.agendarTutoria(C1, HOY, 1, &tk);
    CHECK(k.registrarEntrada(C2, tk.getAula(), T("07:05")) == Resultado::AULA_RESERVADA);
    CHECK(k.cancelarTutoria(C1, HOY, 1) == Resultado::OK);
    CHECK(k.totalTutorias() == 0);
    CHECK(k.cancelarTutoria(C1, HOY, 1) == Resultado::TUTORIA_NO_EXISTE);
    CHECK(k.cancelarTutoria("1", HOY, 1) == Resultado::CEDULA_INVALIDA);
    CHECK(k.cancelarTutoria(C1, "mala", 1) == Resultado::FECHA_INVALIDA);
    CHECK(k.cancelarTutoria(C1, HOY, 9) == Resultado::FRANJA_INVALIDA);
    CHECK(k.registrarEntrada(C2, tk.getAula(), T("07:05")) == Resultado::OK);   // ya liberada

    TEST("SistemaRegistro::agendarTutoria (sin aulas libres: 80 docentes y uno mas)");
    SistemaRegistro lleno;
    for (int i = 1; i <= 81; ++i) lleno.agregarDocente(cedulaNum(i), "Docente Prueba", "Materia Uno");
    bool todasOk = true;
    for (int i = 1; i <= 80; ++i)
        if (lleno.agendarTutoria(cedulaNum(i), HOY, 1) != Resultado::OK) todasOk = false;
    CHECK(todasOk && lleno.totalTutorias() == 80);
    CHECK(lleno.agendarTutoria(cedulaNum(81), HOY, 1) == Resultado::SIN_AULAS_LIBRES);

    TEST("SistemaRegistro::reporteTutorias");
    CHECK(s.reporteTutorias().find("Ana Torres") != std::string::npos);
    CHECK(s.reporteTutorias().find("hash ->") != std::string::npos);
    SistemaRegistro vacio;
    CHECK(vacio.reporteTutorias() == "(sin tutorias)\n");
}

void test_Sistema_consultas() {
    SistemaRegistro s; cargarDocentes(s);
    s.registrarEntrada(C1, "A101", T("07:05"));

    TEST("SistemaRegistro::aulaDisponible / ocupanteDe");
    CHECK(!s.aulaDisponible("A101", T("07:30")));
    CHECK(s.ocupanteDe("A101", T("07:30")).find("Ana Torres") != std::string::npos);
    CHECK(s.aulaDisponible("A102", T("07:30")));
    CHECK(s.ocupanteDe("A102", T("07:30")).empty());
    CHECK(s.aulaDisponible("A101", T("09:30")));
    CHECK(s.aulaDisponible("A101", T("07:30", "2026-11-06")));
    CHECK(!s.aulaDisponible("Z999", T("07:30")));

    TEST("SistemaRegistro::aulasOcupadas / aulasConTutoria");
    CHECK((s.aulasOcupadas(T("07:30")) == std::vector<std::string>{"A101"}));
    CHECK(s.aulasOcupadas(T("21:30")).empty());
    Tutoria t;
    s.agendarTutoria(C2, HOY, 1, &t);
    CHECK((s.aulasConTutoria(T("07:30")) == std::vector<std::string>{t.getAula()}));
    CHECK(s.aulasConTutoria(T("09:30")).empty());

    TEST("SistemaRegistro::cerrarVencidos");
    CHECK(s.cerrarVencidos(T("08:59")) == 0);
    CHECK(s.cerrarVencidos(T("09:00")) == 1);
    CHECK(s.cerrarVencidos(T("09:01")) == 0);
    SistemaRegistro w; cargarDocentes(w);
    w.registrarEntrada(C1, "A101", T("07:05", "2026-11-04"));
    CHECK(w.cerrarVencidos(T("07:00")) == 1);

    TEST("SistemaRegistro::totalAulas / totalFranjas / totalRegistros");
    CHECK(s.totalAulas() == 80 && s.totalFranjas() == 7 && s.totalRegistros() == 1);

    TEST("SistemaRegistro::reporteAulas / reporteRegistros");
    SistemaRegistro x; cargarDocentes(x);
    x.registrarEntrada(C1, "A101", T("07:05"));
    std::string rep = x.reporteAulas(T("07:30"));
    CHECK(rep.find("A1xx:") != std::string::npos && rep.find("B4xx:") != std::string::npos);
    CHECK(rep.find("A101*") != std::string::npos && rep.find("Ana Torres") != std::string::npos);
    CHECK(rep.find("A102 ") != std::string::npos);
    CHECK(rep.find("Reservados") == std::string::npos);
    x.agendarTutoria(C2, HOY, 1);
    CHECK(x.reporteAulas(T("07:30")).find("Reservados (tutoria)") != std::string::npos);
    CHECK(x.reporteAulas(T("22:00")).find("Fuera del horario") != std::string::npos);
    CHECK(x.reporteRegistros().find("A101") != std::string::npos);
    SistemaRegistro vacio;
    CHECK(vacio.reporteRegistros() == "(sin registros)\n");

    TEST("SistemaRegistro::reporteFeriados");
    CHECK(vacio.reporteFeriados().find("2027-02-08 (lunes) | Carnaval") != std::string::npos);

    TEST("resultadoATexto");
    CHECK(!resultadoATexto(Resultado::OK).empty());
    CHECK(resultadoATexto(Resultado::FUERA_DE_TOLERANCIA).find("10") != std::string::npos);
    CHECK(resultadoATexto(Resultado::AULA_OCUPADA).find("ocupado") != std::string::npos);
    CHECK(resultadoATexto(Resultado::DIA_FESTIVO).find("festivo") != std::string::npos);
    CHECK(resultadoATexto(Resultado::FIN_DE_SEMANA).find("laborables") != std::string::npos);
    CHECK(resultadoATexto(Resultado::SIN_AULAS_LIBRES).find("libres") != std::string::npos);
}

void test_Sistema_persistencia() {
    const std::string rd = "tmp_test_docentes.txt", rr = "tmp_test_registros.txt",
                      rt = "tmp_test_tutorias.txt", rf = "tmp_test_feriados.txt";
    std::remove(rd.c_str()); std::remove(rr.c_str()); std::remove(rt.c_str()); std::remove(rf.c_str());

    TEST("SistemaRegistro::guardar");
    SistemaRegistro sin;
    CHECK(!sin.guardar());                                      // sin rutas
    SistemaRegistro s(rd, rr, rt, rf);
    cargarDocentes(s);
    s.registrarEntrada(C1, "A101", T("07:05"));
    s.registrarEntrada(C2, "A102", T("07:06"));
    s.registrarSalida(C2, T("07:30"));
    Tutoria tut;
    s.agendarTutoria(C3, HOY, 2, &tut);
    CHECK(s.guardar());
    std::vector<std::string> lineas;
    CHECK(Archivo::leerLineas(rr, lineas) && lineas.size() == 2);
    CHECK(lineas[0] == HOY + ";" + C1 + ";Ana Torres;Calculo 1;A101;1;07:05;--:--");
    CHECK(lineas[1] == HOY + ";" + C2 + ";Luis Mora;Fisica 2;A102;1;07:06;07:30");
    CHECK(Archivo::leerLineas(rt, lineas) && lineas.size() == 1 && lineas[0] == tut.aLinea());

    TEST("SistemaRegistro::guardarFeriados");
    CHECK(s.guardarFeriados());
    CHECK(Archivo::leerLineas(rf, lineas) && lineas.size() == 22);
    CHECK(!sin.guardarFeriados());

    TEST("SistemaRegistro::cargar (restaura docentes, ocupacion y tutorias)");
    SistemaRegistro r(rd, rr, rt, rf);
    CHECK(r.cargar() == 0);
    CHECK(r.totalDocentes() == 3 && r.totalRegistros() == 2 && r.totalTutorias() == 1);
    CHECK(!r.aulaDisponible("A101", T("07:40")));
    CHECK(r.aulaDisponible("A102", T("07:40")));
    CHECK(r.registrarEntrada(C1, tut.getAula(), T("09:05")) == Resultado::AULA_RESERVADA);

    TEST("SistemaRegistro::cargar (feriados desde archivo)");
    Archivo::escribirLineas(rf, {"2026-11-05;Dia de prueba"});
    SistemaRegistro f(rd, rr, rt, rf);
    CHECK(f.cargar() == 0);
    CHECK(f.calendario().esFestivo(HOY) && !f.calendario().esFestivo("2027-02-08"));
    CHECK(f.registrarEntrada(C1, "A103", T("07:05")) == Resultado::DIA_FESTIVO);

    TEST("SistemaRegistro::cargar (ignora lineas invalidas)");
    { std::ofstream o(rr.c_str(), std::ios::app); o << "linea;rota\n"; }
    SistemaRegistro q(rd, rr, rt, rf);
    CHECK(q.cargar() == 1);
    CHECK(q.totalRegistros() == 2);

    std::remove(rd.c_str()); std::remove(rr.c_str()); std::remove(rt.c_str()); std::remove(rf.c_str());
    SistemaRegistro nuevo(rd, rr, rt, rf);
    CHECK(nuevo.cargar() == 0 && nuevo.totalDocentes() == 0);   // primera ejecucion
    CHECK(nuevo.calendario().total() == 22);                    // conserva feriados por defecto
}

int main() {
    test_ListaDoble(); test_Hora(); test_Instante(); test_Validador();
    test_Docente_Aula(); test_Franja(); test_Registro(); test_Tutoria();
    test_TablaHash(); test_Calendario(); test_Grafo(); test_Archivo();
    test_Sistema_catalogo(); test_Sistema_docentes(); test_Sistema_entrada();
    test_Sistema_feriados(); test_Sistema_salida(); test_Sistema_tutorias();
    test_Sistema_consultas(); test_Sistema_persistencia();
    std::cout << "\nTotal: " << total << " | Fallos: " << fallos << "\n";
    return fallos == 0 ? 0 : 1;
}
