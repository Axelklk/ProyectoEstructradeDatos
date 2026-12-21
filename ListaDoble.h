#ifndef LISTA_DOBLE_H
#define LISTA_DOBLE_H
// Lista doblemente enlazada genérica (template => implementación en el .h)
#include <cstddef>
#include <functional>

template <typename T>
class ListaDoble {
public:
    struct Nodo {
        T dato;
        Nodo* sig;
        Nodo* ant;
        explicit Nodo(const T& d) : dato(d), sig(nullptr), ant(nullptr) {}
    };

    ListaDoble() : cabeza(nullptr), cola(nullptr), n(0) {}
    ~ListaDoble() { limpiar(); }
    ListaDoble(const ListaDoble&) = delete;
    ListaDoble& operator=(const ListaDoble&) = delete;

    void insertarInicio(const T& d) {
        Nodo* nuevo = new Nodo(d);
        nuevo->sig = cabeza;
        if (cabeza) cabeza->ant = nuevo; else cola = nuevo;
        cabeza = nuevo;
        ++n;
    }

    void insertarFinal(const T& d) {
        Nodo* nuevo = new Nodo(d);
        nuevo->ant = cola;
        if (cola) cola->sig = nuevo; else cabeza = nuevo;
        cola = nuevo;
        ++n;
    }

    // Elimina el primer elemento que cumpla el predicado
    bool eliminarSi(const std::function<bool(const T&)>& pred) {
        for (Nodo* p = cabeza; p; p = p->sig) {
            if (pred(p->dato)) {
                if (p->ant) p->ant->sig = p->sig; else cabeza = p->sig;
                if (p->sig) p->sig->ant = p->ant; else cola = p->ant;
                delete p;
                --n;
                return true;
            }
        }
        return false;
    }

    // Primer elemento que cumpla el predicado (o nullptr)
    T* buscar(const std::function<bool(const T&)>& pred) {
        for (Nodo* p = cabeza; p; p = p->sig)
            if (pred(p->dato)) return &p->dato;
        return nullptr;
    }
    const T* buscar(const std::function<bool(const T&)>& pred) const {
        for (Nodo* p = cabeza; p; p = p->sig)
            if (pred(p->dato)) return &p->dato;
        return nullptr;
    }

    void recorrerAdelante(const std::function<void(const T&)>& f) const {
        for (Nodo* p = cabeza; p; p = p->sig) f(p->dato);
    }
    void recorrerAtras(const std::function<void(const T&)>& f) const {
        for (Nodo* p = cola; p; p = p->ant) f(p->dato);
    }
    // Recorrido que permite modificar cada elemento
    void recorrerAdelanteMod(const std::function<void(T&)>& f) {
        for (Nodo* p = cabeza; p; p = p->sig) f(p->dato);
    }

    void limpiar() {
        while (cabeza) { Nodo* t = cabeza; cabeza = cabeza->sig; delete t; }
        cola = nullptr;
        n = 0;
    }

    std::size_t tamanio() const { return n; }
    bool vacia() const { return n == 0; }

private:
    Nodo* cabeza;
    Nodo* cola;
    std::size_t n;
};

#endif
