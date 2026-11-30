#pragma once

#include <string>

// Interface pura: contrato de quem pode ser chamado para a selecao.
// Um jogador cumpre esse contrato; nao "e" um convocavel.
class Convocavel {
public:
    virtual ~Convocavel() = default;

    virtual bool estaApto() const = 0;
    virtual std::string posicaoNaSelecao() const = 0;
};
