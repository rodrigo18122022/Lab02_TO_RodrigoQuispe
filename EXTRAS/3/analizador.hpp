#ifndef ANALIZADOR_HPP
#define ANALIZADOR_HPP

#include <string>
#include "nodos.hpp"
using namespace std;

class Analizador {
public:
    explicit Analizador(const string& src);
    NodoExpr* analizar();
private:
    const string& cad;
    size_t pos;
    void saltar();
    bool coincidir(char c);
    NodoExpr* analizarExpr();
    NodoExpr* analizarTermino();
    NodoExpr* analizarFactor();
};

#endif
