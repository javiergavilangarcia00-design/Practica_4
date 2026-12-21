#ifndef HU03_GESTION_RESERVAS_H
#define HU03_GESTION_RESERVAS_H

#include <memory>
#include <string>
#include <vector>
#include "CatalogoEquipos.h"
#include "GestorReservasCompat.h"
#include "ModelosReserva.h"

namespace hu03 {
struct ResultadoReserva {
    int idReserva = -1;
    std::vector<int> desplazadas;
    std::string mensaje;
};

ResultadoReserva reservarEquipo(const cict::Usuario* usuario,
                                const std::vector<std::unique_ptr<cict::Usuario>>& usuarios,
                                const CatalogoEquipos& catalogo,
                                GestorReservas& gestorRes,
                                int& siguienteIdReserva,
                                int idEquipo,
                                const std::string& fecha,
                                float horaInicio,
                                float horaFin,
                                bool solicitaTecnico);
}  // namespace hu03
#endif
