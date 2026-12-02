#pragma once

#include "disco.hpp"

#include <memory>
#include <string>
#include <vector>

enum class ResultadoAsig {
    Ok,
    SinEspacio,
    Fragmentacion,
    IndiceLleno
};

enum class Mecanismo { Contigua = 0, Enlazada = 1, Indexada = 2 };

struct Archivo {
    int              id = 0;
    long             tam_bytes = 0;
    std::vector<int> bloques;
    int              bloque_indice = -1;
};

struct Acceso {
    int bloque_fisico = -1;
    int offset = 0;
    int accesos = -1;
};

class Asignador {
public:
    virtual ~Asignador() = default;

    virtual std::string nombre() const = 0;

    virtual int bloques_necesarios(const Disco &d, long tam_bytes) const = 0;

    virtual ResultadoAsig crear(Disco &d, Archivo &a, long tam_bytes) = 0;

    virtual void eliminar(Disco &d, Archivo &a) = 0;

    virtual Acceso acceder(const Disco &d, const Archivo &a,
                           long pos_logica) const = 0;
};

std::unique_ptr<Asignador> nueva_contigua();
std::unique_ptr<Asignador> nueva_enlazada();
std::unique_ptr<Asignador> nueva_indexada();

std::unique_ptr<Asignador> crear_asignador(Mecanismo m);

constexpr long div_techo(long a, long b) { return (a + b - 1) / b; }
