#include "Aula.h"
#include <cstdio>

Aula::Aula(char b, int p, int n) : bloque(b), piso(p), numero(n) {}
char Aula::getBloque() const { return bloque; }
int Aula::getPiso() const { return piso; }
int Aula::getNumero() const { return numero; }

std::string Aula::getCodigo() const {
    char buf[16];
    std::snprintf(buf, sizeof(buf), "%c%d%02d", bloque, piso, numero);
    return buf;
}

int Aula::indice() const { return (bloque - 'A') * 40 + (piso - 1) * 10 + (numero - 1); }

Aula Aula::desdeIndice(int i) {
    int resto = i % 40;
    return Aula(static_cast<char>('A' + i / 40), resto / 10 + 1, resto % 10 + 1);
}

int Aula::indiceDeCodigo(const std::string& c) {
    if (c.size() != 4) return -1;
    return Aula(c[0], c[1] - '0', std::stoi(c.substr(2))).indice();
}
