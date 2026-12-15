#pragma once

#include <algorithm>
#include <memory>
#include <utility>
#include <vector>

// Colecao dona dos seus itens. E feita com um vector, mas nao e um vector:
// so se adiciona e se retira. Nao expomos insert, erase, clear, push_back
// nem operator[].
template <typename T>
class Colecao : private std::vector<std::unique_ptr<T>> {
    using Base = std::vector<std::unique_ptr<T>>;

public:
    using Base::begin;
    using Base::empty;
    using Base::end;
    using Base::size;

    // A colecao passa a ser dona do item.
    T& adicionar(std::unique_ptr<T> novo) {
        Base::push_back(std::move(novo));
        return *Base::back();
    }

    // Retira o primeiro item que satisfaz o predicado e devolve a posse
    // a quem chamou; nullptr se nenhum satisfaz.
    template <typename Predicado>
    std::unique_ptr<T> retirarSe(Predicado quer) {
        const auto achado = std::find_if(
            Base::begin(), Base::end(),
            [&quer](const std::unique_ptr<T>& item) { return quer(*item); });
        if (achado == Base::end()) return nullptr;

        std::unique_ptr<T> saiu = std::move(*achado);
        Base::erase(achado);
        return saiu;
    }
};
