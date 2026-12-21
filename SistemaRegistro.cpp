#include "SistemaRegistro.h"
#include "Validador.h"
#include "Archivo.h"
#include <vector>

std::string resultadoATexto(Resultado r) {
    switch (r) {
        case Resultado::OK: return "Operacion exitosa";
        case Resultado::CEDULA_INVALIDA: return "Cedula invalida";
        case Resultado::NOMBRE_INVALIDO: return "Nombre invalido (solo letras y espacios, 3-60)";
        case Resultado::MATERIA_INVALIDA: return "Materia invalida (letras, numeros y espacios, 3-60)";
        case Resultado::AULA_INVALIDA: return "Curso invalido (A101-A410 o B101-B410)";
        case Resultado::FECHA_INVALIDA: return "Fecha invalida (use YYYY-MM-DD)";
        case Resultado::FRANJA_INVALIDA: return "Franja invalida (1 a 7)";
        case Resultado::DOCENTE_NO_EXISTE: return "Docente no registrado";
        case Resultado::DOCENTE_DUPLICADO: return "El docente ya esta registrado";
        case Resultado::DIA_FESTIVO: return "Dia festivo: no se permite el ingreso a las aulas";
        case Resultado::FIN_DE_SEMANA: return "Fin de semana: solo se ingresa en dias laborables (lunes a viernes)";
        case Resultado::FUERA_DE_HORARIO: return "Fuera del horario de clases (07:00 - 21:00)";
        case Resultado::FUERA_DE_TOLERANCIA: return "Fuera del tiempo de tolerancia (10 min): no puede ingresar";
        case Resultado::AULA_OCUPADA: return "El curso ya esta ocupado por otro docente";
        case Resultado::AULA_RESERVADA: return "El curso esta reservado para la tutoria de otro docente";
        case Resultado::DOCENTE_EN_OTRA_AULA: return "El docente ya esta registrado en otro curso";
        case Resultado::YA_REGISTRADO: return "El docente ya esta registrado en este curso";
        case Resultado::SIN_REGISTRO_ACTIVO: return "El docente no tiene una clase activa";
        case Resultado::TUTORIA_DUPLICADA: return "El docente ya tiene una tutoria en esa fecha y franja";
        case Resultado::TUTORIA_NO_EXISTE: return "No existe esa tutoria";
        case Resultado::SIN_AULAS_LIBRES: return "No hay aulas libres en esa franja";
    }
    return "";
}

SistemaRegistro::SistemaRegistro(const std::string& rd, const std::string& rr,
                                 const std::string& rt, const std::string& rf)
    : rutaDocentes(rd), rutaRegistros(rr), rutaTutorias(rt), rutaFeriados(rf) {
    // 2 bloques x 4 pisos x 10 cursos = 80 aulas (A101..A110, A201..., B410)
    for (char b = 'A'; b <= 'B'; ++b)
        for (int p = 1; p <= 4; ++p)
            for (int n = 1; n <= 10; ++n)
                aulas.insertarFinal(Aula(b, p, n));
    // 7 franjas de 2 horas: 07-09, 09-11, ..., 19-21
    for (int i = 0; i < NUM_FRANJAS; ++i) {
        int ini = HORA_INICIO + i * DURACION;
        franjas.insertarFinal(Franja(i + 1, Hora(ini, 0), Hora(ini + DURACION, 0)));
    }
}

Resultado SistemaRegistro::agregarDocente(const std::string& cedula, const std::string& nombre,
                                          const std::string& materia) {
    if (!Validador::cedulaValida(cedula)) return Resultado::CEDULA_INVALIDA;
    if (!Validador::nombreValido(nombre)) return Resultado::NOMBRE_INVALIDO;
    if (!Validador::materiaValida(materia)) return Resultado::MATERIA_INVALIDA;
    if (buscarDocente(cedula)) return Resultado::DOCENTE_DUPLICADO;
    docentes.insertarFinal(Docente(cedula, nombre, materia));
    return Resultado::OK;
}

Registro* SistemaRegistro::abiertoDeDocente(const std::string& ced, const std::string& fecha, int fr) {
    return registros.buscar([&](const Registro& r) {
        return r.estaAbierto() && r.getCedula() == ced && r.getFecha() == fecha && r.getFranja() == fr;
    });
}

Registro* SistemaRegistro::abiertoDeAula(const std::string& aula, const std::string& fecha, int fr) {
    return registros.buscar([&](const Registro& r) {
        return r.estaAbierto() && r.getAula() == aula && r.getFecha() == fecha && r.getFranja() == fr;
    });
}

TablaHash& SistemaRegistro::tablaDe(const std::string& fecha, int franja) {
    std::string clave = fecha + "|" + std::to_string(franja);
    std::map<std::string, TablaHash>::iterator it = tutorias.find(clave);
    if (it == tutorias.end())
        it = tutorias.insert(std::make_pair(clave, TablaHash(Aula::TOTAL))).first;
    return it->second;
}

const Tutoria* SistemaRegistro::tutoriaDeAula(const std::string& aula, const std::string& fecha,
                                              int franja) const {
    std::map<std::string, TablaHash>::const_iterator it =
        tutorias.find(fecha + "|" + std::to_string(franja));
    if (it == tutorias.end()) return nullptr;
    return it->second.obtener(static_cast<std::size_t>(Aula::indiceDeCodigo(aula)));
}

Resultado SistemaRegistro::registrarEntrada(const std::string& cedula, const std::string& aula,
                                            const Instante& ins, Registro* creado) {
    if (!Validador::cedulaValida(cedula)) return Resultado::CEDULA_INVALIDA;
    if (!Validador::codigoAulaValido(aula) || !existeAula(aula)) return Resultado::AULA_INVALIDA;
    if (!Validador::fechaValida(ins.fecha)) return Resultado::FECHA_INVALIDA;
    const Docente* d = buscarDocente(cedula);
    if (!d) return Resultado::DOCENTE_NO_EXISTE;
    if (cal.esFestivo(ins.fecha)) return Resultado::DIA_FESTIVO;   // búsqueda binaria
    if (Calendario::esFinDeSemana(ins.fecha)) return Resultado::FIN_DE_SEMANA;

    cerrarVencidos(ins);
    const Franja* f = franjaDe(ins.hora);
    if (!f) return Resultado::FUERA_DE_HORARIO;
    if (!f->enTolerancia(ins.hora)) return Resultado::FUERA_DE_TOLERANCIA;

    int idx = f->getIndice();
    Registro* propio = abiertoDeDocente(cedula, ins.fecha, idx);
    if (propio)
        return propio->getAula() == aula ? Resultado::YA_REGISTRADO : Resultado::DOCENTE_EN_OTRA_AULA;
    if (abiertoDeAula(aula, ins.fecha, idx)) return Resultado::AULA_OCUPADA;
    const Tutoria* reserva = tutoriaDeAula(aula, ins.fecha, idx);
    if (reserva && reserva->getCedula() != cedula) return Resultado::AULA_RESERVADA;

    Registro nuevo(ins.fecha, cedula, d->getNombre(), d->getMateria(), aula, idx, ins.hora);
    registros.insertarFinal(nuevo);
    if (creado) *creado = nuevo;
    return Resultado::OK;
}

Resultado SistemaRegistro::registrarSalida(const std::string& cedula, const Instante& ins,
                                           Registro* cerrado) {
    if (!Validador::cedulaValida(cedula)) return Resultado::CEDULA_INVALIDA;
    if (!Validador::fechaValida(ins.fecha)) return Resultado::FECHA_INVALIDA;
    if (!buscarDocente(cedula)) return Resultado::DOCENTE_NO_EXISTE;

    cerrarVencidos(ins);
    const Franja* f = franjaDe(ins.hora);
    if (!f) return Resultado::SIN_REGISTRO_ACTIVO;
    Registro* r = abiertoDeDocente(cedula, ins.fecha, f->getIndice());
    if (!r) return Resultado::SIN_REGISTRO_ACTIVO;
    r->cerrar(ins.hora);               // el curso queda disponible
    if (cerrado) *cerrado = *r;
    return Resultado::OK;
}

std::size_t SistemaRegistro::cerrarVencidos(const Instante& ins) {
    std::size_t n = 0;
    registros.recorrerAdelanteMod([&](Registro& r) {
        if (!r.estaAbierto()) return;
        const Franja* f = franjaPorIndice(r.getFranja());
        if (!f) return;
        bool vencido = r.getFecha() < ins.fecha ||
                       (r.getFecha() == ins.fecha && f->getFin() <= ins.hora);
        if (vencido) { r.cerrar(f->getFin()); ++n; }   // salida automática al terminar la franja
    });
    return n;
}

// ---------------- Tutorías (hash cerrado) ----------------
Resultado SistemaRegistro::agendarTutoria(const std::string& cedula, const std::string& fecha,
                                          int franja, Tutoria* creada, int* sondeos) {
    if (!Validador::cedulaValida(cedula)) return Resultado::CEDULA_INVALIDA;
    if (!Validador::fechaValida(fecha)) return Resultado::FECHA_INVALIDA;
    if (franja < 1 || franja > NUM_FRANJAS) return Resultado::FRANJA_INVALIDA;
    const Docente* d = buscarDocente(cedula);
    if (!d) return Resultado::DOCENTE_NO_EXISTE;
    if (cal.esFestivo(fecha)) return Resultado::DIA_FESTIVO;
    if (Calendario::esFinDeSemana(fecha)) return Resultado::FIN_DE_SEMANA;

    TablaHash& tabla = tablaDe(fecha, franja);
    if (tabla.buscar(cedula) >= 0) return Resultado::TUTORIA_DUPLICADA;

    // Un aula con clase en curso cuenta como ocupada: el hash pasa a la siguiente
    auto ocupadaPorClase = [&](std::size_t pos) {
        return abiertoDeAula(Aula::desdeIndice(static_cast<int>(pos)).getCodigo(), fecha, franja) != nullptr;
    };
    Tutoria t(fecha, franja, cedula, d->getNombre(), d->getMateria(), "");
    int pos = tabla.insertar(t, ocupadaPorClase, sondeos);
    if (pos < 0) return Resultado::SIN_AULAS_LIBRES;
    if (creada) *creada = *tabla.obtener(static_cast<std::size_t>(pos));
    return Resultado::OK;
}

Resultado SistemaRegistro::cancelarTutoria(const std::string& cedula, const std::string& fecha,
                                           int franja) {
    if (!Validador::cedulaValida(cedula)) return Resultado::CEDULA_INVALIDA;
    if (!Validador::fechaValida(fecha)) return Resultado::FECHA_INVALIDA;
    if (franja < 1 || franja > NUM_FRANJAS) return Resultado::FRANJA_INVALIDA;
    std::map<std::string, TablaHash>::iterator it = tutorias.find(fecha + "|" + std::to_string(franja));
    if (it == tutorias.end() || !it->second.eliminar(cedula)) return Resultado::TUTORIA_NO_EXISTE;
    return Resultado::OK;
}

std::string SistemaRegistro::aulaPorHash(const std::string& cedula) const {
    TablaHash t(Aula::TOTAL);
    return Aula::desdeIndice(static_cast<int>(t.hash(cedula))).getCodigo();
}

std::size_t SistemaRegistro::totalTutorias() const {
    std::size_t n = 0;
    for (std::map<std::string, TablaHash>::const_iterator it = tutorias.begin(); it != tutorias.end(); ++it)
        n += it->second.tamanio();
    return n;
}

// ---------------- Consultas ----------------
bool SistemaRegistro::existeAula(const std::string& codigo) const {
    return aulas.buscar([&](const Aula& a) { return a.getCodigo() == codigo; }) != nullptr;
}

std::string SistemaRegistro::ocupanteDe(const std::string& codigo, const Instante& ins) const {
    const Franja* f = franjaDe(ins.hora);
    if (!f) return "";
    const Registro* r = registros.buscar([&](const Registro& x) {
        return x.estaAbierto() && x.getAula() == codigo && x.getFecha() == ins.fecha &&
               x.getFranja() == f->getIndice();
    });
    if (!r) return "";
    return r->getNombre() + " (" + r->getMateria() + ") desde " + r->getEntrada().aTexto();
}

bool SistemaRegistro::aulaDisponible(const std::string& codigo, const Instante& ins) const {
    return existeAula(codigo) && ocupanteDe(codigo, ins).empty();
}

std::vector<std::string> SistemaRegistro::aulasOcupadas(const Instante& ins) const {
    std::vector<std::string> v;
    aulas.recorrerAdelante([&](const Aula& a) {
        if (!ocupanteDe(a.getCodigo(), ins).empty()) v.push_back(a.getCodigo());
    });
    return v;
}

std::vector<std::string> SistemaRegistro::aulasConTutoria(const Instante& ins) const {
    std::vector<std::string> v;
    const Franja* f = franjaDe(ins.hora);
    if (!f) return v;
    std::map<std::string, TablaHash>::const_iterator it =
        tutorias.find(ins.fecha + "|" + std::to_string(f->getIndice()));
    if (it == tutorias.end()) return v;
    for (std::size_t i = 0; i < it->second.capacidad(); ++i)
        if (const Tutoria* t = it->second.obtener(i)) v.push_back(t->getAula());
    return v;
}

const Docente* SistemaRegistro::buscarDocente(const std::string& cedula) const {
    return docentes.buscar([&](const Docente& d) { return d.getCedula() == cedula; });
}

const Franja* SistemaRegistro::franjaDe(const Hora& h) const {
    return franjas.buscar([&](const Franja& f) { return f.contiene(h); });
}

const Franja* SistemaRegistro::franjaPorIndice(int i) const {
    return franjas.buscar([&](const Franja& f) { return f.getIndice() == i; });
}

const Calendario& SistemaRegistro::calendario() const { return cal; }

std::vector<std::string> SistemaRegistro::diasDisponibles(const std::string& fecha, int cantidad) const {
    return cal.siguientesDisponibles(fecha, cantidad);
}

std::size_t SistemaRegistro::totalDocentes() const { return docentes.tamanio(); }
std::size_t SistemaRegistro::totalAulas() const { return aulas.tamanio(); }
std::size_t SistemaRegistro::totalFranjas() const { return franjas.tamanio(); }
std::size_t SistemaRegistro::totalRegistros() const { return registros.tamanio(); }

// ---------------- Persistencia ----------------
bool SistemaRegistro::guardar() const {
    if (rutaDocentes.empty() || rutaRegistros.empty()) return false;
    std::vector<std::string> ld, lr, lt;
    docentes.recorrerAdelante([&](const Docente& d) { ld.push_back(d.aLinea()); });
    registros.recorrerAdelante([&](const Registro& r) { lr.push_back(r.aLinea()); });
    bool ok = Archivo::escribirLineas(rutaDocentes, ld);
    ok = Archivo::escribirLineas(rutaRegistros, lr) && ok;
    if (!rutaTutorias.empty()) {
        for (std::map<std::string, TablaHash>::const_iterator it = tutorias.begin(); it != tutorias.end(); ++it)
            for (std::size_t i = 0; i < it->second.capacidad(); ++i)
                if (const Tutoria* t = it->second.obtener(i)) lt.push_back(t->aLinea());
        ok = Archivo::escribirLineas(rutaTutorias, lt) && ok;
    }
    return ok;
}

bool SistemaRegistro::guardarFeriados() const {
    if (rutaFeriados.empty()) return false;
    return Archivo::escribirLineas(rutaFeriados, cal.aLineas());
}

std::size_t SistemaRegistro::cargar() {
    std::size_t malas = 0;
    std::vector<std::string> lineas;
    if (!rutaFeriados.empty() && Archivo::leerLineas(rutaFeriados, lineas))
        malas += cal.cargarDesdeLineas(lineas);

    lineas.clear();
    if (!rutaDocentes.empty() && Archivo::leerLineas(rutaDocentes, lineas)) {
        docentes.limpiar();
        for (const std::string& l : lineas) {
            Docente d;
            if (Docente::desdeLinea(l, d) && !buscarDocente(d.getCedula())) docentes.insertarFinal(d);
            else ++malas;
        }
    }
    lineas.clear();
    if (!rutaRegistros.empty() && Archivo::leerLineas(rutaRegistros, lineas)) {
        registros.limpiar();
        for (const std::string& l : lineas) {
            Registro r;
            if (Registro::desdeLinea(l, r)) registros.insertarFinal(r);
            else ++malas;
        }
    }
    lineas.clear();
    if (!rutaTutorias.empty() && Archivo::leerLineas(rutaTutorias, lineas)) {
        tutorias.clear();
        for (const std::string& l : lineas) {
            Tutoria t;
            if (Tutoria::desdeLinea(l, t) &&
                tablaDe(t.getFecha(), t.getFranja())
                    .colocar(static_cast<std::size_t>(Aula::indiceDeCodigo(t.getAula())), t)) continue;
            ++malas;
        }
    }
    return malas;
}

// ---------------- Reportes ----------------
std::string SistemaRegistro::reporteAulas(const Instante& ins) const {
    const Franja* f = franjaDe(ins.hora);
    std::string s = f ? "Franja vigente: " + f->aTexto() + "\n"
                      : "Fuera del horario de clases (07:00 - 21:00)\n";
    std::string ocupadas, reservadas, prefijo;
    aulas.recorrerAdelante([&](const Aula& a) {
        std::string cod = a.getCodigo();
        std::string pre = cod.substr(0, 2);
        if (pre != prefijo) {
            if (!prefijo.empty()) s += "\n";
            prefijo = pre;
            s += std::string(1, a.getBloque()) + std::to_string(a.getPiso()) + "xx: ";
        }
        std::string ocu = ocupanteDe(cod, ins);
        const Tutoria* tu = f ? tutoriaDeAula(cod, ins.fecha, f->getIndice()) : nullptr;
        if (!ocu.empty()) {
            s += cod + "* ";
            ocupadas += "  " + cod + " -> " + ocu + "\n";
        } else if (tu) {
            s += cod + "+ ";
            reservadas += "  " + cod + " -> " + tu->getNombre() + " (" + tu->getMateria() + ")\n";
        } else {
            s += cod + " ";
        }
    });
    s += "\n(* = ocupado, + = reservado para tutoria)\n";
    if (!ocupadas.empty()) s += "Ocupados:\n" + ocupadas;
    if (!reservadas.empty()) s += "Reservados (tutoria):\n" + reservadas;
    return s;
}

std::string SistemaRegistro::reporteDocentes() const {
    std::string s;
    docentes.recorrerAdelante([&](const Docente& d) {
        s += d.getCedula() + " | " + d.getNombre() + " | " + d.getMateria() + "\n";
    });
    return s.empty() ? "(sin docentes)\n" : s;
}

std::string SistemaRegistro::reporteRegistros() const {
    std::string s;
    registros.recorrerAtras([&](const Registro& r) { s += r.aTexto() + "\n"; });
    return s.empty() ? "(sin registros)\n" : s;
}

std::string SistemaRegistro::reporteTutorias() const {
    std::string s;
    for (std::map<std::string, TablaHash>::const_iterator it = tutorias.begin(); it != tutorias.end(); ++it) {
        const TablaHash& tabla = it->second;
        for (std::size_t i = 0; i < tabla.capacidad(); ++i) {
            const Tutoria* t = tabla.obtener(i);
            if (!t) continue;
            std::size_t inicio = tabla.hash(t->getCedula());
            std::size_t saltos = (i + tabla.capacidad() - inicio) % tabla.capacidad();
            const Franja* f = franjaPorIndice(t->getFranja());
            s += t->getFecha() + " | Franja " + std::to_string(t->getFranja()) +
                 (f ? " (" + f->aTexto() + ")" : "") + " | Aula " + t->getAula() + " | " +
                 t->getNombre() + " (" + t->getMateria() + ") | hash -> " +
                 Aula::desdeIndice(static_cast<int>(inicio)).getCodigo() +
                 (saltos ? ", saltos: " + std::to_string(saltos) : ", sin colision") + "\n";
        }
    }
    return s.empty() ? "(sin tutorias)\n" : s;
}

std::string SistemaRegistro::reporteFeriados() const {
    std::string s;
    for (const Feriado& f : cal.lista())
        s += f.fecha + " (" + Calendario::diaSemana(f.fecha) + ") | " + f.nombre + "\n";
    return s.empty() ? "(sin feriados)\n" : s;
}
