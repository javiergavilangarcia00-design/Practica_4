#ifndef VALIDADORCORREO_H
#define VALIDADORCORREO_H

#include <string>

// Utilidades de validacion de correos para el registro (HU-01).
class ValidadorCorreo {
public:
    // Elimina espacios al inicio/final y pasa el correo a minusculas.
    static std::string normalizar(const std::string& correo);

    // Comprueba la estructura local@dominio.tld (sin espacios, sin puntos
    // consecutivos, etiquetas de dominio validas y TLD de al menos 2 letras).
    static bool tieneFormatoValido(const std::string& correo);

    // Devuelve true si el dominio es de un proveedor de correo personal
    // (gmail, hotmail...), es decir, no es institucional ni de empresa.
    static bool esDominioPersonal(const std::string& correo);

    // Formato valido y dominio no personal.
    static bool esInstitucionalOCorporativo(const std::string& correo);
};

#endif
