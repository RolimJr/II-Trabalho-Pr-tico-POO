#include "clube/preparador_fisico.hpp"

#include <utility>

PreparadorFisico::PreparadorFisico(std::string nomeCompleto, std::string especialidade, int salario)
    : Integrante(std::move(nomeCompleto)),
      especialidade_(std::move(especialidade)),
      salario_(salario) {
    ++vivos_;
    ++criados_;
}

PreparadorFisico::~PreparadorFisico() { --vivos_; }

std::string PreparadorFisico::funcao() const {
    return "Preparador fisico (" + especialidade_ + ")";
}

int PreparadorFisico::salarioMensal() const { return salario_; }

int PreparadorFisico::vivos() { return vivos_; }
int PreparadorFisico::criados() { return criados_; }
