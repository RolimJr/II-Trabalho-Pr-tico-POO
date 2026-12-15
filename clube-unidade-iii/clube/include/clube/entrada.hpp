#pragma once

#include <string>

// Codigo do ErroConteudo lancado quando o texto digitado nao e um inteiro.
inline constexpr int kCodigoEntradaNaoNumerica = 100;

// Converte o texto digitado por uma pessoa em inteiro.
// Lanca ErroConteudo se o texto nao for um inteiro; "campo" so ajuda a mensagem.
int lerInteiro(const std::string& texto, const std::string& campo);
