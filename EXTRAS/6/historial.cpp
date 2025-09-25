#include "historial.hpp"

Historial::Historial() : datos(nullptr), n(0), cap(0) {}

Historial::~Historial() {
    delete[] datos;
}

void Historial::reservar(size_t nueva_cap) {
    if (nueva_cap <= cap) return;
    if (nueva_cap < 2 * cap) nueva_cap = (cap == 0 ? 4 : 2 * cap);
    string* nuevo = new string[nueva_cap];
    for (size_t i = 0; i < n; ++i) nuevo[i] = datos[i];
    delete[] datos;
    datos = nuevo;
    cap = nueva_cap;
}

void Historial::push(const string& s) {
    if (n == cap) reservar(cap == 0 ? 4 : 2 * cap);
    datos[n++] = s;
}

void Historial::imprimir(ostream& os) const {
    if (n == 0) {
        os << "(sin operaciones)\n";
        return;
    }
    for (size_t i = 0; i < n; ++i) {
        os << i + 1 << ") " << datos[i] << "\n";
    }
}
