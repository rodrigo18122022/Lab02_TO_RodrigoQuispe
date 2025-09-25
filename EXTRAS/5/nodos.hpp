#ifndef NODOS_HPP
#define NODOS_HPP

#include <iostream>
using namespace std;

struct NodoExpr {
    virtual ~NodoExpr() = default;
    virtual long long evaluar() const = 0;
    virtual long long evaluarPasos(ostream& os, int& paso) const = 0;
    virtual void imprimirInfijo(ostream& os) const = 0;
};

struct Numero : NodoExpr {
    long long valor;
    explicit Numero(long long v);
    long long evaluar() const override;
    long long evaluarPasos(ostream& os, int& paso) const override;
    void imprimirInfijo(ostream& os) const override;
};

struct Binario : NodoExpr {
protected:
    NodoExpr* izq;
    NodoExpr* der;
public:
    Binario(NodoExpr* l, NodoExpr* r);
    ~Binario() override;
};

struct Suma : Binario {
    using Binario::Binario;
    long long evaluar() const override;
    long long evaluarPasos(ostream& os, int& paso) const override;
    void imprimirInfijo(ostream& os) const override;
};

struct Resta : Binario {
    using Binario::Binario;
    long long evaluar() const override;
    long long evaluarPasos(ostream& os, int& paso) const override;
    void imprimirInfijo(ostream& os) const override;
};

struct Multiplicacion : Binario {
    using Binario::Binario;
    long long evaluar() const override;
    long long evaluarPasos(ostream& os, int& paso) const override;
    void imprimirInfijo(ostream& os) const override;
};

struct Division : Binario {
    using Binario::Binario;
    long long evaluar() const override;
    long long evaluarPasos(ostream& os, int& paso) const override;
    void imprimirInfijo(ostream& os) const override;
};

void destruirArbol(NodoExpr* nodo);

#endif
