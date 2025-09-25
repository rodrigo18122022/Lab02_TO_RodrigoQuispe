#include "nodos.hpp"

Numero::Numero(long long v) : valor(v) {}
long long Numero::evaluar() const { return valor; }
void Numero::imprimirInfijo(ostream& os) const { os << valor; }

Binario::Binario(NodoExpr* l, NodoExpr* r) : izq(l), der(r) {}
Binario::~Binario() { delete izq; delete der; }

long long Suma::evaluar() const { return izq->evaluar() + der->evaluar(); }
void Suma::imprimirInfijo(ostream& os) const {
    os << "("; izq->imprimirInfijo(os); os << "+"; der->imprimirInfijo(os); os << ")";
}

long long Multiplicacion::evaluar() const { return izq->evaluar() * der->evaluar(); }
void Multiplicacion::imprimirInfijo(ostream& os) const {
    os << "("; izq->imprimirInfijo(os); os << "*"; der->imprimirInfijo(os); os << ")";
}
