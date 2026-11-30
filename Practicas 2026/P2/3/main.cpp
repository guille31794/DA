#include <fstream>
#include <iostream>
#include <string>
#include "mochila.hpp"
#include "objeto.hpp"

int main()
{
    std::ifstream fichero{"objetos.dat"};
    if (!fichero) {
        std::cerr << "Error: no se pudo abrir el fichero 'objetos.dat'.\n";
        return 1;
    }

    Objetos objetos;
    std::string nombre;
    unsigned int peso = 0;
    double valor = 0.0;

    while (fichero >> nombre >> peso >> valor) {
        objetos.emplace_back(nombre, peso, valor);
    }

    unsigned int capacidad = 0;
    std::cout << "Capacidad de la mochila: ";
    if (!(std::cin >> capacidad)) {
        std::cerr << "Error: capacidad no válida.\n";
        return 1;
    }

    const Objetos composicion = mochila(objetos, capacidad);

    if (composicion.empty()) {
        std::cout << "La mochila óptima no se compone de ningún objeto.\n";
    } else {
        double valor_total = 0.0;
        unsigned int peso_total = 0;

        std::cout << "\nComposición óptima de la mochila:\n";
        for (const auto& obj : composicion) {
            std::cout << " - " << obj.nombre()
                      << " (peso: " << obj.peso()
                      << ", valor: " << obj.valor() << ")\n";
            valor_total += obj.valor();
            peso_total += obj.peso();
        }
        std::cout << "Peso total: " << peso_total << " / " << capacidad << '\n';
        std::cout << "Valor total máximo: " << valor_total << '\n';
    }

    return 0;
}