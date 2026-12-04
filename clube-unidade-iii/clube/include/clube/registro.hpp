#pragma once

#include <string>
#include <type_traits>
#include <vector>

// Guarda registros simples do clube, como numeros de camisa e nomes.
template <typename T>
class Registro {
    static_assert(std::is_copy_constructible_v<T>,
                  "Registro exige um tipo copiavel para armazenar dados do cadastro.");
    static_assert(std::is_integral_v<T> || std::is_same_v<T, std::string>,
                  "Registro aceita apenas numeros inteiros ou nomes em texto.");

public:
    void adicionar(const T& valor) { dados_.push_back(valor); }

    bool contem(const T& valor) const {
        for (const auto& item : dados_) {
            if (item == valor) return true;
        }
        return false;
    }

    std::size_t quantidade() const noexcept { return dados_.size(); }

    std::string formatar(const T& valor) const {
        if constexpr (std::is_integral_v<T>) {
            return "numero " + std::to_string(valor);
        } else {
            return "nome " + valor;
        }
    }

    std::string resumo() const {
        if constexpr (std::is_integral_v<T>) {
            return "cadastro numerico com " + std::to_string(dados_.size()) + " itens";
        } else {
            return "cadastro textual com " + std::to_string(dados_.size()) + " itens";
        }
    }

private:
    std::vector<T> dados_;
};
