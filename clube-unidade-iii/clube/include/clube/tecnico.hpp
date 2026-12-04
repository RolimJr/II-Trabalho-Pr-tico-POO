#pragma once

#include <string>

#include "clube/integrante.hpp"
#include "clube/contador_de_instancias.hpp"

class Tecnico final : public Integrante, public contador_de_instancias<Tecnico> {
public:
    Tecnico(std::string nomeCompleto, std::string esquemaTatico, int salario);
    ~Tecnico() override;

    std::string funcao() const override;
    int salarioMensal() const override;

    static int vivos();
    static int criados();

private:
    std::string esquema_;
    int salario_;
};
