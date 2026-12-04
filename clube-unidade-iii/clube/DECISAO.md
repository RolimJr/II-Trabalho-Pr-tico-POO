# Decisoes de projeto

## 1. Por que a base e abstrata?

`Integrante` e abstrata porque "funcao" e "salario mensal" nao fazem sentido para um integrante generico: um clube nao tem gente sem funcao. Se a base tivesse um corpo padrao, uma nova derivada que esquecesse de sobrescrever herdaria um valor falso em silencio (um salario zero, uma funcao vazia) em vez de o compilador avisar.

## 2. Por que cada heranca e da forma que e?

- **Publica** (`Tecnico`, `PreparadorFisico`, `Jogador` de `Integrante`): todos eles *sao* integrantes do clube e precisam poder ser usados onde um integrante e esperado, como no acervo polimorfico.
- **Multipla** (`Jogador` de `Integrante` e `Convocavel`): o jogador e um integrante e, alem disso, cumpre o contrato de poder ser convocado. Tecnico e preparador nao sao convocaveis, por isso o contrato nao esta na base. Como `Convocavel` nao tem dado nenhum, nao ha ambiguidade de estado.
- **Privada** (`Elenco` de `std::vector<...>`): o elenco e feito com um vector, mas nao e um vector. Reexpus so `begin`, `end`, `size` e `empty`. Deixei de fora `insert`, `erase`, `clear`, `push_back` e `operator[]`, porque ninguem de fora deve poder inserir uma pessoa no meio, apagar o elenco inteiro ou trocar alguem por indice. Entrar e sair do elenco so acontece por `contratar` e `dispensar`.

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

## Uso de assistentes de IA

Usei o **Claude (Anthropic)** anteriormente e o **ChatGPT (OpenAI)** nesta etapa. O ChatGPT foi usado para analisar o enunciado e o codigo existente, propor a implementacao dos templates e do tratamento de erros, atualizar a demonstracao e executar os testes de compilacao. Durante a verificacao, a primeira versao de um caso de teste para nome vazio nao recusava o objeto, porque o nome usado continha um espaco; o teste foi corrigido para usar uma string vazia e a demonstracao foi compilada novamente. Revisei as alteracoes e rodei `make verifica`.
