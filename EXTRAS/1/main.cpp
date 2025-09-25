#include <iostream>
#include <string>
#include "analizador.hpp"
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(&cout);

    string linea;
    cout << "Ingrese una expresion con + - * / (ejemplo: 12+4*12)\n";
    cout << "Expresion: " << flush;
    if (!getline(cin, linea)) return 0;

    Analizador a(linea);
    NodoExpr* raiz = a.analizar();
    long long resultado = raiz->evaluar();
    cout << "Resultado: " << resultado << "\n";
    delete raiz;
    return 0;
}
