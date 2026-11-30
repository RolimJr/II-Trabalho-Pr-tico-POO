#pragma once

#include <string>

#include "clube/integrante.hpp"

class PreparadorFisico final : public Integrante {
public:
    PreparadorFisico(std::string nomeCompleto, std::string especialidade, int salario);
    ~PreparadorFisico() override;

    std::string funcao() const override;
    int salarioMensal() const override;

    static int vivos();
    static int criados();

private:
    std::string especialidade_;
    int salario_;

    static inline int vivos_ = 0;
    static inline int criados_ = 0;
};
