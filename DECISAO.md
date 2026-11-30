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

## Uso de assistente de IA

Usei o **Claude (Anthropic)**, pelo chat, para montar o projeto: propor a hierarquia, escrever o codigo C++, o CMake, o Makefile, o `contrato.hpp` e o rascunho destes textos. Eu li o resultado e rodei `make verifica`.

O que ele errou:
- Disse que eu tinha tres dias de prazo, quando o prazo era o proprio dia da conversa (30/11).
- Propos de inicio so duas concretas, o que nao permitia tres objetos de tres tipos diferentes em R10; foi preciso acrescentar `PreparadorFisico`.
- Na primeira tentativa de compilar, o ambiente dele nao tinha o CMake instalado.
