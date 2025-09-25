#include "analizador.hpp"
#include <cctype>
#include <cstdlib>

Analizador::Analizador(const string& src) : cad(src), pos(0) {}

NodoExpr* Analizador::analizar() {
    saltar();
    NodoExpr* nodo = analizarExpr();
    return nodo;
}

void Analizador::saltar() {
    while (pos < cad.size() && isspace(static_cast<unsigned char>(cad[pos]))) ++pos;
}

bool Analizador::coincidir(char c) {
    saltar();
    if (pos < cad.size() && cad[pos] == c) { ++pos; return true; }
    return false;
}

NodoExpr* Analizador::analizarExpr() {
    NodoExpr* nodo = analizarTermino();
    while (true) {
        if (coincidir('+')) {
            NodoExpr* d = analizarTermino();
            nodo = new Suma(nodo, d);
        } else if (coincidir('-')) {
            NodoExpr* d = analizarTermino();
            nodo = new Resta(nodo, d);
        } else {
            break;
        }
    }
    return nodo;
}

NodoExpr* Analizador::analizarTermino() {
    NodoExpr* nodo = analizarFactor();
    while (true) {
        if (coincidir('*')) {
            NodoExpr* d = analizarFactor();
            nodo = new Multiplicacion(nodo, d);
        } else if (coincidir('/')) {
            NodoExpr* d = analizarFactor();
            nodo = new Division(nodo, d);
        } else {
            break;
        }
    }
    return nodo;
}

NodoExpr* Analizador::analizarFactor() {
    saltar();
    int signo = 1;
    while (pos < cad.size()) {
        char c = cad[pos];
        if (c == '+') { ++pos; }
        else if (c == '-') { ++pos; signo = -signo; }
        else break;
        saltar();
    }

    saltar();
    if (pos < cad.size() && cad[pos] == '(') {
        ++pos;
        NodoExpr* dentro = analizarExpr();
        if (!coincidir(')')) {
            cout << "Error: parentesis no cerrado\n";
            exit(1);
        }
        if (signo == -1) return new Multiplicacion(new Numero(-1), dentro);
        return dentro;
    }

    long long valor = 0;
    while (pos < cad.size() && isdigit(static_cast<unsigned char>(cad[pos]))) {
        int d = cad[pos] - '0';
        valor = valor * 10 + d;
        ++pos;
    }
    return new Numero(signo * valor);
}
