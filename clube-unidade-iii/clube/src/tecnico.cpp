#include "clube/tecnico.hpp"

#include <utility>

Tecnico::Tecnico(std::string nomeCompleto, std::string esquemaTatico, int salario)
    : Integrante(std::move(nomeCompleto)), esquema_(std::move(esquemaTatico)), salario_(salario) {
}

Tecnico::~Tecnico() = default;

std::string Tecnico::funcao() const { return "Tecnico (esquema " + esquema_ + ")"; }

int Tecnico::salarioMensal() const { return salario_; }

int Tecnico::vivos() { return contador_de_instancias<Tecnico>::vivos(); }
int Tecnico::criados() { return contador_de_instancias<Tecnico>::criados(); }
