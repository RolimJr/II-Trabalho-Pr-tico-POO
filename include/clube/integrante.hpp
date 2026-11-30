#pragma once

#include <iosfwd>
#include <string>

// Base abstrata: toda pessoa do clube tem funcao e salario, mas cada tipo
// responde a seu modo. A ficha (moldura) e da base; o conteudo e das derivadas.
class Integrante {
public:
    explicit Integrante(std::string nomeCompleto);
    virtual ~Integrante() = default;

    Integrante(const Integrante&) = delete;
    Integrante& operator=(const Integrante&) = delete;

    virtual std::string funcao() const = 0;
    virtual int salarioMensal() const = 0;

    const std::string& nome() const;

    // Nao virtual (R11): monta a ficha chamando as puras.
    std::string ficha() const;

private:
    std::string nome_;
};

std::ostream& operator<<(std::ostream& saida, const Integrante& integrante);
