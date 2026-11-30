#pragma once

#include <string>

#include "clube/integrante.hpp"

class Tecnico final : public Integrante {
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

    static inline int vivos_ = 0;
    static inline int criados_ = 0;
};
