#ifndef SISTEMA_REGISTRO_H
#define SISTEMA_REGISTRO_H
#include "ListaDoble.h"
#include "Docente.h"
#include "Aula.h"
#include "Franja.h"
#include "Registro.h"
#include "Tutoria.h"
#include "TablaHash.h"
#include "Calendario.h"
#include "Instante.h"
#include <map>
#include <string>
#include <vector>

enum class Resultado {
    OK,
    CEDULA_INVALIDA,
    NOMBRE_INVALIDO,
    MATERIA_INVALIDA,
    AULA_INVALIDA,
    FECHA_INVALIDA,
    FRANJA_INVALIDA,
    DOCENTE_NO_EXISTE,
    DOCENTE_DUPLICADO,
    DIA_FESTIVO,            // feriado nacional: no se permite el ingreso
    FIN_DE_SEMANA,          // sábado o domingo: solo se ingresa en días laborables
    FUERA_DE_HORARIO,       // antes de las 07:00 o desde las 21:00
    FUERA_DE_TOLERANCIA,    // pasaron más de 10 min del inicio de la franja
    AULA_OCUPADA,           // otro docente ya está en ese curso en esa franja
    AULA_RESERVADA,         // el curso está reservado para la tutoría de otro docente
    DOCENTE_EN_OTRA_AULA,   // el docente ya está en otro curso en esa franja
    YA_REGISTRADO,          // el docente ya está en ese curso
    SIN_REGISTRO_ACTIVO,    // salida sin entrada vigente
    TUTORIA_DUPLICADA,      // el docente ya tiene tutoría en esa fecha y franja
    TUTORIA_NO_EXISTE,
    SIN_AULAS_LIBRES        // los 80 cursos están ocupados en esa franja
};

std::string resultadoATexto(Resultado r);

class SistemaRegistro {
public:
    static const int HORA_INICIO = 7;    // 07:00
    static const int DURACION = 2;       // franjas de 2 horas
    static const int NUM_FRANJAS = 7;    // 07-09 ... 19-21

    // Rutas de los .txt (vacías = sin persistencia de ese archivo)
    explicit SistemaRegistro(const std::string& rutaDocentes = "",
                             const std::string& rutaRegistros = "",
                             const std::string& rutaTutorias = "",
                             const std::string& rutaFeriados = "");

    Resultado agregarDocente(const std::string& cedula, const std::string& nombre,
                             const std::string& materia);
    // Entrada a un curso: solo lunes a viernes y nunca en feriados (se sugieren días disponibles)
    Resultado registrarEntrada(const std::string& cedula, const std::string& aula,
                               const Instante& ahora, Registro* creado = nullptr);
    // Salida: el docente se retira y el curso queda disponible
    Resultado registrarSalida(const std::string& cedula, const Instante& ahora,
                              Registro* cerrado = nullptr);
    std::size_t cerrarVencidos(const Instante& ahora);

    // Tutorías: hash cerrado; si el aula que indica el hash está ocupada pasa a la siguiente
    Resultado agendarTutoria(const std::string& cedula, const std::string& fecha, int franja,
                             Tutoria* creada = nullptr, int* sondeos = nullptr);
    Resultado cancelarTutoria(const std::string& cedula, const std::string& fecha, int franja);
    std::string aulaPorHash(const std::string& cedula) const;   // aula "de partida" del hash
    std::size_t totalTutorias() const;

    // Consultas
    bool existeAula(const std::string& codigo) const;
    bool aulaDisponible(const std::string& codigo, const Instante& ahora) const;
    std::string ocupanteDe(const std::string& codigo, const Instante& ahora) const; // "" si libre
    std::vector<std::string> aulasOcupadas(const Instante& ahora) const;
    std::vector<std::string> aulasConTutoria(const Instante& ahora) const;
    const Docente* buscarDocente(const std::string& cedula) const;
    const Franja* franjaDe(const Hora& h) const;
    const Franja* franjaPorIndice(int indice) const;
    const Calendario& calendario() const;
    std::vector<std::string> diasDisponibles(const std::string& fecha, int cantidad) const;

    std::size_t totalDocentes() const;
    std::size_t totalAulas() const;
    std::size_t totalFranjas() const;
    std::size_t totalRegistros() const;

    // Persistencia en .txt
    bool guardar() const;          // docentes, registros y tutorías; false si falla o faltan rutas
    bool guardarFeriados() const;  // crea/actualiza feriados.txt
    std::size_t cargar();          // devuelve líneas inválidas ignoradas

    std::string reporteAulas(const Instante& ahora) const;
    std::string reporteDocentes() const;
    std::string reporteRegistros() const;   // recorrido hacia atrás: más reciente primero
    std::string reporteTutorias() const;
    std::string reporteFeriados() const;
private:
    Registro* abiertoDeDocente(const std::string& cedula, const std::string& fecha, int franja);
    Registro* abiertoDeAula(const std::string& aula, const std::string& fecha, int franja);
    TablaHash& tablaDe(const std::string& fecha, int franja);
    const Tutoria* tutoriaDeAula(const std::string& aula, const std::string& fecha, int franja) const;

    ListaDoble<Docente>  docentes;
    ListaDoble<Aula>     aulas;
    ListaDoble<Franja>   franjas;
    ListaDoble<Registro> registros;
    std::map<std::string, TablaHash> tutorias;   // clave "fecha|franja" -> tabla hash de 80 aulas
    Calendario cal;
    std::string rutaDocentes, rutaRegistros, rutaTutorias, rutaFeriados;
};
#endif
