#include "estadisticas.hpp"

#include <iomanip>
#include <iostream>

namespace {

const int MAX_BLOQUES_MAPA = 4096;

const char *texto_motivo(MotivoFin m)
{
    switch (m) {
    case MotivoFin::SinEspacio:    return "no hay espacio suficiente en el disco";
    case MotivoFin::Fragmentacion: return "la fragmentacion externa impide la asignacion contigua";
    case MotivoFin::IndiceLleno:   return "el archivo no cabe en un solo bloque indice";
    }
    return "";
}

}

void estadisticas_informe(const Disco &d, const Asignador &asig,
                          const Estado &st)
{
    int total = d.total_bloques();
    int libres = d.bloques_libres();
    int ocupados = total - libres;

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\n=== Estadisticas finales ===\n";
    std::cout << "  Mecanismo                 : " << asig.nombre() << "\n";
    std::cout << "  Duracion                  : " << st.segundos << " s\n";
    std::cout << "  Motivo de termino         : " << texto_motivo(st.motivo_fin) << "\n";

    std::cout << "\n  -- Archivos --\n";
    std::cout << "  Creados                   : " << st.creados << "\n";
    std::cout << "  Eliminados                : " << st.eliminados << "\n";
    std::cout << "  En disco al terminar      : " << st.archivos.size() << "\n";

    std::cout << "\n  -- Utilizacion del disco --\n";
    std::cout << "  Bloques ocupados          : " << ocupados << " de " << total
              << " (" << d.utilizacion() * 100 << " %)\n";
    std::cout << "  Bloques libres            : " << libres << "\n";

    std::cout << "\n  -- Fragmentacion externa --\n";
    std::cout << "  Al terminar               : " << d.frag_externa() << "\n";
    if (st.n_muestras_frag > 0)
        std::cout << "  Promedio en el tiempo     : "
                  << st.frag_acumulada / st.n_muestras_frag << "\n";
    std::cout << "  Maxima registrada         : " << st.frag_maxima << "\n";
    std::cout << "  Huecos libres             : " << d.contar_huecos() << "\n";
    std::cout << "  Mayor hueco contiguo      : " << d.mayor_hueco() << " bloques\n";

    std::cout << "\n  -- Accesos --\n";
    if (st.n_consultas == 0) {
        std::cout << "  No hubo accesos (la simulacion termino antes del segundo 30)\n";
    } else {
        std::cout << "  Accesos simulados         : " << st.n_consultas << "\n";
        std::cout << "  Total de accesos a bloques: " << st.total_accesos << "\n";
        std::cout << "  Promedio de accesos       : "
                  << static_cast<double>(st.total_accesos) / st.n_consultas << "\n";
    }

    if (total <= MAX_BLOQUES_MAPA) {
        std::cout << "\n  Mapa final del disco (# = ocupado, . = libre):\n";
        d.imprimir_mapa();
    } else {
        std::cout << "\n  Mapa final omitido: el disco tiene " << total
                  << " bloques y el mapa solo se muestra hasta "
                  << MAX_BLOQUES_MAPA << ".\n";
    }
}