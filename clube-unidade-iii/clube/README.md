# Clube

Sistema de gestao de um clube de futebol, o mesmo tema da Unidade I. O clube tem um conjunto de integrantes (jogadores, tecnico e preparador fisico), cada um com funcao e salario proprios, e um elenco que contrata e dispensa essas pessoas.

O jogador e o unico integrante que pode ser convocado para a selecao, entao esse contrato (estar apto e ter uma posicao na selecao) fica numa interface separada. O elenco e feito com um `std::vector` de `std::unique_ptr`, mas so expoe o que o clube faz de verdade: contratar e dispensar.

## Como compilar e rodar

Requisitos: g++ (C++17) e CMake 3.16 ou superior.

```
make          # configura e compila
make roda     # compila e executa a demonstracao
make verifica # compila com -Werror, roda e confere que a ultima linha e vivos=0
make limpa    # apaga a pasta build/
```

## As cinco classes

| Classe | Requisito | Papel | Heranca |
|---|---|---|---|
| `Integrante` | R5 | Base abstrata: `funcao()` e `salarioMensal()` puras, `ficha()` nao virtual | nenhuma (e a base) |
| `Convocavel` | R6 | Interface pura: `estaApto()` e `posicaoNaSelecao()` | nenhuma |
| `Jogador` (final) | R7 + R8 | Concreta; e um integrante e cumpre o contrato de convocavel | publica de `Integrante` e publica de `Convocavel` |
| `Tecnico` (final) | R7 | Concreta | publica de `Integrante` |
| `Elenco` | R9 | Colecao de integrantes, so contrata e dispensa | privada de `std::vector<std::unique_ptr<Integrante>>` |

Alem das cinco, existe `PreparadorFisico` (final, publica de `Integrante`), terceira concreta, necessaria para que o conteiner polimorfico de R10 tenha tres objetos de tres tipos diferentes.

## Saida de `make roda`

```
=== 1. o acervo polimorfico ===
 Rafael Souza | Jogador #8 (Meia) | R$ 15000
 Paulo Mendes | Tecnico (esquema 4-3-3) | R$ 40000
 Ana Ribeiro | Preparador fisico (recuperacao) | R$ 12000
=== 2. os operadores ===
 Bruno Alves | Jogador #9 (Atacante) | R$ 20000 | gols=3
 Elenco (3 pessoas)
  - Carlos Silva | Jogador #1 (Goleiro) | R$ 9000
  - Paulo Mendes | Tecnico (esquema 4-3-3) | R$ 40000
  - Ana Ribeiro | Preparador fisico (recuperacao) | R$ 12000
 dispensado: Paulo Mendes | Tecnico (esquema 4-3-3) | R$ 40000
 Elenco (2 pessoas)
  - Carlos Silva | Jogador #1 (Goleiro) | R$ 9000
  - Ana Ribeiro | Preparador fisico (recuperacao) | R$ 12000
=== 3. os contadores ===
 dentro do escopo: jogadores=1 tecnicos=1 preparadores=1 vivos=3 criados=10
 depois do escopo: jogadores=0 tecnicos=0 preparadores=0 vivos=0
vivos=0
```


## Unidade III

- `Registro<T>` e um template de classe para cadastrar numeros de camisa (`int`) e nomes (`std::string`), com restricoes por `static_assert` e formatacao por `if constexpr`.
- `contador_de_instancias<T>` aplica CRTP e mantém contadores independentes para `Jogador`, `Tecnico` e `PreparadorFisico`.
- `Elenco::buscar` usa `std::optional` quando o nome nao existe.
- `erros.hpp` define a hierarquia de excecoes, os quatro motivos de recusa e as operacoes `interpretar_integrante` (`std::variant`) e `exigir_integrante` (excecao).
- O `DECISAO.md` registra as quatro novas decisoes e as tres quebras temporarias com os diagnosticos do compilador.
