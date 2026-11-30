#include "clube/tecnico.hpp"

#include <utility>

Tecnico::Tecnico(std::string nomeCompleto, std::string esquemaTatico, int salario)
    : Integrante(std::move(nomeCompleto)), esquema_(std::move(esquemaTatico)), salario_(salario) {
    ++vivos_;
    ++criados_;
}

Tecnico::~Tecnico() { --vivos_; }

std::string Tecnico::funcao() const { return "Tecnico (esquema " + esquema_ + ")"; }

int Tecnico::salarioMensal() const { return salario_; }

int Tecnico::vivos() { return vivos_; }
int Tecnico::criados() { return criados_; }
