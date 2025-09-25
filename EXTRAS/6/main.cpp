#include <iostream>
#include <string>
#include "analizador.hpp"
#include "nodos.hpp"
#include "historial.hpp"
using namespace std;

static bool es_blanco(char c) { return isspace(static_cast<unsigned char>(c)); }

static string trim(const string& s) {
    size_t a = 0, b = s.size();
    while (a < b && es_blanco(s[a])) ++a;
    while (b > a && es_blanco(s[b - 1])) --b;
    return s.substr(a, b - a);
}

static bool es_salida(const string& s) {
    string t = trim(s);
    if (t.empty()) return true;
    if (t == "fin" || t == "FIN" || t == "Fin") return true;
    if (t == "salir" || t == "SALIR" || t == "Salir") return true;
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(&cout);

    Historial historial;
    cout << "Calculadora con + - * / y parentesis (admite negativos y espacios)\n";
    cout << "Ejemplos: (12+3)*4 , 7-(2*3)+8/4 , -(2+3)*4\n";
    cout << "Ingrese varias expresiones. Para terminar, deje la linea vacia o escriba 'fin'.\n\n";

    while (true) {
        cout << "Expresion: " << flush;
        string linea;
        if (!getline(cin, linea)) break;
        if (es_salida(linea)) break;

        Analizador a(linea);
        NodoExpr* raiz = a.analizar();

        cout << "Resolucion paso a paso:\n";
        int paso = 0;
        long long resultado = raiz->evaluarPasos(cout, paso);
        cout << "Resultado: " << resultado << "\n\n";

        historial.push(linea + " = " + to_string(resultado));
        destruirArbol(raiz);
    }

    cout << "Historial de operaciones:\n";
    historial.imprimir(cout);
    return 0;
}
