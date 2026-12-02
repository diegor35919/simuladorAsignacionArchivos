#include "asignacion.hpp"

namespace {
class Enlazada : public Asignador {
public:
    std::string nombre() const override { return "enlazada"; }

    static int utiles(const Disco &d) { return d.tam_bloque() - TAM_PUNTERO; }

    int bloques_necesarios(const Disco &d, long tam_bytes) const override
    {
        if (tam_bytes <= 0 || utiles(d) <= 0)
            return 0;
        return static_cast<int>(div_techo(tam_bytes, utiles(d)));
    }

    ResultadoAsig crear(Disco &d, Archivo &a, long tam_bytes) override
    {
        const int n = bloques_necesarios(d, tam_bytes);
        if (n <= 0 || n > d.bloques_libres())
            return ResultadoAsig::SinEspacio;

        a.bloques.clear();
        a.bloques.reserve(static_cast<size_t>(n));
        int cursor = 0;
        for (int i = 0; i < n; ++i) {
            const int b = d.buscar_libre(cursor);
            d.reservar(b);
            a.bloques.push_back(b);
            cursor = b + 1;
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
        const long i = pos_logica / utiles(d);
        return { a.bloques[static_cast<size_t>(i)],
                 static_cast<int>(pos_logica % utiles(d)),
                 static_cast<int>(i) + 1 };
    }
};
}

std::unique_ptr<Asignador> nueva_enlazada()
{
    return std::make_unique<Enlazada>();
}
