#include "mochila.hpp"
#include <algorithm>

Objetos mochila(const Objetos& objetos, unsigned int capacidad)
{
    // Tabla de subproblemas resueltos (TSP).
    using Indice = Objetos::size_type;
    using TSP = std::vector<std::vector<double>>;

    const Indice n = std::size(objetos);
    if (n == 0 || capacidad == 0) {
        return {};
    }

    TSP tsp(n, TSP::value_type(capacidad + 1, 0.0));

    // Cálculo de los valores de la TSP.
    // Caso base: fila 0 (solo se considera el primer objeto).
    for (unsigned int j = 0; j <= capacidad; ++j) {
        if (objetos[0].peso() <= j) {
            tsp[0][j] = objetos[0].valor();
        }
    }

    // Caso general: filas 1 .. n - 1.
    for (Indice i = 1; i < n; ++i) {
        const unsigned int peso_i = objetos[i].peso();
        const double valor_i = objetos[i].valor();

        for (unsigned int j = 0; j <= capacidad; ++j) {
            if (peso_i <= j) {
                tsp[i][j] = std::max(tsp[i - 1][j], valor_i + tsp[i - 1][j - peso_i]);
            } else {
                tsp[i][j] = tsp[i - 1][j];
            }
        }
    }

    // Recuperación de la solución a partir de la TSP.
    Objetos solucion;
    unsigned int j = capacidad;

    for (Indice i = n - 1; i > 0; --i) {
        if (tsp[i][j] != tsp[i - 1][j]) {
            solucion.push_back(objetos[i]);
            j -= objetos[i].peso();
        }
    }

    // Comprobación del primer objeto (fila 0).
    if (tsp[0][j] > 0.0) {
        solucion.push_back(objetos[0]);
    }

    // Invertimos para mantener el orden original de entrada.
    std::reverse(solucion.begin(), solucion.end());

    return solucion;
}