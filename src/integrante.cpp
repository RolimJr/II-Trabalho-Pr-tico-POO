#include "clube/integrante.hpp"

#include <ostream>
#include <utility>

Integrante::Integrante(std::string nomeCompleto) : nome_(std::move(nomeCompleto)) {}

const std::string& Integrante::nome() const { return nome_; }

std::string Integrante::ficha() const {
    return nome_ + " | " + funcao() + " | R$ " + std::to_string(salarioMensal());
}

std::ostream& operator<<(std::ostream& saida, const Integrante& integrante) {
    return saida << integrante.ficha();
}
