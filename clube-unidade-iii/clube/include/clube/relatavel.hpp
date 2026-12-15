#pragma once

#include <string>

// Interface pura: quem sabe relatar o proprio estado em uma linha de texto.
// Cada front-end cumpre esse contrato a sua maneira.
class Relatavel {
public:
    virtual ~Relatavel() = default;

    virtual std::string relato() const = 0;
};
