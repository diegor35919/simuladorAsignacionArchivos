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
    }
}