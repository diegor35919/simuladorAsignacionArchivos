#include "asignacion.hpp"

namespace {
class Contigua : public Asignador {
public:
    std::string nombre() const override { return "contigua"; }

    int bloques_necesarios(const Disco &d, long tam_bytes) const override
    {
        if (tam_bytes <= 0)
            return 0;
        return static_cast<int>(div_techo(tam_bytes, d.tam_bloque()));
    }

    ResultadoAsig crear(Disco &d, Archivo &a, long tam_bytes) override
    {
        const int n = bloques_necesarios(d, tam_bytes);
        if (n <= 0 || n > d.bloques_libres())
            return ResultadoAsig::SinEspacio;

        const int inicio = d.buscar_hueco_contiguo(n);
        if (inicio == -1)
            return ResultadoAsig::Fragmentacion;

        a.bloques.clear();
        a.bloques.reserve(static_cast<size_t>(n));
        for (int i = 0; i < n; ++i) {
            d.reservar(inicio + i);
            a.bloques.push_back(inicio + i);
        }
        a.tam_bytes     = tam_bytes;
        a.bloque_indice = -1;
        return ResultadoAsig::Ok;
    }

    void eliminar(Disco &d, Archivo &a) override
    {
        for (int b : a.bloques)
            d.liberar(b);
        a.bloques.clear();
    }

    Acceso acceder(const Disco &d, const Archivo &a,
                   long pos_logica) const override
    {
        if (pos_logica < 0 || pos_logica >= a.tam_bytes || a.bloques.empty())
            return {};
        const long i = pos_logica / d.tam_bloque();
        return { a.bloques.front() + static_cast<int>(i),
                 static_cast<int>(pos_logica % d.tam_bloque()),
                 1 };
    }
};
}

std::unique_ptr<Asignador> nueva_contigua()
{
    return std::make_unique<Contigua>();
}
