#include <QApplication>

#include "janela_clube.hpp"

int main(int argc, char* argv[]) {
    QApplication aplicacao(argc, argv);

    JanelaClube janela;
    janela.resize(720, 460);
    janela.show();

    return aplicacao.exec();
}
