#pragma once

// CRTP: cada classe concreta recebe contadores estaticos independentes.
template <typename T>
class contador_de_instancias {
public:
    static int vivos() noexcept { return vivos_; }
    static int criados() noexcept { return criados_; }

protected:
    contador_de_instancias() noexcept {
        ++vivos_;
        ++criados_;
    }

    contador_de_instancias(const contador_de_instancias&) noexcept {
        ++vivos_;
        ++criados_;
    }

    ~contador_de_instancias() { --vivos_; }

private:
    inline static int vivos_ = 0;
    inline static int criados_ = 0;
};
