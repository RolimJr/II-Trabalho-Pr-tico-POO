#include "clube/jogador.hpp"

#include <utility>

Jogador::Jogador(std::string nomeCompleto, std::string posicaoEmCampo, int numeroCamisa, int salario)
    : Integrante(std::move(nomeCompleto)),
      posicao_(std::move(posicaoEmCampo)),
      numero_(numeroCamisa),
      salario_(salario) {
    ++vivos_;
    ++criados_;
}

Jogador::~Jogador() { --vivos_; }

std::string Jogador::funcao() const {
    return "Jogador #" + std::to_string(numero_) + " (" + posicao_ + ")";
}

int Jogador::salarioMensal() const { return salario_; }

bool Jogador::estaApto() const { return !lesionado_; }

std::string Jogador::posicaoNaSelecao() const { return posicao_; }

Jogador& Jogador::operator+=(int golsMarcados) {
    if (golsMarcados > 0) gols_ += golsMarcados;
    return *this;
}

int Jogador::gols() const { return gols_; }
int Jogador::numero() const { return numero_; }
void Jogador::setLesionado(bool lesionado) { lesionado_ = lesionado; }

int Jogador::vivos() { return vivos_; }
int Jogador::criados() { return criados_; }
