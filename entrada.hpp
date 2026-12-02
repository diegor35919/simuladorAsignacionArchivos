#pragma once

#include "asignacion.hpp"

struct Config {
    long      tam_disco_mb = 0;
    int       tam_bloque_kb = 0;
    Mecanismo mecanismo = Mecanismo::Contigua;
    long      tam_min_kb = 0;
    long      tam_max_kb = 0;
};

bool entrada_leer(Config &cfg);

void entrada_imprimir(const Config &cfg, const Disco &d, const Asignador &asig);
