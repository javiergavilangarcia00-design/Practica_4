#ifndef SERVICIOREGISTRO_H
#define SERVICIOREGISTRO_H

#include <string>

#include "GestorUsuarios.h"

// Datos del formulario de registro de un investigador (HU-01).
struct SolicitudRegistro {
    std::string nombre;
    std::string dniPasaporte;
    std::string correo;
    std::string afiliacion;
    std::string contrasena;
    std::string empresa;  // Opcional: si se indica, se considera investigador externo
};

enum class ResultadoRegistro {
    Exito,
    DatosIncompletos,
    CorreoInvalido,
    CorreoNoInstitucional,
    CorreoDuplicado
};

inline std::string resultadoRegistroToString(ResultadoRegistro resultado) {
    switch (resultado) {
        case ResultadoRegistro::Exito:
            return "Registro completado. Tu cuenta queda pendiente de validacion.";
        case ResultadoRegistro::DatosIncompletos:
            return "Todos los campos obligatorios deben estar rellenos.";
        case ResultadoRegistro::CorreoInvalido:
            return "El formato del correo no es valido.";
        case ResultadoRegistro::CorreoNoInstitucional:
            return "Debes usar un correo institucional o de empresa (no se admiten correos personales).";
        case ResultadoRegistro::CorreoDuplicado:
            return "Ya existe una cuenta registrada con ese correo.";
    }
    return "Error desconocido.";
}

// HU-01: registro de investigadores. Valida el formulario y da de alta al
// usuario en estado Pendiente (sin acceso hasta que un administrador lo apruebe).
class ServicioRegistro {
private:
    GestorUsuarios& gestor_;

public:
    explicit ServicioRegistro(GestorUsuarios& gestor) : gestor_(gestor) {}

    // Si el registro tiene exito y idAsignado no es nulo, recibe el nuevo ID.
    ResultadoRegistro registrarInvestigador(const SolicitudRegistro& solicitud,
                                            int* idAsignado = nullptr);
};

#endif
