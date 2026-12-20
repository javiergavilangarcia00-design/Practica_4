#include "ServicioRegistro.h"

#include <memory>
#include <utility>

#include "Investigador.h"
#include "Texto.h"
#include "ValidadorCorreo.h"

ResultadoRegistro ServicioRegistro::registrarInvestigador(const SolicitudRegistro& solicitud,
                                                          int* idAsignado) {
    const std::string nombre = texto::recortar(solicitud.nombre);
    const std::string dni = texto::recortar(solicitud.dniPasaporte);
    const std::string afiliacion = texto::recortar(solicitud.afiliacion);
    const std::string empresa = texto::recortar(solicitud.empresa);
    const std::string correo = ValidadorCorreo::normalizar(solicitud.correo);

    if (nombre.empty() || dni.empty() || afiliacion.empty() ||
        correo.empty() || solicitud.contrasena.empty()) {
        return ResultadoRegistro::DatosIncompletos;
    }
    if (!ValidadorCorreo::tieneFormatoValido(correo)) {
        return ResultadoRegistro::CorreoInvalido;
    }
    if (ValidadorCorreo::esDominioPersonal(correo)) {
        return ResultadoRegistro::CorreoNoInstitucional;
    }
    if (gestor_.correoExiste(correo)) {
        return ResultadoRegistro::CorreoDuplicado;
    }

    // El tipo definitivo (UCO / Externo) lo asigna el administrador al aprobar (HU-12).
    const TipoInvestigador tipoProvisional =
        empresa.empty() ? TipoInvestigador::UCO : TipoInvestigador::Externo;

    const int id = gestor_.generarSiguienteId();
    auto investigador = std::make_unique<Investigador>(
        id, nombre, dni, correo, afiliacion, solicitud.contrasena,
        tipoProvisional, empresa, EstadoCuenta::Pendiente);

    if (!gestor_.agregarUsuario(std::move(investigador))) {
        return ResultadoRegistro::CorreoDuplicado;
    }
    if (idAsignado != nullptr) {
        *idAsignado = id;
    }
    return ResultadoRegistro::Exito;
}
