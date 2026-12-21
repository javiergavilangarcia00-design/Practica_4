#include "ConsultaCatalogo.h"
#include "Texto.h"

namespace hu02 {
std::vector<Equipo*> filtrarEquipos(const CatalogoEquipos& catalogo, const std::string& filtro) {
    std::string f = texto::aMinusculas(texto::recortar(filtro));
    std::vector<Equipo*> out;
    for (Equipo* eq : catalogo.listarTodos()) {
        if (f.empty() || f == "*" ||
            texto::aMinusculas(eq->getDatos().nombre).find(f) != std::string::npos ||
            texto::aMinusculas(eq->getDatos().ubicacion).find(f) != std::string::npos) {
            out.push_back(eq);
        }
    }
    return out;
}
}  // namespace hu02
