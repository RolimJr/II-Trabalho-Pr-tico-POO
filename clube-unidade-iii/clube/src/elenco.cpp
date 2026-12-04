#include "clube/elenco.hpp"

#include <algorithm>
#include <ostream>
#include "clube/erros.hpp"
#include <utility>

Integrante& Elenco::contratar(std::unique_ptr<Integrante> novo) {
    if (!novo) throw ErroAcesso("nao foi possivel contratar um integrante nulo", 1);
    Base::push_back(std::move(novo));
    return *Base::back();
}

std::unique_ptr<Integrante> Elenco::dispensar(const std::string& nomeAlvo) {
    const auto achado = std::find_if(
        Base::begin(), Base::end(),
        [&nomeAlvo](const std::unique_ptr<Integrante>& p) { return p->nome() == nomeAlvo; });
    if (achado == Base::end()) return nullptr;

    std::unique_ptr<Integrante> saiu = std::move(*achado);
    Base::erase(achado);
    return saiu;
}

std::ostream& operator<<(std::ostream& saida, const Elenco& elenco) {
    saida << "Elenco (" << elenco.size() << " pessoas)";
    for (const auto& pessoa : elenco) saida << "\n  - " << *pessoa;
    return saida;
}


std::optional<std::reference_wrapper<Integrante>> Elenco::buscar(const std::string& nomeAlvo) {
    const auto achado = std::find_if(
        Base::begin(), Base::end(),
        [&nomeAlvo](const std::unique_ptr<Integrante>& p) { return p->nome() == nomeAlvo; });
    if (achado == Base::end()) return std::nullopt;
    return std::ref(**achado);
}
