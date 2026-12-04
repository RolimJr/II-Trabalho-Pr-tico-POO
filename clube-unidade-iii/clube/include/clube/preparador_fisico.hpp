#pragma once

#include <string>

#include "clube/integrante.hpp"
#include "clube/contador_de_instancias.hpp"

class PreparadorFisico final : public Integrante, public contador_de_instancias<PreparadorFisico> {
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
};
