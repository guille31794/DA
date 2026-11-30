#ifndef OBJETO_HPP
#define OBJETO_HPP

#include <string>
#include <vector>

class Objeto {
public:
    Objeto(std::string nombre = "", unsigned int peso = 0, double valor = 0.0)
        : nombre_(std::move(nombre)), peso_(peso), valor_(valor) {}

    const std::string& nombre() const noexcept { return nombre_; }
    unsigned int peso() const noexcept { return peso_; }
    double valor() const noexcept { return valor_; }

private:
    std::string nombre_;
    unsigned int peso_;
    double valor_;
};

using Objetos = std::vector<Objeto>;

#endif // OBJETO_HPP