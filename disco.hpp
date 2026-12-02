#pragma once

#include <vector>

constexpr int TAM_PUNTERO = 4;

class Disco {
public:

    bool init(long tam_disco_mb, int tam_bloque_kb);

    int total_bloques() const { return static_cast<int>(mapa_.size()); }
    int tam_bloque() const { return tam_bloque_; }
    int bloques_libres() const { return libres_; }

    bool reservar(int bloque);
    bool liberar(int bloque);
    bool esta_libre(int bloque) const;

    int buscar_libre(int desde = 0) const;

    int buscar_hueco_contiguo(int n) const;

    int mayor_hueco(int *inicio = nullptr) const;

    int contar_huecos() const;

    double frag_externa() const;

    double utilizacion() const;

    void imprimir_mapa() const;

private:
    bool valido(int bloque) const;

    std::vector<char> mapa_;
    int tam_bloque_ = 0;
    int libres_ = 0;
};
