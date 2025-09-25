#include "nodos.hpp"
#include <cstdlib>

Numero::Numero(long long v) : valor(v) {}
long long Numero::evaluar() const { return valor; }
long long Numero::evaluarPasos(ostream&, int&) const { return valor; }
void Numero::imprimirInfijo(ostream& os) const { os << valor; }

Binario::Binario(NodoExpr* l, NodoExpr* r) : izq(l), der(r) {}
Binario::~Binario() { delete izq; delete der; }

long long Suma::evaluar() const {
    long long a = izq->evaluar();
    long long b = der->evaluar();
    return a + b;
}
long long Suma::evaluarPasos(ostream& os, int& paso) const {
    long long a = izq->evaluarPasos(os, paso);
    long long b = der->evaluarPasos(os, paso);
    long long r = a + b;
    ++paso; os << "Paso " << paso << ": " << a << "+" << b << " = " << r << "\n";
    return r;
}
void Suma::imprimirInfijo(ostream& os) const {
    os << "("; izq->imprimirInfijo(os); os << "+"; der->imprimirInfijo(os); os << ")";
}

long long Resta::evaluar() const {
    long long a = izq->evaluar();
    long long b = der->evaluar();
    return a - b;
}
long long Resta::evaluarPasos(ostream& os, int& paso) const {
    long long a = izq->evaluarPasos(os, paso);
    long long b = der->evaluarPasos(os, paso);
    long long r = a - b;
    ++paso; os << "Paso " << paso << ": " << a << "-" << b << " = " << r << "\n";
    return r;
}
void Resta::imprimirInfijo(ostream& os) const {
    os << "("; izq->imprimirInfijo(os); os << "-"; der->imprimirInfijo(os); os << ")";
}

long long Multiplicacion::evaluar() const {
    long long a = izq->evaluar();
    long long b = der->evaluar();
    return a * b;
}
long long Multiplicacion::evaluarPasos(ostream& os, int& paso) const {
    long long a = izq->evaluarPasos(os, paso);
    long long b = der->evaluarPasos(os, paso);
    long long r = a * b;
    ++paso; os << "Paso " << paso << ": " << a << "*" << b << " = " << r << "\n";
    return r;
}
void Multiplicacion::imprimirInfijo(ostream& os) const {
    os << "("; izq->imprimirInfijo(os); os << "*"; der->imprimirInfijo(os); os << ")";
}

long long Division::evaluar() const {
    long long a = izq->evaluar();
    long long b = der->evaluar();
    if (b == 0) { cout << "Error: division por cero\n"; exit(1); }
    return a / b;
}
long long Division::evaluarPasos(ostream& os, int& paso) const {
    long long a = izq->evaluarPasos(os, paso);
    long long b = der->evaluarPasos(os, paso);
    if (b == 0) { cout << "Error: division por cero\n"; exit(1); }
    long long r = a / b;
    ++paso; os << "Paso " << paso << ": " << a << "/" << b << " = " << r << "\n";
    return r;
}
void Division::imprimirInfijo(ostream& os) const {
    os << "("; izq->imprimirInfijo(os); os << "/"; der->imprimirInfijo(os); os << ")";
}

void destruirArbol(NodoExpr* nodo) {
    delete nodo;
}
