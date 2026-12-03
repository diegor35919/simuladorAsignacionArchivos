#include "simulacion.hpp"

#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>
#include <thread>

namespace {

// un tick del reloj de la simulacion
const auto TICK = std::chrono::seconds(1);

void tiempo(int t)
{
    std::cout << "[" << std::setw(4) << t << "s] ";
}

void agregar_archivo(const Disco &d, Estado &st, const Archivo &a)
{
    st.archivos.push_back(a);
    st.creados++;

    tiempo(st.segundos);
    std::cout << "Creado archivo #" << a.id << " (" << a.tam_bytes / 1024
              << " KB, " << a.bloques.size() << " bloques";
    if (a.bloque_indice != -1)
        std::cout << " + indice en bloque " << a.bloque_indice;
    std::cout << ") | libres: " << d.bloques_libres() << "\n";
}

void eliminar_archivo(Disco &d, Asignador &asig, Estado &st, std::mt19937 &rng)
{
    tiempo(st.segundos);
    if (st.archivos.empty()) {
        std::cout << "Eliminar: no hay archivos en el disco\n";
        return;
    }

    std::uniform_int_distribution<size_t> elegir(0, st.archivos.size() - 1);
    size_t i = elegir(rng);
    Archivo &a = st.archivos[i];
    int id = a.id;
    size_t n = a.bloques.size() + (a.bloque_indice != -1 ? 1 : 0);

    asig.eliminar(d, a);

    // se cambia por el ultimo y se saca, el orden no importa
    st.archivos[i] = st.archivos.back();
    st.archivos.pop_back();
    st.eliminados++;

    std::cout << "Eliminado archivo #" << id << " (se liberan " << n
              << " bloques) | libres: " << d.bloques_libres() << "\n";
}

void acceder_archivo(const Disco &d, const Asignador &asig, Estado &st,
                     std::mt19937 &rng)
{
    tiempo(st.segundos);
    if (st.archivos.empty()) {
        std::cout << "Acceso: no hay archivos en el disco\n";
        return;
    }

    std::uniform_int_distribution<size_t> elegir(0, st.archivos.size() - 1);
    const Archivo &a = st.archivos[elegir(rng)];
    std::uniform_int_distribution<long> posicion(0, a.tam_bytes - 1);
    long pos = posicion(rng);

    Acceso acc = asig.acceder(d, a, pos);
    if (acc.accesos < 0) {
        std::cout << "Acceso: no se pudo acceder al archivo #" << a.id << "\n";
        return;
    }

    st.total_accesos += acc.accesos;
    st.n_consultas++;

    std::cout << "Acceso al archivo #" << a.id << ", posicion logica " << pos
              << " -> bloque fisico " << acc.bloque_fisico << ", offset "
              << acc.offset << " | accesos necesarios: " << acc.accesos
              << "\n";
}

}

bool simulacion_correr(Disco &d, const Config &cfg, Asignador &asig,
                       Estado &st)
{
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<long> tam_azar(cfg.tam_min_kb * 1024,
                                                 cfg.tam_max_kb * 1024);

    std::cout << "=== Inicio de la simulacion ===\n";

    while (true) {
        std::this_thread::sleep_for(TICK);
        st.segundos++;
        int t = st.segundos;

        // cada 2 segundos se crea un archivo
        if (t % 2 == 0) {
            Archivo a;
            a.id = st.siguiente_id++;
            long tam = tam_azar(rng);

            ResultadoAsig r = asig.crear(d, a, tam);
            if (r != ResultadoAsig::Ok) {
                tiempo(t);
                std::cout << "No se pudo crear el archivo #" << a.id << "\n";
                return true;
            }
            agregar_archivo(d, st, a);
        }

        // desde el segundo 30, cada 5 segundos: eliminar y acceder
        if (t >= 30 && t % 5 == 0) {
            eliminar_archivo(d, asig, st, rng);
            acceder_archivo(d, asig, st, rng);
        }
    }
}