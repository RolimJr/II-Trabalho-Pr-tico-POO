#include "clube/elenco.hpp"

#include <algorithm>
#include <ostream>
#include <utility>
#include <variant>

#include "clube/erros.hpp"

Integrante& Elenco::contratar(std::unique_ptr<Integrante> novo) {
    if (!novo) throw ErroAcesso("nao foi possivel contratar um integrante nulo", 1);
    return adicionar(std::move(novo));
}

ResultadoIntegrante Elenco::tentarContratar(std::unique_ptr<Integrante> candidato) {
    const ResultadoIntegrante resultado = interpretar_integrante(candidato.get());
    if (const auto* motivo = std::get_if<MotivoIntegrante>(&resultado)) return *motivo;
    return std::ref(contratar(std::move(candidato)));
}

std::unique_ptr<Integrante> Elenco::dispensar(const std::string& nomeAlvo) {
    return retirarSe([&nomeAlvo](const Integrante& item) { return item.nome() == nomeAlvo; });
}

std::unique_ptr<Integrante> Elenco::dispensar(const Integrante& alvo) {
    return retirarSe([&alvo](const Integrante& item) { return &item == &alvo; });
}

std::optional<std::reference_wrapper<Integrante>> Elenco::buscar(const std::string& nomeAlvo) {
    const auto achado = std::find_if(
        begin(), end(),
        [&nomeAlvo](const std::unique_ptr<Integrante>& p) { return p->nome() == nomeAlvo; });
    if (achado == end()) return std::nullopt;
    return std::ref(**achado);
}

int Elenco::folhaMensal() const {
    int total = 0;
    for (const auto& pessoa : *this) total += pessoa->salarioMensal();
    return total;
}

std::ostream& operator<<(std::ostream& saida, const Elenco& elenco) {
    saida << "Elenco (" << elenco.size() << " pessoas)";
    for (const auto& pessoa : elenco) saida << "\n  - " << *pessoa;
    return saida;
}
