# Clube

Sistema de gestao de um clube de futebol, o mesmo tema da Unidade I. O clube tem um conjunto de integrantes (jogadores, tecnico e preparador fisico), cada um com funcao e salario proprios, e um elenco que contrata e dispensa essas pessoas.

O jogador e o unico integrante que pode ser convocado para a selecao, entao esse contrato (estar apto e ter uma posicao na selecao) fica numa interface separada. O elenco e feito com um `std::vector` de `std::unique_ptr`, mas so expoe o que o clube faz de verdade: contratar e dispensar.

## Como compilar e rodar

Requisitos: g++ (C++17) e CMake 3.16 ou superior. Para a interface grafica, tambem o Qt 6 (modulo Widgets): `sudo apt install qt6-base-dev`.

```
make                # configura e compila os DOIS executaveis (clube_demo e clube_gui)
make roda           # compila e executa o terminal
make gui            # compila e abre a janela Qt
make verifica       # compila com -Werror, roda o terminal e confere que a ultima linha e vivos=0
make limpa          # apaga as pastas de compilacao

make verifica GUI=OFF   # sem Qt: so o nucleo e o terminal (pasta build-sem-gui/)
```

## As cinco classes

| Classe | Requisito | Papel | Heranca |
|---|---|---|---|
| `Integrante` | R5 | Base abstrata: `funcao()` e `salarioMensal()` puras, `ficha()` nao virtual | nenhuma (e a base) |
| `Convocavel` | R6 | Interface pura: `estaApto()` e `posicaoNaSelecao()` | nenhuma |
| `Jogador` (final) | R7 + R8 | Concreta; e um integrante e cumpre o contrato de convocavel | publica de `Integrante` e publica de `Convocavel` |
| `Tecnico` (final) | R7 | Concreta | publica de `Integrante` |
| `Elenco` | R9 | Colecao de integrantes: contrata, dispensa, busca | publica de `Colecao<Integrante>`, que e privada de `std::vector<std::unique_ptr<Integrante>>` |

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
 busca Carlos Silva: encontrado
 busca Nome inexistente: nullopt
=== 3. os contadores ===
 dentro do escopo: jogadores=1 tecnicos=1 preparadores=1 vivos=3 criados=10
 depois do escopo: jogadores=0 tecnicos=0 preparadores=0 vivos=0
=== 4. os templates ===
 numero 10 | cadastro numerico com 2 itens | contem 9=sim
 nome Rafael Souza | cadastro textual com 2 itens | contem Carlos Silva=sim
 CRTP: jogadores vivos=0 criados=4 | tecnicos vivos=0 criados=3 | preparadores vivos=0 criados=3
=== 5. os erros ===
 aceito: Marcos Lima
 recusado: integrante inexistente
 recusado: salario deve ser positivo
 recusado: nome nao informado
 recusado: numero de camisa deve ser positivo
 optional da busca: nullopt
 mesma entrada ruim, duas promessas:
 interpretar_x:  recusado: salario deve ser positivo
 exigir_x: excecao: salario deve ser positivo (codigo=3)
 falha de acesso: nao foi possivel contratar um integrante nulo (codigo=1)
=== 6. a contratacao pelo nucleo ===
 [terminal] 0 pessoas | folha mensal: R$ 0
 aceito: Diego Costa
 recusado: nome nao informado
 recusado: numero de camisa deve ser positivo
 recusado: salario deve ser positivo
 erro de entrada: o campo 'camisa' precisa de um numero inteiro, mas recebeu "doze" (codigo=100)
 [terminal] 1 pessoas | folha mensal: R$ 18000
vivos=0
```

## Unidade III

- `Registro<T>` e um template de classe para cadastrar numeros de camisa (`int`) e nomes (`std::string`), com restricoes por `static_assert` e formatacao por `if constexpr`.
- `contador_de_instancias<T>` aplica CRTP e mantém contadores independentes para `Jogador`, `Tecnico` e `PreparadorFisico`.
- `Elenco::buscar` usa `std::optional` quando o nome nao existe.
- `erros.hpp` define a hierarquia de excecoes, os quatro motivos de recusa e as operacoes `interpretar_integrante` (`std::variant`) e `exigir_integrante` (excecao).
- O `DECISAO.md` registra as quatro novas decisoes e as tres quebras temporarias com os diagnosticos do compilador.
- `Colecao<T>` e o template de colecao dona dos itens (`unique_ptr<T>`), com heranca privada de `std::vector`. O `Elenco` e uma `Colecao<Integrante>`.

## Exercicio final da Unidade III: o segundo front-end

O mesmo nucleo agora tem duas interfaces, e o nucleo nao sabe qual delas esta na frente dele.

| Parte | Onde | Conhece |
|---|---|---|
| nucleo | `include/clube/` e `src/` (biblioteca `clube_lib`) | nem o Qt nem o terminal |
| terminal | `terminal/` (executavel `clube_demo`) | o nucleo |
| GUI | `gui/` (executavel `clube_gui`) | o Qt e o nucleo |

- **Ligar e desligar a GUI:** a opcao `CLUBE_GUI` do CMake (`-DCLUBE_GUI=ON` ou `OFF`; no Makefile, `GUI=ON` ou `GUI=OFF`). Com `OFF` o `find_package(Qt6)` nem e chamado.
- **A janela** (`gui/janela_clube.hpp/.cpp`): `JanelaClube` deriva de `QWidget` (primeiro) e da interface `Relatavel` do nucleo, que o terminal tambem cumpre. Quatro `QLineEdit`, dois `QPushButton`, uma `QListWidget` e dois `QLabel`, em `QVBoxLayout` e `QHBoxLayout` aninhados.
- **Contratar jogador:** os textos digitados passam por `lerInteiro` (se nao for numero, `ErroConteudo` vira um `QMessageBox`); depois `Elenco::tentarContratar` valida (se recusar, o motivo vira o texto do `QLabel` de status, pela mesma funcao `descrever` que o terminal usa).
- **Lista:** e preenchida percorrendo o `Elenco` (uma `Colecao<Integrante>`), e nao guarda copia dos dados.
- **Quebras do Bloco D:** `bash scripts/quebras.sh` as refaz numa copia temporaria; as mensagens estao no `DECISAO.md`.
