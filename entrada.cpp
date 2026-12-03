#include "entrada.hpp"

#include <cctype>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {

constexpr long MAX_DISCO_MB = 1024L * 1024L;
constexpr long MIN_BLOQUES  = 8;
constexpr long MAX_BLOQUES  = 20000000L;

using Validador = std::function<std::string(long)>;

std::string recortar(const std::string &s)
{
    const auto ini = s.find_first_not_of(" \t\r\n");
    if (ini == std::string::npos)
        return "";
    const auto fin = s.find_last_not_of(" \t\r\n");
    return s.substr(ini, fin - ini + 1);
}

bool leer_linea(const std::string &pregunta, std::string &linea)
{
    std::cout << pregunta << std::flush;
    if (!std::getline(std::cin, linea))
        return false;
    linea = recortar(linea);
    return true;
}

bool a_entero(const std::string &s, long &valor)
{
    if (s.empty())
        return false;
    try {
        size_t pos = 0;
        valor = std::stol(s, &pos);
        return pos == s.size();
    } catch (const std::exception &) {
        return false;
    }
}

bool fin_de_entrada()
{
    std::cerr << "\nError: la entrada termino antes de completar la "
                 "configuracion.\n";
    return false;
}

bool pedir_entero(const std::string &pregunta, long &valor,
                  const Validador &validar)
{
    std::string linea;
    while (leer_linea(pregunta, linea)) {
        if (!a_entero(linea, valor)) {
            std::cout << "  Rechazado: \"" << linea
                      << "\" no es un numero entero valido.\n";
            continue;
        }
        const std::string motivo = validar(valor);
        if (motivo.empty())
            return true;
        std::cout << "  Rechazado: " << motivo << "\n";
    }
    return fin_de_entrada();
}

bool es_potencia_de_2(long v)
{
    return v > 0 && (v & (v - 1)) == 0;
}

bool a_mecanismo(std::string s, Mecanismo &m)
{
    for (char &c : s)
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    if (s == "0" || s == "contigua")
        m = Mecanismo::Contigua;
    else if (s == "1" || s == "enlazada")
        m = Mecanismo::Enlazada;
    else if (s == "2" || s == "indexada")
        m = Mecanismo::Indexada;
    else
        return false;
    return true;
}

bool pedir_mecanismo(Mecanismo &m)
{
    std::string linea;
    while (leer_linea("Mecanismo de asignacion "
                      "(0 = contigua, 1 = enlazada, 2 = indexada): ",
                      linea)) {
        if (a_mecanismo(linea, m))
            return true;
        std::cout << "  Rechazado: \"" << linea
                  << "\" no es un mecanismo valido. Use 0, 1, 2 o el "
                     "nombre (contigua, enlazada, indexada).\n";
    }
    return fin_de_entrada();
}

}

bool entrada_leer(Config &cfg)
{
    std::cout << "=== Simulador de asignacion de archivos ===\n\n";

    long disco_mb = 0;
    if (!pedir_entero("Tamano del disco (MB): ", disco_mb, [](long v) {
            if (v <= 0)
                return std::string("el tamano del disco debe ser mayor que 0 MB.");
            if (v > MAX_DISCO_MB)
                return "el tamano maximo permitido es " +
                       std::to_string(MAX_DISCO_MB) + " MB.";
            return std::string();
        }))
        return false;
    const long disco_kb = disco_mb * 1024L;

    long bloque_kb = 0;
    if (!pedir_entero("Tamano de bloque (KB): ", bloque_kb, [&](long v) {
            if (v <= 0)
                return std::string("el tamano de bloque debe ser mayor que 0 KB.");
            if (!es_potencia_de_2(v))
                return std::string("el tamano de bloque debe ser potencia de 2 "
                                   "(1, 2, 4, 8, 16, ...).");
            if (v >= disco_kb)
                return "el bloque debe ser menor que el disco (" +
                       std::to_string(disco_kb) + " KB).";
            const long n = disco_kb / v;
            if (n < MIN_BLOQUES)
                return "el disco quedaria con solo " + std::to_string(n) +
                       " bloques; se necesitan al menos " +
                       std::to_string(MIN_BLOQUES) + ".";
            if (n > MAX_BLOQUES)
                return "el disco quedaria con " + std::to_string(n) +
                       " bloques; el maximo es " + std::to_string(MAX_BLOQUES) +
                       ". Use un bloque mas grande.";
            return std::string();
        }))
        return false;

    Mecanismo mecanismo = Mecanismo::Contigua;
    if (!pedir_mecanismo(mecanismo))
        return false;

    const long limite_indice_kb = (bloque_kb * 1024L / TAM_PUNTERO) * bloque_kb;
    const bool limita_indice = mecanismo == Mecanismo::Indexada &&
                               limite_indice_kb < disco_kb;
    const long limite_kb = limita_indice ? limite_indice_kb : disco_kb;
    auto fuera_de_limite = [&](const std::string &cual) {
        if (limita_indice)
            return "el tamano " + cual + " no puede superar " +
                   std::to_string(limite_kb) +
                   " KB, que es lo maximo que cabe en un bloque indice de " +
                   std::to_string(bloque_kb) + " KB.";
        return "el tamano " + cual + " no puede superar el disco (" +
               std::to_string(disco_kb) + " KB).";
    };

    long min_kb = 0;
    if (!pedir_entero("Tamano minimo de archivo (KB): ", min_kb, [&](long v) {
            if (v <= 0)
                return std::string("el tamano minimo debe ser mayor que 0 KB.");
            if (v > limite_kb)
                return fuera_de_limite("minimo");
            return std::string();
        }))
        return false;

    long max_kb = 0;
    if (!pedir_entero("Tamano maximo de archivo (KB): ", max_kb, [&](long v) {
            if (v < min_kb)
                return "el tamano maximo debe ser mayor o igual al minimo (" +
                       std::to_string(min_kb) + " KB).";
            if (v > limite_kb)
                return fuera_de_limite("maximo");
            return std::string();
        }))
        return false;

    cfg.tam_disco_mb  = disco_mb;
    cfg.tam_bloque_kb = static_cast<int>(bloque_kb);
    cfg.mecanismo     = mecanismo;
    cfg.tam_min_kb    = min_kb;
    cfg.tam_max_kb    = max_kb;
    return true;
}

void entrada_imprimir(const Config &cfg, const Disco &d, const Asignador &asig)
{
    std::cout << "\n=== Configuracion ===\n"
              << "  Mecanismo          : " << asig.nombre() << "\n"
              << "  Disco              : " << cfg.tam_disco_mb << " MB\n"
              << "  Bloque             : " << cfg.tam_bloque_kb << " KB ("
              << d.tam_bloque() << " bytes)\n"
              << "  Total de bloques   : " << d.total_bloques() << "\n"
              << "  Rango de archivos  : " << cfg.tam_min_kb << " KB - "
              << cfg.tam_max_kb << " KB\n\n";
}
