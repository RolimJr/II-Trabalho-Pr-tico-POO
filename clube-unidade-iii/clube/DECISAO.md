# Decisoes de projeto

## 1. Por que a base e abstrata?

`Integrante` e abstrata porque "funcao" e "salario mensal" nao fazem sentido para um integrante generico: um clube nao tem gente sem funcao. Se a base tivesse um corpo padrao, uma nova derivada que esquecesse de sobrescrever herdaria um valor falso em silencio (um salario zero, uma funcao vazia) em vez de o compilador avisar.

## 2. Por que cada heranca e da forma que e?

- **Publica** (`Tecnico`, `PreparadorFisico`, `Jogador` de `Integrante`): todos eles *sao* integrantes do clube e precisam poder ser usados onde um integrante e esperado, como no acervo polimorfico.
- **Multipla** (`Jogador` de `Integrante` e `Convocavel`): o jogador e um integrante e, alem disso, cumpre o contrato de poder ser convocado. Tecnico e preparador nao sao convocaveis, por isso o contrato nao esta na base. Como `Convocavel` nao tem dado nenhum, nao ha ambiguidade de estado.
- **Privada** (`Colecao<T>` de `std::vector<std::unique_ptr<T>>`; o `Elenco` herda publicamente de `Colecao<Integrante>`): a colecao e feita com um vector, mas nao e um vector, e por tabela o elenco tambem nao e. Reexpus so `begin`, `end`, `size` e `empty`. Deixei de fora `insert`, `erase`, `clear`, `push_back` e `operator[]`, porque ninguem de fora deve poder inserir uma pessoa no meio, apagar o elenco inteiro ou trocar alguem por indice. Entrar e sair do elenco so acontece por `contratar`, `tentarContratar` e `dispensar`.

## 3. Quem e dono de quem?

O `Elenco` e dono dos integrantes contratados: ele guarda `std::unique_ptr<Integrante>`, e isso esta escrito no tipo. Quando o elenco e destruido, os integrantes sao destruidos junto, e o destrutor virtual de `Integrante` garante que a classe certa seja destruida. Em `dispensar`, a posse e devolvida a quem chamou (retorna um `unique_ptr`), entao o dispensado nao desaparece: passa a ser de quem o recebeu. No acervo do `main`, o `std::vector<std::unique_ptr<Integrante>>` e dono dos tres objetos. Nao ha `new` nem `delete` no codigo.

## 4. Por que cada operador e membro ou livre?

- `operator<<` e **livre** porque o lado esquerdo e o `std::ostream`, que nao e uma classe minha e eu nao posso adicionar um metodo a ele. Existem duas versoes, para `Integrante` e para `Elenco`.
- `Jogador::operator+=` e **membro** porque o lado esquerdo e o proprio jogador, que e quem tem a contagem de gols e a altera. Devolve `Jogador&`, como o `+=` embutido, e por isso da para encadear `(j += 2) += 1`.

## Unidade III

### 5. Por que `Registro` virou template?

O cadastro de numeros de camisa e o cadastro de nomes precisariam repetir a mesma estrutura de armazenamento, busca e contagem. Com `Registro<T>`, a implementacao fica em um lugar so e pode ser usada com `int` e `std::string`, sem manter uma segunda e uma terceira copia do mesmo codigo.

### 6. Qual a razao de dominio de cada restricao?

O primeiro `static_assert` limita o cadastro a numeros inteiros ou nomes em texto, que sao os dois tipos de informacao que este registro do clube foi projetado para guardar. O segundo impede ponteiros, porque o cadastro deve guardar os valores dos dados e nao enderecos cuja validade dependeria de outro objeto.

### 7. Por que cada operacao de erro tem a forma que tem?

A busca `Elenco::buscar` devolve `std::optional` porque nao encontrar um integrante e uma resposta normal: quem chamou pode seguir sem ele. `interpretar_integrante` devolve `std::variant` porque quem chama precisa saber qual dos quatro motivos recusou o integrante (ponteiro nulo, nome vazio, numero de camisa invalido ou salario invalido) e decidir o que fazer. `exigir_integrante` lanca uma excecao quando nao consegue cumprir a promessa de devolver uma referencia valida; a hierarquia separa conteudo invalido de impossibilidade de acesso, e cada folha guarda um codigo estruturado.

### 8. Por que a base do CRTP nao e virtual, e por que o construtor e protegido?

`contador_de_instancias<T>` nao e uma base para acessar objetos por ponteiro de base; ela so compartilha a implementacao dos contadores com cada classe concreta. Por isso nao precisa de funcoes virtuais nem de destrutor virtual. O construtor protegido impede que o contador seja criado isoladamente: ele so deve existir como parte de `Jogador`, `Tecnico` ou `PreparadorFisico`.

## Unidade III — O que o compilador disse

As tres quebras abaixo foram feitas em copias temporarias dos arquivos. O codigo correto foi restaurado antes de compilar a versao final.

### Quebra 1 — `Registro<double>`

Comando: `g++ -std=c++17 -Iinclude -c /tmp/quebra_t1.cpp`

Mensagem real do compilador:

```text
include/clube/registro.hpp:12:41: error: static assertion failed: Registro aceita apenas numeros inteiros ou nomes em texto.
   12 |     static_assert(std::is_integral_v<T> || std::is_same_v<T, std::string>,
      |                   ~~~~~~~~~~~~~~~~~~~~~~^~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
include/clube/registro.hpp:12:41: note: '(((bool)std::is_integral_v<double>) || ((bool)std::is_same_v<double, std::__cxx11::basic_string<char> >))' evaluates to false
```

O `static_assert` que disparou foi o segundo: `Registro` nao aceita `double`, pois o cadastro foi definido para numeros inteiros e nomes em texto.

### Quebra 2 — trocar `if constexpr` por `if`

A quebra foi compilada instanciando `Registro<int>` e `Registro<std::string>` e chamando `formatar` nos dois. Mensagem real principal:

```text
/tmp/quebra_include/clube/registro.hpp:31:46: error: no matching function for call to 'to_string(const std::__cxx11::basic_string<char>&)'
   31 |             return "numero " + std::to_string(valor);
      |                                ~~~~~~~~~~~~~~^~~~~~~
```

O ramo numerico nao compila para `T = std::string`, pois `std::to_string` nao recebe uma string. Com `if constexpr`, esse ramo e descartado em tempo de compilacao para o tipo textual. A troca foi desfeita.

### Quebra 3 — adicionar `teste_novo` ao enum sem tratar no `switch`

Comando: `g++ -std=c++17 -Wall -Wextra -Wswitch -Werror ...`

Mensagem real do compilador:

```text
include/clube/erros.hpp:43:12: error: enumeration value 'teste_novo' not handled in switch [-Werror=switch]
   43 |     switch (motivo) {
      |            ^
cc1plus: all warnings being treated as errors
```

O compilador apontou que `descrever` nao tratava o novo valor `teste_novo`. O valor foi removido depois do teste.

## Unidade III — o segundo front-end

### 9. O que mudou de lugar no seu codigo para que a GUI fosse possivel?

O projeto ja vinha separado desde a Unidade I: as classes ficam na biblioteca `clube_lib`, sem `std::cout`, e a funcao que traduz motivo em texto (`descrever`) ja estava no nucleo desde a Unidade III. O que estava solto no `main` do terminal e nao era do terminal era a regra "so contrata quem passa na validacao": no terminal, `interpretar_integrante` e `contratar` eram chamadas separadas. Ela virou `Elenco::tentarContratar`, que terminal e janela chamam do mesmo jeito. Tambem foram para o nucleo a leitura de numero digitado (`lerInteiro`, que lanca `ErroConteudo`), a soma da folha (`Elenco::folhaMensal`) e o contrato `Relatavel`; e o `Elenco` passou a ser uma `Colecao<Integrante>`, o template de colecao de onde a `QListWidget` e preenchida. O `main.cpp` do terminal foi para `terminal/`.

### 10. Como se liga e desliga a GUI, e o que acontece com o `find_package` quando ela esta desligada?

A opcao se chama `CLUBE_GUI` (padrao `ON`). Ligada: `cmake -S . -B build -DCLUBE_GUI=ON` ou `make`. Desligada: `cmake -S . -B build-sem-gui -DCLUBE_GUI=OFF` ou `make GUI=OFF`. O `find_package(Qt6 ...)`, o `CMAKE_AUTOMOC` e o alvo `clube_gui` estao todos dentro de um `if(CLUBE_GUI)`, entao com `OFF` o Qt nao e procurado: confirmei escondendo o Qt do CMake, onde `make verifica GUI=OFF` passou normalmente e o `CMakeCache.txt` nao ficou com nenhum `Qt6_DIR`.

### 11. O Qt cria widgets com `new` e voce nao escreve `delete`. Isso contradiz o que voce aprendeu sobre posse?

Nao: sao duas disciplinas de posse, cada uma de um lado da fronteira. No nucleo, o `Elenco` e dono dos integrantes (`unique_ptr<Integrante>` dentro da `Colecao`) e os destroi junto com ele. Na GUI, os widgets sao criados com `new` e recebem a janela como pai, entao a arvore de objetos do Qt e a dona deles; a propria `JanelaClube` esta na pilha do `main`, e o `Elenco` e membro dela, destruido por ela como qualquer membro. A fronteira e `atualizarTela`: ela le `ficha()` de cada integrante e copia o texto para itens da lista, sem transferir posse nenhuma. A unica passagem de posse entre os lados e explicita no tipo: `tentarContratar` recebe um `unique_ptr<Jogador>`, e `dispensar` devolve um `unique_ptr`, que a janela deixa morrer no fim de `aoDispensar`. As referencias que o nucleo devolve (o `reference_wrapper` do variant, o `const Integrante&` do alvo) nao sao donas de nada.

### 12. O Qt proibe duas bases `QObject` em vez de resolve-las com heranca virtual. Por que?

Porque um `QObject` tem identidade: um nome, um pai, uma lista de filhos e um conjunto de conexoes de sinais e slots. Uma janela que fosse `QWidget` e `QLabel` ao mesmo tempo teria duas dessas identidades (dois pais possiveis, duas listas de filhos, dois conjuntos de conexoes) para um objeto que na tela e um so, e "quem e o pai desta janela" deixaria de ter uma resposta. A heranca virtual poderia fundir os dois `QObject` em um, mas ai o Qt teria de decidir sozinho qual das duas classes manda nos sinais, nas propriedades e na arvore, entao ele prefere proibir o caso. No meu projeto isso aparece na `JanelaClube`: ela tem uma base com identidade (`QWidget`) e uma base sem estado nenhum (`Relatavel`), a mesma regra da interface pura do R6.

## Unidade III — O que o compilador disse (Qt)

As tres quebras abaixo foram feitas em uma copia temporaria do projeto; o codigo certo nunca foi alterado. O script `scripts/quebras.sh` repete as tres e mostra as mensagens (aqui geradas em Ubuntu 24.04, g++ 13.3.0 e Qt 6.4.2).

### Quebra 1 — desligar o AUTOMOC

Troquei `set(CMAKE_AUTOMOC ON)` por `set(CMAKE_AUTOMOC OFF)` no `CMakeLists.txt` e construi. As mensagens vem da **ligacao**, e nao da compilacao: todos os `.cpp` compilam, e o ligador reclama no fim.

```text
main.cpp:(.text._ZN11JanelaClubeD2Ev[_ZN11JanelaClubeD5Ev]+0x13): undefined reference to `vtable for JanelaClube'
/usr/bin/ld: main.cpp:(.text._ZN11JanelaClubeD2Ev[_ZN11JanelaClubeD5Ev]+0x25): undefined reference to `vtable for JanelaClube'
/usr/bin/ld: main.cpp:(.text._ZN11JanelaClubeD2Ev[_ZN11JanelaClubeD5Ev]+0x3b): undefined reference to `vtable for JanelaClube'
```

O `Q_OBJECT` promete uma tabela virtual e um meta-objeto para `JanelaClube`; quem os escreve e o moc. Sem o moc, ninguem os escreveu, e o ligador nao os encontra.

### Quebra 2 — a interface `Relatavel` antes de `QWidget`

Troquei `public QWidget, public Relatavel` por `public Relatavel, public QWidget` em `gui/janela_clube.hpp`. O erro vem da **compilacao**, e do arquivo que o moc gerou, nao do meu:

```text
b/clube_gui_autogen/DMHXEJ42XS/moc_janela_clube.cpp:77:45: error: 'staticMetaObject' is not a member of 'Relatavel'
b/clube_gui_autogen/DMHXEJ42XS/moc_janela_clube.cpp:77:62: error: no matching function for call to 'QMetaObject::SuperData::link<<expression error> >()'
b/clube_gui_autogen/DMHXEJ42XS/moc_janela_clube.cpp:77:62: error: template argument 1 is invalid
```

O moc presume que a primeira base e a do Qt e pede a ela o `staticMetaObject`; a primeira base agora e a `Relatavel`, que nao tem nada disso.

### Quebra 3 — classe que deriva de duas classes do Qt

Criei `class JanelaDupla : public QWidget, public QLabel` com `Q_OBJECT`. Aqui sao duas mensagens, de duas ferramentas: a primeira e o aviso do **moc** (a regra do Qt), as outras sao do **compilador** (o diamante em C++):

```text
AutoMoc: gui/quebra_dupla.hpp:7:1: warning: Class JanelaDupla inherits from two QObject subclasses QWidget and QLabel. This is not supported!
b/clube_gui_autogen/DMHXEJ42XS/../../../gui/quebra_dupla.hpp:5:7: error: direct base 'QWidget' inaccessible in 'JanelaDupla' due to ambiguity [-Werror=inaccessible-base]
b/clube_gui_autogen/DMHXEJ42XS/moc_quebra_dupla.cpp:83:21: error: 'QObject' is an ambiguous base of 'JanelaDupla'
```

O moc diz que a hierarquia nao e suportada; o compilador diz por que ela nao funciona: `QWidget` e `QLabel` trazem cada um o seu `QObject`, e a base fica ambigua.

## Uso de assistentes de IA

Usei o **Claude (Anthropic)** anteriormente e o **ChatGPT (OpenAI)** nesta etapa. O ChatGPT foi usado para analisar o enunciado e o codigo existente, propor a implementacao dos templates e do tratamento de erros, atualizar a demonstracao e executar os testes de compilacao. Durante a verificacao, a primeira versao de um caso de teste para nome vazio nao recusava o objeto, porque o nome usado continha um espaco; o teste foi corrigido para usar uma string vazia e a demonstracao foi compilada novamente. Revisei as alteracoes e rodei `make verifica`.

Para o exercicio final da Unidade III usei de novo o **Claude (Anthropic)**, para escrever a janela Qt, a separacao em nucleo, terminal e GUI, o CMake com a opcao `CLUBE_GUI`, o script das quebras e o rascunho destes textos. Ele testou a janela em modo headless (`QT_QPA_PLATFORM=offscreen`), simulando os cliques, e rodou as checagens da correcao: o `grep` por `Q` no nucleo e a construcao com o Qt escondido do CMake. Eu li o resultado, rodei `make verifica` e abri a janela. O que ele errou: partiu da suposicao de que o repositorio so tinha a entrega da Unidade II e planejou criar do zero o template, o variant e as excecoes; so ao ler o repositorio viu que a Unidade III ja existia em `clube-unidade-iii/clube` e passou a reaproveita-la. As mensagens do Bloco D foram geradas pelo `scripts/quebras.sh` no ambiente dele (Ubuntu 24.04, Qt 6.4.2) e nao na minha maquina.
