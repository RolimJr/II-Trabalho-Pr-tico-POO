#include "clube/entrada.hpp"

#include <charconv>
#include <system_error>

#include "clube/erros.hpp"

int lerInteiro(const std::string& texto, const std::string& campo) {
    const std::size_t inicio = texto.find_first_not_of(" \t");
    const std::size_t fim = texto.find_last_not_of(" \t");

    int valor = 0;
    bool valido = inicio != std::string::npos;
    if (valido) {
        const char* primeiro = texto.data() + inicio;
        const char* ultimo = texto.data() + fim + 1;
        const std::from_chars_result lido = std::from_chars(primeiro, ultimo, valor);
        valido = lido.ec == std::errc{} && lido.ptr == ultimo;
    }

    if (!valido) {
        throw ErroConteudo("o campo '" + campo + "' precisa de um numero inteiro, mas recebeu \""
                               + texto + "\"",
                           kCodigoEntradaNaoNumerica);
    }
    return valor;
}
