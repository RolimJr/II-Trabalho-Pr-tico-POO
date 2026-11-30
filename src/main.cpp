#include <iostream>
#include <memory>
#include <vector>

#include "clube/contrato.hpp"
#include "clube/elenco.hpp"
#include "clube/jogador.hpp"
#include "clube/preparador_fisico.hpp"
#include "clube/tecnico.hpp"

namespace {

int totalVivos() {
    return Jogador::vivos() + Tecnico::vivos() + PreparadorFisico::vivos();
}

int totalCriados() {
    return Jogador::criados() + Tecnico::criados() + PreparadorFisico::criados();
}

void secaoPolimorfica() {
    std::cout << "=== 1. o acervo polimorfico ===\n";
    std::vector<std::unique_ptr<Integrante>> acervo;
    acervo.push_back(std::make_unique<Jogador>("Rafael Souza", "Meia", 8, 15000));
    acervo.push_back(std::make_unique<Tecnico>("Paulo Mendes", "4-3-3", 40000));
    acervo.push_back(std::make_unique<PreparadorFisico>("Ana Ribeiro", "recuperacao", 12000));

    for (const auto& integrante : acervo) {
        std::cout << " " << integrante->ficha() << '\n';
    }
}

void secaoOperadores() {
    std::cout << "=== 2. os operadores ===\n";
    Jogador artilheiro("Bruno Alves", "Atacante", 9, 20000);
    (artilheiro += 2) += 1;
    std::cout << " " << artilheiro << " | gols=" << artilheiro.gols() << '\n';

    Elenco elenco;
    elenco.contratar(std::make_unique<Jogador>("Carlos Silva", "Goleiro", 1, 9000));
    elenco.contratar(std::make_unique<Tecnico>("Paulo Mendes", "4-3-3", 40000));
    elenco.contratar(std::make_unique<PreparadorFisico>("Ana Ribeiro", "recuperacao", 12000));
    std::cout << " " << elenco << '\n';

    const std::unique_ptr<Integrante> saiu = elenco.dispensar("Paulo Mendes");
    std::cout << " dispensado: " << *saiu << '\n';
    std::cout << " " << elenco << '\n';
}

void secaoContadores() {
    std::cout << "=== 3. os contadores ===\n";
    {
        Jogador jogador("Diego Costa", "Atacante", 11, 18000);
        Tecnico tecnico("Paulo Mendes", "4-4-2", 40000);
        PreparadorFisico preparador("Ana Ribeiro", "forca", 12000);
        std::cout << " dentro do escopo: jogadores=" << Jogador::vivos()
                  << " tecnicos=" << Tecnico::vivos()
                  << " preparadores=" << PreparadorFisico::vivos()
                  << " vivos=" << totalVivos() << " criados=" << totalCriados() << '\n';
    }
    std::cout << " depois do escopo: jogadores=" << Jogador::vivos()
              << " tecnicos=" << Tecnico::vivos()
              << " preparadores=" << PreparadorFisico::vivos()
              << " vivos=" << totalVivos() << '\n';
}

}  // namespace

int main() {
    secaoPolimorfica();
    secaoOperadores();
    secaoContadores();
    std::cout << "vivos=" << totalVivos() << '\n';
    return 0;
}
