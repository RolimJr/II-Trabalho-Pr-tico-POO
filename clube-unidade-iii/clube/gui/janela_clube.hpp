#pragma once

#include <QString>
#include <QWidget>

#include "clube/elenco.hpp"
#include "clube/relatavel.hpp"

class QLabel;
class QLineEdit;
class QListWidget;
class QPushButton;

// A janela do clube. O QWidget vem primeiro (exigencia do moc); depois vem a
// interface de dominio Relatavel, que o terminal tambem cumpre.
class JanelaClube final : public QWidget, public Relatavel {
    Q_OBJECT

public:
    explicit JanelaClube(QWidget* pai = nullptr);

    std::string relato() const override;

private slots:
    void aoContratar();
    void aoDispensar();

private:
    void atualizarTela();
    void limparCampos();
    void mostrarStatus(const QString& texto);

    // O nucleo: o Elenco e dono dos integrantes. A janela so os mostra.
    Elenco elenco_;

    // Widgets: a posse e da arvore de objetos do Qt (todos tem a janela como pai).
    QLineEdit* campoNome_ = nullptr;
    QLineEdit* campoPosicao_ = nullptr;
    QLineEdit* campoCamisa_ = nullptr;
    QLineEdit* campoSalario_ = nullptr;
    QPushButton* botaoContratar_ = nullptr;
    QPushButton* botaoDispensar_ = nullptr;
    QListWidget* lista_ = nullptr;
    QLabel* rotuloStatus_ = nullptr;
    QLabel* rotuloRelato_ = nullptr;
};
