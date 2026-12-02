#include "asignacion.hpp"

namespace {
class Indexada : public Asignador {
public:
    std::string nombre() const override { return "indexada"; }

    static int max_punteros(const Disco &d)
    {
        return d.tam_bloque() / TAM_PUNTERO;
    }

    int bloques_necesarios(const Disco &d, long tam_bytes) const override
    {
        if (tam_bytes <= 0)
            return 0;
        return static_cast<int>(div_techo(tam_bytes, d.tam_bloque()));
    }

    ResultadoAsig crear([[maybe_unused]] Disco &d,
                        [[maybe_unused]] Archivo &a,
                        [[maybe_unused]] long tam_bytes) override
    {
        return ResultadoAsig::SinEspacio;
    }

    void eliminar([[maybe_unused]] Disco &d,
                  [[maybe_unused]] Archivo &a) override
    {
    }

    Acceso acceder([[maybe_unused]] const Disco &d,
                   [[maybe_unused]] const Archivo &a,
                   [[maybe_unused]] long pos_logica) const override
    {
        return {};
    }
};
}

std::unique_ptr<Asignador> nueva_indexada()
{
    return std::make_unique<Indexada>();
}
