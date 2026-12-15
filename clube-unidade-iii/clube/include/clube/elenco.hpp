#pragma once

#include <functional>
#include <iosfwd>
#include <memory>
#include <optional>
#include <string>

#include "clube/colecao.hpp"
#include "clube/erros.hpp"
#include "clube/integrante.hpp"

// O elenco e uma colecao de integrantes. A heranca privada do vector mora em
// Colecao<T>; aqui o elenco acrescenta o que e do clube: contratar, dispensar,
// buscar e somar a folha.
class Elenco : public Colecao<Integrante> {
public:
    // O elenco passa a ser dono do integrante. Lanca ErroAcesso se for nulo.
    Integrante& contratar(std::unique_ptr<Integrante> novo);

    // Contrata so se o candidato passar na validacao; senao devolve o motivo
    // da recusa e o candidato e destruido. E a mesma regra para todo front-end.
    ResultadoIntegrante tentarContratar(std::unique_ptr<Integrante> candidato);

    // Devolve a posse a quem chamou; nullptr se o nome nao esta no elenco.
    std::unique_ptr<Integrante> dispensar(const std::string& nomeAlvo);

    // Dispensa exatamente este integrante (util quando ha nomes repetidos).
    std::unique_ptr<Integrante> dispensar(const Integrante& alvo);

    // Ausencia e uma resposta normal: quem busca pode continuar sem o integrante.
    std::optional<std::reference_wrapper<Integrante>> buscar(const std::string& nomeAlvo);

    // Soma dos salarios mensais de todo o elenco.
    int folhaMensal() const;
};

std::ostream& operator<<(std::ostream& saida, const Elenco& elenco);
