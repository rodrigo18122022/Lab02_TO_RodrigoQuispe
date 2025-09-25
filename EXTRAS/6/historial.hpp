#ifndef HISTORIAL_HPP
#define HISTORIAL_HPP

#include <string>
#include <iostream>
using namespace std;

struct Historial {
    string* datos;
    size_t n;
    size_t cap;

    Historial();
    ~Historial();
    void push(const string& s);
    void imprimir(ostream& os) const;
private:
    void reservar(size_t nueva_cap);
};

#endif
