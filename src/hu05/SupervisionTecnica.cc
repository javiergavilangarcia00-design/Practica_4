#include "SupervisionTecnica.h"

namespace hu05 {
bool admiteSupervision(const Equipo& eq) {
    return eq.getDatos().requiereSupervision;
}
}  // namespace hu05
