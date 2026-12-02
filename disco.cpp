#include "disco.hpp"

#include <iostream>

bool Disco::init(long tam_disco_mb, int tam_bloque_kb)
{
    if (tam_disco_mb <= 0 || tam_bloque_kb <= 0)
        return false;

    const long bytes_disco  = tam_disco_mb * 1024L * 1024L;
    const long bytes_bloque = static_cast<long>(tam_bloque_kb) * 1024L;
    if (bytes_bloque > bytes_disco)
        return false;

    const long n = bytes_disco / bytes_bloque;
    if (n <= 0 || n > 20000000L)
        return false;

    mapa_.assign(static_cast<size_t>(n), 0);
    tam_bloque_ = static_cast<int>(bytes_bloque);
    libres_     = static_cast<int>(n);
    return true;
}

bool Disco::valido(int bloque) const
{
    return bloque >= 0 && bloque < total_bloques();
}

bool Disco::reservar(int bloque)
{
    if (!valido(bloque) || mapa_[bloque] != 0)
        return false;
    mapa_[bloque] = 1;
    --libres_;
    return true;
}

bool Disco::liberar(int bloque)
{
    if (!valido(bloque) || mapa_[bloque] != 1)
        return false;
    mapa_[bloque] = 0;
    ++libres_;
    return true;
}

bool Disco::esta_libre(int bloque) const
{
    return valido(bloque) && mapa_[bloque] == 0;
}

int Disco::buscar_libre(int desde) const
{
    if (desde < 0)
        desde = 0;
    for (int i = desde; i < total_bloques(); ++i)
        if (mapa_[i] == 0)
            return i;
    return -1;
}

int Disco::buscar_hueco_contiguo(int n) const
{
    if (n <= 0)
        return -1;
    int corrida = 0;
    for (int i = 0; i < total_bloques(); ++i) {
        if (mapa_[i] == 0) {
            if (++corrida == n)
                return i - n + 1;
        } else {
            corrida = 0;
        }
    }
    return -1;
}

int Disco::mayor_hueco(int *inicio) const
{
    int corrida = 0, mejor = 0, inicio_mejor = -1;
    for (int i = 0; i < total_bloques(); ++i) {
        if (mapa_[i] == 0) {
            if (++corrida > mejor) {
                mejor        = corrida;
                inicio_mejor = i - corrida + 1;
            }
        } else {
            corrida = 0;
        }
    }
    if (inicio != nullptr)
        *inicio = inicio_mejor;
    return mejor;
}

int Disco::contar_huecos() const
{
    int huecos = 0;
    bool dentro = false;
    for (char b : mapa_) {
        if (b == 0) {
            if (!dentro) {
                ++huecos;
                dentro = true;
            }
        } else {
            dentro = false;
        }
    }
    return huecos;
}

double Disco::frag_externa() const
{
    if (libres_ <= 0)
        return 0.0;
    return 1.0 - static_cast<double>(mayor_hueco()) / libres_;
}

double Disco::utilizacion() const
{
    if (total_bloques() == 0)
        return 0.0;
    return static_cast<double>(total_bloques() - libres_) / total_bloques();
}

void Disco::imprimir_mapa() const
{
    std::cout << "  mapa [";
    for (int i = 0; i < total_bloques(); ++i) {
        std::cout << (mapa_[i] ? '#' : '.');
        if ((i + 1) % 64 == 0 && i + 1 < total_bloques())
            std::cout << "]\n       [";
    }
    std::cout << "]\n";
}
