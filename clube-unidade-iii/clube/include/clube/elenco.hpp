#pragma once

#include <iosfwd>
#include <memory>
#include <optional>
#include <functional>
#include <string>
#include <vector>

#include "clube/integrante.hpp"

// O elenco e feito com um vector, mas nao e um vector: so se contrata e se
// dispensa. Nao expomos insert, erase, clear, push_back nem operator[].
class Elenco : private std::vector<std::unique_ptr<Integrante>> {
    using Base = std::vector<std::unique_ptr<Integrante>>;

public:
    using Base::begin;
    using Base::empty;
    using Base::end;
    using Base::size;

    // O elenco passa a ser dono do integrante.
    Integrante& contratar(std::unique_ptr<Integrante> novo);

    // Devolve a posse a quem chamou; nullptr se o nome nao esta no elenco.
    std::unique_ptr<Integrante> dispensar(const std::string& nomeAlvo);

    // Ausencia e uma resposta normal: quem busca pode continuar sem o integrante.
    std::optional<std::reference_wrapper<Integrante>> buscar(const std::string& nomeAlvo);
};

std::ostream& operator<<(std::ostream& saida, const Elenco& elenco);
