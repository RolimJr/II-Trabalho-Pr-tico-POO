#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <variant>

#include "clube/contrato.hpp"
#include "clube/entrada.hpp"
#include "clube/elenco.hpp"
#include "clube/erros.hpp"
#include "clube/jogador.hpp"
#include "clube/preparador_fisico.hpp"
#include "clube/registro.hpp"
#include "clube/relatavel.hpp"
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

    const auto encontrado = elenco.buscar("Carlos Silva");
    std::cout << " busca Carlos Silva: " << (encontrado ? "encontrado" : "ausente") << '\n';
    const auto ausente = elenco.buscar("Nome inexistente");
    std::cout << " busca Nome inexistente: " << (ausente ? "encontrado" : "nullopt") << '\n';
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

void secaoTemplates() {
    std::cout << "=== 4. os templates ===\n";
    Registro<int> numerosCamisa;
    numerosCamisa.adicionar(10);
    numerosCamisa.adicionar(9);
    Registro<std::string> nomes;
    nomes.adicionar("Rafael Souza");
    nomes.adicionar("Carlos Silva");
    std::cout << " " << numerosCamisa.formatar(10) << " | "
              << numerosCamisa.resumo() << " | contem 9="
              << (numerosCamisa.contem(9) ? "sim" : "nao") << '\n';
    std::cout << " " << nomes.formatar("Rafael Souza") << " | "
              << nomes.resumo() << " | contem Carlos Silva="
              << (nomes.contem("Carlos Silva") ? "sim" : "nao") << '\n';

    std::cout << " CRTP: jogadores vivos=" << Jogador::vivos()
              << " criados=" << Jogador::criados()
              << " | tecnicos vivos=" << Tecnico::vivos()
              << " criados=" << Tecnico::criados()
              << " | preparadores vivos=" << PreparadorFisico::vivos()
              << " criados=" << PreparadorFisico::criados() << '\n';
}

void mostrarResultado(const ResultadoIntegrante& resultado) {
    if (const auto* integrante = std::get_if<std::reference_wrapper<Integrante>>(&resultado)) {
        std::cout << " aceito: " << integrante->get().nome() << '\n';
    } else {
        const auto motivo = std::get<MotivoIntegrante>(resultado);
        std::cout << " recusado: " << descrever(motivo) << '\n';
    }
}

void secaoErros() {
    std::cout << "=== 5. os erros ===\n";
    Jogador valido("Marcos Lima", "Zagueiro", 4, 11000);
    Jogador salarioInvalido("Joao Silva", "Atacante", 7, 0);
    Jogador nomeVazio("", "Atacante", 3, 9000);
    Jogador camisaInvalida("Pedro Santos", "Lateral", 0, 9000);

    mostrarResultado(interpretar_integrante(&valido));
    mostrarResultado(interpretar_integrante(nullptr));
    mostrarResultado(interpretar_integrante(&salarioInvalido));
    mostrarResultado(interpretar_integrante(&nomeVazio));
    mostrarResultado(interpretar_integrante(&camisaInvalida));

    Elenco elenco;
    const auto ausente = elenco.buscar("Atleta que nao esta no elenco");
    std::cout << " optional da busca: " << (ausente ? "valor" : "nullopt") << '\n';

    std::cout << " mesma entrada ruim, duas promessas:\n";
    const ResultadoIntegrante resposta = interpretar_integrante(&salarioInvalido);
    std::cout << " interpretar_x: ";
    mostrarResultado(resposta);
    std::cout << " exigir_x: ";
    try {
        (void)exigir_integrante(&salarioInvalido);
    } catch (const ErroClube& erro) {
        std::cout << "excecao: " << erro.what();
        if (const auto* conteudo = dynamic_cast<const ErroConteudo*>(&erro)) {
            std::cout << " (codigo=" << conteudo->codigo() << ")";
        }
        std::cout << '\n';
    }

    try {
        (void)elenco.contratar(nullptr);
    } catch (const ErroAcesso& erro) {
        std::cout << " falha de acesso: " << erro.what()
                  << " (codigo=" << erro.codigo() << ")\n";
    }
}

// O terminal cumpre Relatavel a sua maneira: uma linha para o console.
class PainelTerminal final : public Relatavel {
public:
    explicit PainelTerminal(const Elenco& elenco) : elenco_(elenco) {}

    std::string relato() const override {
        return "[terminal] " + std::to_string(elenco_.size()) + " pessoas | folha mensal: R$ "
               + std::to_string(elenco_.folhaMensal());
    }

private:
    const Elenco& elenco_;
};

void secaoContratacao() {
    std::cout << "=== 6. a contratacao pelo nucleo ===\n";
    Elenco elenco;
    const PainelTerminal painel(elenco);
    std::cout << " " << painel.relato() << '\n';

    const auto tentar = [&elenco](const std::string& nome, const std::string& camisa,
                                  const std::string& salario) {
        try {
            auto candidato = std::make_unique<Jogador>(nome, "Atacante", lerInteiro(camisa, "camisa"),
                                                       lerInteiro(salario, "salario"));
            mostrarResultado(elenco.tentarContratar(std::move(candidato)));
        } catch (const ErroConteudo& erro) {
            std::cout << " erro de entrada: " << erro.what() << " (codigo=" << erro.codigo() << ")\n";
        }
    };
    tentar("Diego Costa", "11", "18000");
    tentar("", "12", "9000");
    tentar("Lucas Pereira", "0", "9000");
    tentar("Lucas Pereira", "12", "0");
    tentar("Lucas Pereira", "doze", "9000");

    std::cout << " " << painel.relato() << '\n';
}

}  // namespace

int main() {
    secaoPolimorfica();
    secaoOperadores();
    secaoContadores();
    secaoTemplates();
    secaoErros();
    secaoContratacao();
    std::cout << "vivos=" << totalVivos() << '\n';
    return 0;
}
