#pragma once

#include <stdexcept>
#include <string>
#include <string_view>
#include <variant>
#include <functional>

#include "clube/integrante.hpp"
#include "clube/jogador.hpp"

class ErroClube : public std::runtime_error {
public:
    explicit ErroClube(const std::string& mensagem) : std::runtime_error(mensagem) {}
};

class ErroConteudo : public ErroClube {
public:
    ErroConteudo(const std::string& mensagem, int codigo)
        : ErroClube(mensagem), codigo_(codigo) {}
    int codigo() const noexcept { return codigo_; }
private:
    int codigo_;
};

class ErroAcesso : public ErroClube {
public:
    ErroAcesso(const std::string& mensagem, int codigo)
        : ErroClube(mensagem), codigo_(codigo) {}
    int codigo() const noexcept { return codigo_; }
private:
    int codigo_;
};

enum class MotivoIntegrante {
    ponteiro_nulo,
    nome_vazio,
    numero_camisa_invalido,
    salario_invalido
};

inline std::string_view descrever(MotivoIntegrante motivo) noexcept {
    switch (motivo) {
        case MotivoIntegrante::ponteiro_nulo: return "integrante inexistente";
        case MotivoIntegrante::nome_vazio: return "nome nao informado";
        case MotivoIntegrante::numero_camisa_invalido: return "numero de camisa deve ser positivo";
        case MotivoIntegrante::salario_invalido: return "salario deve ser positivo";
    }
    return "motivo desconhecido";
}

using ResultadoIntegrante =
    std::variant<std::reference_wrapper<Integrante>, MotivoIntegrante>;


inline ResultadoIntegrante interpretar_integrante(Integrante* candidato) {
    if (candidato == nullptr) return MotivoIntegrante::ponteiro_nulo;
    if (candidato->nome().empty()) return MotivoIntegrante::nome_vazio;
    if (const auto* jogador = dynamic_cast<const Jogador*>(candidato); jogador != nullptr && jogador->numero() <= 0) return MotivoIntegrante::numero_camisa_invalido;
    if (candidato->salarioMensal() <= 0) return MotivoIntegrante::salario_invalido;
    return std::ref(*candidato);
}

// Esta funcao promete entregar um integrante valido; por isso transforma
// a recusa da mesma validacao em uma excecao de dominio.
inline Integrante& exigir_integrante(Integrante* candidato) {
    const ResultadoIntegrante resultado = interpretar_integrante(candidato);
    if (const auto* integrante = std::get_if<std::reference_wrapper<Integrante>>(&resultado)) {
        return integrante->get();
    }

    const auto motivo = std::get<MotivoIntegrante>(resultado);
    if (motivo == MotivoIntegrante::ponteiro_nulo) {
        throw ErroAcesso(std::string(descrever(motivo)), 1);
    }
    throw ErroConteudo(std::string(descrever(motivo)), static_cast<int>(motivo));
}
