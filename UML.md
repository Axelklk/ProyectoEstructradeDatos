# Diagrama de clases UML (Mermaid)

```mermaid
classDiagram
    class ListaDoble~T~ {
        -Nodo* cabeza
        -Nodo* cola
        +insertarInicio(T) void
        +insertarFinal(T) void
        +eliminarSi(pred) bool
        +buscar(pred) T*
        +recorrerAdelante(f) void
        +recorrerAtras(f) void
        +recorrerAdelanteMod(f) void
    }
    class Hora {
        -int minutos
        +parsear(string, Hora&) bool$
        +sumarMinutos(int) Hora
    }
    class Instante {
        +string fecha
        +Hora hora
        +ahora() Instante$
    }
    class Validador {
        <<namespace>>
        +cedulaValida(string) bool
        +fechaValida(string) bool
        +codigoAulaValido(string) bool
        +nombreValido(string) bool
        +materiaValida(string) bool
    }
    class Archivo {
        <<namespace>>
        +escribirLineas() bool
        +leerLineas() bool
        +escribirTexto() bool
    }
    class Docente {
        -string cedula
        -string nombre
        -string materia
    }
    class Aula {
        -char bloque
        -int piso
        -int numero
        +getCodigo() string
        +indice() int
        +desdeIndice(int) Aula$
    }
    class Franja {
        -int indice
        -Hora inicio
        -Hora fin
        +TOLERANCIA int$
        +enTolerancia(Hora) bool
    }
    class Registro {
        -string fecha
        -string aula
        -int franja
        -Hora entrada
        -Hora salida
        +cerrar(Hora) void
        +estaAbierto() bool
    }
    class Tutoria {
        -string fecha
        -int franja
        -string cedula
        -string aula
        +setAula(string) void
    }
    class TablaHash {
        <<hash cerrado - sondeo lineal>>
        -vector~Casilla~ casillas
        +hash(string) size_t
        +insertar(Tutoria, bloqueada, sondeos) int
        +buscar(cedula) int
        +eliminar(cedula) bool
        +colocar(pos, Tutoria) bool
    }
    class Feriado {
        +string fecha
        +string nombre
    }
    class Calendario {
        -vector~Feriado~ feriados
        +buscarBinario(fecha, pasos) int
        +esFestivo(fecha) bool
        +esFinDeSemana(fecha) bool$
        +esDiaHabil(fecha) bool
        +siguientesDisponibles(fecha, n) vector
        +sumarDias(fecha, dias) string$
        +diaSemana(fecha) string$
    }
    class NodoGrafo {
        +string id
        +int x
        +int y
        +bool escalera
    }
    class Arista {
        +string a
        +string b
        +int peso
    }
    class Camino {
        +bool existe
        +int distancia
        +vector~string~ nodos
    }
    class GrafoAulas {
        -ListaDoble~NodoGrafo~ nodos
        -ListaDoble~Arista~ aristas
        +caminoMasCorto(origen, destino) Camino
        +generarHTML(Camino, ocupadas, tutorias) string
        +exportarHTML(ruta, ...) bool
    }
    class SistemaRegistro {
        -ListaDoble~Docente~ docentes
        -ListaDoble~Aula~ aulas
        -ListaDoble~Franja~ franjas
        -ListaDoble~Registro~ registros
        -map~string, TablaHash~ tutorias
        -Calendario cal
        +agregarDocente() Resultado
        +registrarEntrada() Resultado
        +registrarSalida() Resultado
        +agendarTutoria() Resultado
        +cancelarTutoria() Resultado
        +guardar() bool
        +cargar() size_t
    }
    class Resultado {
        <<enumeration>>
        OK
        DIA_FESTIVO
        FIN_DE_SEMANA
        AULA_OCUPADA
        AULA_RESERVADA
        FUERA_DE_TOLERANCIA
        TUTORIA_DUPLICADA
        SIN_AULAS_LIBRES
    }

    SistemaRegistro "1" *-- "4" ListaDoble
    SistemaRegistro "1" *-- "0..*" TablaHash : una por fecha y franja
    SistemaRegistro "1" *-- "1" Calendario
    SistemaRegistro ..> Docente
    SistemaRegistro ..> Aula
    SistemaRegistro ..> Franja
    SistemaRegistro ..> Registro
    SistemaRegistro ..> Tutoria
    SistemaRegistro ..> Instante
    SistemaRegistro ..> Validador
    SistemaRegistro ..> Archivo
    SistemaRegistro ..> Resultado
    TablaHash "1" o-- "80" Tutoria : casilla i = aula i
    Calendario "1" o-- "0..*" Feriado
    GrafoAulas "1" *-- "2" ListaDoble : nodos y aristas
    GrafoAulas ..> NodoGrafo
    GrafoAulas ..> Arista
    GrafoAulas ..> Camino
    Franja o-- Hora
    Registro o-- Hora
    Instante o-- Hora
```
