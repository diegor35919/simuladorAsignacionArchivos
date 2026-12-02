#include "asignacion.hpp"

std::unique_ptr<Asignador> crear_asignador(Mecanismo m)
{
    switch (m) {
    case Mecanismo::Contigua: return nueva_contigua();
    case Mecanismo::Enlazada: return nueva_enlazada();
    case Mecanismo::Indexada: return nueva_indexada();
    }
    return nullptr;
}
