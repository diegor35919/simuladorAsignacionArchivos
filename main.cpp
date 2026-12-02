#include "asignacion.hpp"
#include "disco.hpp"
#include "entrada.hpp"
#include "estadisticas.hpp"
#include "simulacion.hpp"

#include <iostream>

int main()
{
    Config cfg;
    if (!entrada_leer(cfg)) {
        std::cerr << "Error: configuracion invalida.\n";
        return 1;
    }

    Disco disco;
    if (!disco.init(cfg.tam_disco_mb, cfg.tam_bloque_kb)) {
        std::cerr << "Error: no se pudo inicializar el disco.\n";
        return 1;
    }

    auto asig = crear_asignador(cfg.mecanismo);
    if (!asig) {
        std::cerr << "Error: mecanismo de asignacion desconocido.\n";
        return 1;
    }

    entrada_imprimir(cfg, disco, *asig);

    Estado estado;
    if (simulacion_correr(disco, cfg, *asig, estado))
        estadisticas_informe(disco, *asig, estado);

    return 0;
}
