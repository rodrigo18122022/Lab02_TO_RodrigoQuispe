#include <iostream>
#include <string>
#include "analizador.hpp"
#include "nodos.hpp"
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(&cout);

    string linea;
    cout << "Ingrese una expresion con + - * / (admite negativos y espacios)\n";
    cout << "Expresion: " << flush;
    if (!getline(cin, linea)) return 0;

    Analizador a(linea);
    NodoExpr* raiz = a.analizar();

    cout << "Resolucion paso a paso:\n";
    int paso = 0;
    long long resultado = raiz->evaluarPasos(cout, paso);
    cout << "Resultado: " << resultado << "\n";

    destruirArbol(raiz); // libera toda la memoria del arbol

    return 0;
}
