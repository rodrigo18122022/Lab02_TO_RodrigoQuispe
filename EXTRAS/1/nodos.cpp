#include "nodos.hpp"
#include <cstdlib>

Numero::Numero(long long v) : valor(v) {}
long long Numero::evaluar() const { return valor; }
void Numero::imprimirInfijo(ostream& os) const { os << valor; }

Binario::Binario(NodoExpr* l, NodoExpr* r) : izq(l), der(r) {}
Binario::~Binario() { delete izq; delete der; }

long long Suma::evaluar() const {
    long long a = izq->evaluar();
    long long b = der->evaluar();
    return a + b;
}
void Suma::imprimirInfijo(ostream& os) const {
    os << "("; izq->imprimirInfijo(os); os << "+"; der->imprimirInfijo(os); os << ")";
}

long long Resta::evaluar() const {
    long long a = izq->evaluar();
    long long b = der->evaluar();
    return a - b;
}
void Resta::imprimirInfijo(ostream& os) const {
    os << "("; izq->imprimirInfijo(os); os << "-"; der->imprimirInfijo(os); os << ")";
}

long long Multiplicacion::evaluar() const {
    long long a = izq->evaluar();
    long long b = der->evaluar();
    return a * b;
}
void Multiplicacion::imprimirInfijo(ostream& os) const {
    os << "("; izq->imprimirInfijo(os); os << "*"; der->imprimirInfijo(os); os << ")";
}

long long Division::evaluar() const {
    long long a = izq->evaluar();
    long long b = der->evaluar();
    if (b == 0) {
        cout << "Error: division por cero\n";
        exit(1);
    }
    return a / b;
}
void Division::imprimirInfijo(ostream& os) const {
    os << "("; izq->imprimirInfijo(os); os << "/"; der->imprimirInfijo(os); os << ")";
}
