#pragma once

#include "asignacion.hpp"
#include "entrada.hpp"

#include <vector>

enum class MotivoFin { SinEspacio, Fragmentacion, IndiceLleno };

struct Estado {
    std::vector<Archivo> archivos;
    int  creados = 0;
    int  eliminados = 0;
    int  siguiente_id = 1;

    long total_accesos = 0;
    long n_consultas = 0;

    double frag_acumulada = 0.0;
    long   n_muestras_frag = 0;
    double frag_maxima = 0.0;

    int       segundos = 0;
    MotivoFin motivo_fin = MotivoFin::SinEspacio;
};

bool simulacion_correr(Disco &d, const Config &cfg, Asignador &asig,
                       Estado &st);
