#pragma once

#include <string>

#include "clube/convocavel.hpp"
#include "clube/integrante.hpp"
#include "clube/contador_de_instancias.hpp"

class Jogador final : public Integrante, public contador_de_instancias<Jogador>, public Convocavel {
public:
    Jogador(std::string nomeCompleto, std::string posicaoEmCampo, int numeroCamisa, int salario);
    ~Jogador() override;

    std::string funcao() const override;
    int salarioMensal() const override;
    bool estaApto() const override;
    std::string posicaoNaSelecao() const override;

    // Soma gols ao jogador e devolve o proprio jogador, como o += embutido.
    Jogador& operator+=(int golsMarcados);

    int gols() const;
    int numero() const;
    void setLesionado(bool lesionado);

    static int vivos();
    static int criados();

private:
    std::string posicao_;
    int numero_;
    int salario_;
    int gols_ = 0;
    bool lesionado_ = false;
};
