#include <iostream>
#include <string>
#include "analizador.hpp"
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(&cout);

    string linea;
    cout << "Ingrese una expresion con + - * / (admite negativos y espacios)\n";
    cout << "Ejemplos: -5+10 , 3+-2+7 , 12 + 3 * 4\n";
    cout << "Expresion: " << flush;
    if (!getline(cin, linea)) return 0;

    Analizador a(linea);
    NodoExpr* raiz = a.analizar();

    cout << "Resolucion paso a paso:\n";
    int paso = 0;
    long long resultado = raiz->evaluarPasos(cout, paso);
    cout << "Resultado: " << resultado << "\n";

    delete raiz;
    return 0;
}
