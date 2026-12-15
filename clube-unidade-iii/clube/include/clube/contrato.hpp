#pragma once

// Contrato do projeto: so static_assert. Se algo falhar, nao compila.

#include <memory>
#include <type_traits>
#include <vector>

#include "clube/convocavel.hpp"
#include "clube/elenco.hpp"
#include "clube/integrante.hpp"
#include "clube/jogador.hpp"
#include "clube/preparador_fisico.hpp"
#include "clube/relatavel.hpp"
#include "clube/tecnico.hpp"

// R5: base abstrata, destrutor virtual, nao copiavel
static_assert(std::is_abstract_v<Integrante>,
              "Integrante deve ser abstrata (tem funcoes puramente virtuais)");
static_assert(std::has_virtual_destructor_v<Integrante>,
              "Integrante deve ter destrutor virtual");
static_assert(!std::is_copy_constructible_v<Integrante> && !std::is_copy_assignable_v<Integrante>,
              "Integrante nao pode ser copiada por valor (copia e operator= deletados)");

// R6: interface pura, sem nenhum dado
static_assert(std::is_abstract_v<Convocavel> && std::has_virtual_destructor_v<Convocavel>,
              "Convocavel deve ser interface abstrata com destrutor virtual");
static_assert(sizeof(Convocavel) == sizeof(void*),
              "Convocavel nao pode ter dado algum: so o ponteiro da tabela virtual");

// R7: concretas nao abstratas, finais, com heranca publica
static_assert(!std::is_abstract_v<Jogador> && !std::is_abstract_v<Tecnico>
                  && !std::is_abstract_v<PreparadorFisico>,
              "as classes concretas nao podem ser abstratas");
static_assert(std::is_final_v<Jogador> && std::is_final_v<Tecnico>
                  && std::is_final_v<PreparadorFisico>,
              "as classes concretas devem ser final");
static_assert(std::is_convertible_v<Tecnico*, Integrante*>
                  && std::is_convertible_v<PreparadorFisico*, Integrante*>,
              "Tecnico e PreparadorFisico devem herdar publicamente de Integrante");

// R8: heranca multipla, uma afirmacao por base
static_assert(std::is_base_of_v<Integrante, Jogador> && std::is_convertible_v<Jogador*, Integrante*>,
              "Jogador deve derivar publicamente de Integrante");
static_assert(std::is_base_of_v<Convocavel, Jogador> && std::is_convertible_v<Jogador*, Convocavel*>,
              "Jogador deve derivar publicamente de Convocavel");

// R9: heranca privada: deriva do conteiner, mas nao converte para ele
static_assert(std::is_base_of_v<std::vector<std::unique_ptr<Integrante>>, Elenco>,
              "Elenco deve derivar do vector (feito com vector)");
static_assert(!std::is_convertible_v<Elenco*, std::vector<std::unique_ptr<Integrante>>*>,
              "Elenco nao pode converter para vector (nao e um vector: heranca privada)");

// Unidade III: a heranca privada do vector mora em Colecao<T>; o Elenco
// deriva publicamente da colecao e continua sem converter para o vector.
static_assert(std::is_convertible_v<Elenco*, Colecao<Integrante>*>,
              "Elenco deve derivar publicamente de Colecao<Integrante>");

// Unidade III: Relatavel e contrato puro, sem dado, que cada front-end cumpre.
static_assert(std::is_abstract_v<Relatavel> && std::has_virtual_destructor_v<Relatavel>
                  && sizeof(Relatavel) == sizeof(void*),
              "Relatavel deve ser interface pura: so funcao virtual e destrutor virtual");
