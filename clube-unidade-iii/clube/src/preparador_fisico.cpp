#include "clube/preparador_fisico.hpp"

#include <utility>

PreparadorFisico::PreparadorFisico(std::string nomeCompleto, std::string especialidade, int salario)
    : Integrante(std::move(nomeCompleto)),
      especialidade_(std::move(especialidade)),
      salario_(salario) {
}

PreparadorFisico::~PreparadorFisico() = default;

std::string PreparadorFisico::funcao() const {
    return "Preparador fisico (" + especialidade_ + ")";
}

int PreparadorFisico::salarioMensal() const { return salario_; }

int PreparadorFisico::vivos() { return contador_de_instancias<PreparadorFisico>::vivos(); }
int PreparadorFisico::criados() { return contador_de_instancias<PreparadorFisico>::criados(); }
