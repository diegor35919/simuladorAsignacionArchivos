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

    ResultadoAsig crear(Disco &d, Archivo &a, long tam_bytes) override
    {
        const int n = bloques_necesarios(d, tam_bytes);
        if (n <= 0)
            return ResultadoAsig::SinEspacio;
        if (n > max_punteros(d))
            return ResultadoAsig::IndiceLleno;
        if (n + 1 > d.bloques_libres())
            return ResultadoAsig::SinEspacio;

        const int indice = d.buscar_libre(0);
        d.reservar(indice);
        a.bloque_indice = indice;

        a.bloques.clear();
        a.bloques.reserve(static_cast<size_t>(n));
        int cursor = indice + 1;
        for (int i = 0; i < n; ++i) {
            const int b = d.buscar_libre(cursor);
            d.reservar(b);
            a.bloques.push_back(b);
            cursor = b + 1;
        }
        a.tam_bytes = tam_bytes;
        return ResultadoAsig::Ok;
    }

    void eliminar(Disco &d, Archivo &a) override
    {
        for (int b : a.bloques)
            d.liberar(b);
        a.bloques.clear();
        if (a.bloque_indice != -1)
            d.liberar(a.bloque_indice);
        a.bloque_indice = -1;
    }

    Acceso acceder(const Disco &d, const Archivo &a,
                   long pos_logica) const override
    {
        if (pos_logica < 0 || pos_logica >= a.tam_bytes || a.bloques.empty())
            return {};
        const long i = pos_logica / d.tam_bloque();
        return { a.bloques[static_cast<size_t>(i)],
                 static_cast<int>(pos_logica % d.tam_bloque()),
                 2 };
    }
};
}

std::unique_ptr<Asignador> nueva_indexada()
{
    return std::make_unique<Indexada>();
}
