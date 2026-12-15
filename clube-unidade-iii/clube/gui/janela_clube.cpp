#include "janela_clube.hpp"

#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>

#include <functional>
#include <iterator>
#include <memory>
#include <string>
#include <variant>

#include "clube/entrada.hpp"
#include "clube/erros.hpp"
#include "clube/jogador.hpp"
#include "clube/preparador_fisico.hpp"
#include "clube/tecnico.hpp"

namespace {

// A fronteira: std::string do nucleo <-> QString da GUI. So aqui.
QString paraQt(const std::string& texto) { return QString::fromStdString(texto); }
QString paraQt(const char* texto) { return QString::fromUtf8(texto); }
std::string paraNucleo(const QString& texto) { return texto.trimmed().toStdString(); }

void preencherElencoInicial(Elenco& elenco) {
    elenco.contratar(std::make_unique<Tecnico>("Paulo Mendes", "4-3-3", 40000));
    elenco.contratar(std::make_unique<PreparadorFisico>("Ana Ribeiro", "recuperacao", 12000));
    elenco.contratar(std::make_unique<Jogador>("Carlos Silva", "Goleiro", 1, 9000));
    elenco.contratar(std::make_unique<Jogador>("Rafael Souza", "Meia", 8, 15000));
}

}  // namespace

JanelaClube::JanelaClube(QWidget* pai) : QWidget(pai) {
    setWindowTitle("Clube");

    campoNome_ = new QLineEdit(this);
    campoNome_->setPlaceholderText("Nome");
    campoPosicao_ = new QLineEdit(this);
    campoPosicao_->setPlaceholderText("Posicao");
    campoCamisa_ = new QLineEdit(this);
    campoCamisa_->setPlaceholderText("Camisa");
    campoSalario_ = new QLineEdit(this);
    campoSalario_->setPlaceholderText("Salario");

    botaoContratar_ = new QPushButton("Contratar jogador", this);
    botaoDispensar_ = new QPushButton("Dispensar selecionado", this);
    lista_ = new QListWidget(this);
    rotuloStatus_ = new QLabel("Preencha os campos e clique em Contratar.", this);
    rotuloRelato_ = new QLabel(this);

    auto* campos = new QHBoxLayout;
    campos->addWidget(campoNome_, 3);
    campos->addWidget(campoPosicao_, 2);
    campos->addWidget(campoCamisa_, 1);
    campos->addWidget(campoSalario_, 1);

    auto* botoes = new QHBoxLayout;
    botoes->addWidget(botaoContratar_);
    botoes->addWidget(botaoDispensar_);

    auto* raiz = new QVBoxLayout(this);
    raiz->addLayout(campos);
    raiz->addLayout(botoes);
    raiz->addWidget(lista_);
    raiz->addWidget(rotuloStatus_);
    raiz->addWidget(rotuloRelato_);

    connect(botaoContratar_, &QPushButton::clicked, this, &JanelaClube::aoContratar);
    connect(botaoDispensar_, &QPushButton::clicked, this, &JanelaClube::aoDispensar);
    connect(campoSalario_, &QLineEdit::returnPressed, this, &JanelaClube::aoContratar);

    preencherElencoInicial(elenco_);
    atualizarTela();
}

std::string JanelaClube::relato() const {
    return "Elenco: " + std::to_string(elenco_.size()) + " pessoas | folha mensal: R$ "
           + std::to_string(elenco_.folhaMensal());
}

void JanelaClube::aoContratar() {
    try {
        const std::string nome = paraNucleo(campoNome_->text());
        const std::string posicao = paraNucleo(campoPosicao_->text());
        const int camisa = lerInteiro(paraNucleo(campoCamisa_->text()), "camisa");
        const int salario = lerInteiro(paraNucleo(campoSalario_->text()), "salario");

        const ResultadoIntegrante resultado =
            elenco_.tentarContratar(std::make_unique<Jogador>(nome, posicao, camisa, salario));

        // A recusa vira texto pela mesma funcao que o terminal usa: descrever().
        if (const auto* motivo = std::get_if<MotivoIntegrante>(&resultado)) {
            mostrarStatus(paraQt(std::string(descrever(*motivo))));
            return;
        }

        const Integrante& contratado = std::get<std::reference_wrapper<Integrante>>(resultado).get();
        mostrarStatus("Contratado: " + paraQt(contratado.nome()));
        limparCampos();
        atualizarTela();
    } catch (const ErroConteudo& erro) {
        QMessageBox::warning(this, "Entrada invalida",
                             paraQt(erro.what()) + "\n\nCodigo do erro: " + QString::number(erro.codigo()));
    } catch (const ErroClube& erro) {
        QMessageBox::critical(this, "Erro do clube", paraQt(erro.what()));
    }
}

void JanelaClube::aoDispensar() {
    const int linha = lista_->currentRow();
    if (linha < 0) {
        mostrarStatus("Selecione alguem na lista para dispensar.");
        return;
    }

    // A linha da lista e a posicao na colecao: a lista e um reflexo do elenco.
    const Integrante& alvo = **std::next(elenco_.begin(), linha);
    const std::unique_ptr<Integrante> saiu = elenco_.dispensar(alvo);
    mostrarStatus("Dispensado: " + paraQt(saiu->nome()));
    atualizarTela();
}

void JanelaClube::atualizarTela() {
    lista_->clear();
    for (const auto& pessoa : elenco_) lista_->addItem(paraQt(pessoa->ficha()));
    rotuloRelato_->setText(paraQt(relato()));
}

void JanelaClube::limparCampos() {
    campoNome_->clear();
    campoPosicao_->clear();
    campoCamisa_->clear();
    campoSalario_->clear();
    campoNome_->setFocus();
}

void JanelaClube::mostrarStatus(const QString& texto) { rotuloStatus_->setText(texto); }
