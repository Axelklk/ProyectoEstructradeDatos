#ifndef AULA_H
#define AULA_H
#include <string>

// Curso/aula: bloque (A o B), piso (1-4) y número (1-10) => "A101" ... "B410"
// Índice 0..79 en orden: A101=0 ... A110=9, A201=10 ... A410=39, B101=40 ... B410=79
class Aula {
public:
    static constexpr int TOTAL = 80;

    Aula() : bloque('A'), piso(1), numero(1) {}
    Aula(char bloque, int piso, int numero);
    char getBloque() const;
    int getPiso() const;
    int getNumero() const;
    std::string getCodigo() const;

    int indice() const;
    static Aula desdeIndice(int i);
    static int indiceDeCodigo(const std::string& codigo);
private:
    char bloque;
    int piso;
    int numero;
};
#endif
