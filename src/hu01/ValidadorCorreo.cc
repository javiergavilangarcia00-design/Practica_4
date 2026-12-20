#include "ValidadorCorreo.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cstddef>
#include <string_view>

namespace {

constexpr std::size_t kMaxLongitudCorreo = 254;
constexpr std::size_t kMaxLongitudLocal = 64;
constexpr std::size_t kMaxLongitudEtiqueta = 63;

constexpr std::array<std::string_view, 14> kDominiosPersonales = {
    "gmail.com",   "googlemail.com", "hotmail.com", "hotmail.es",
    "outlook.com", "outlook.es",     "live.com",    "msn.com",
    "yahoo.com",   "yahoo.es",       "icloud.com",  "protonmail.com",
    "proton.me",   "aol.com"};

bool esAlfanumerico(char c) {
    return std::isalnum(static_cast<unsigned char>(c)) != 0;
}

bool parteLocalValida(std::string_view local) {
    if (local.empty() || local.size() > kMaxLongitudLocal) {
        return false;
    }
    if (local.front() == '.' || local.back() == '.') {
        return false;
    }
    for (std::size_t i = 0; i < local.size(); ++i) {
        const char c = local[i];
        const bool permitido = esAlfanumerico(c) || c == '.' || c == '_' ||
                               c == '%' || c == '+' || c == '-';
        if (!permitido) {
            return false;
        }
        if (c == '.' && i + 1 < local.size() && local[i + 1] == '.') {
            return false;
        }
    }
    return true;
}

bool etiquetaDominioValida(std::string_view etiqueta) {
    if (etiqueta.empty() || etiqueta.size() > kMaxLongitudEtiqueta) {
        return false;
    }
    if (!esAlfanumerico(etiqueta.front()) || !esAlfanumerico(etiqueta.back())) {
        return false;
    }
    return std::all_of(etiqueta.begin(), etiqueta.end(), [](char c) {
        return esAlfanumerico(c) || c == '-';
    });
}

bool dominioValido(std::string_view dominio) {
    if (dominio.empty()) {
        return false;
    }

    std::size_t inicio = 0;
    std::size_t etiquetas = 0;
    std::string_view ultima;
    while (inicio <= dominio.size()) {
        std::size_t fin = dominio.find('.', inicio);
        if (fin == std::string_view::npos) {
            fin = dominio.size();
        }
        ultima = dominio.substr(inicio, fin - inicio);
        if (!etiquetaDominioValida(ultima)) {
            return false;
        }
        ++etiquetas;
        inicio = fin + 1;
    }

    const bool tldSoloLetras =
        std::all_of(ultima.begin(), ultima.end(), [](char c) {
            return std::isalpha(static_cast<unsigned char>(c)) != 0;
        });
    return etiquetas >= 2 && ultima.size() >= 2 && tldSoloLetras;
}

}  // namespace

std::string ValidadorCorreo::normalizar(const std::string& correo) {
    const auto inicio = std::find_if_not(correo.begin(), correo.end(), [](char c) {
        return std::isspace(static_cast<unsigned char>(c)) != 0;
    });
    const auto fin = std::find_if_not(correo.rbegin(),
                                      std::string::const_reverse_iterator(inicio),
                                      [](char c) {
                                          return std::isspace(static_cast<unsigned char>(c)) != 0;
                                      }).base();

    std::string resultado(inicio, fin);
    std::transform(resultado.begin(), resultado.end(), resultado.begin(), [](char c) {
        return static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    });
    return resultado;
}

bool ValidadorCorreo::tieneFormatoValido(const std::string& correo) {
    if (correo.empty() || correo.size() > kMaxLongitudCorreo) {
        return false;
    }

    const std::size_t arroba = correo.find('@');
    if (arroba == std::string::npos || arroba != correo.rfind('@')) {
        return false;
    }

    const std::string_view vista(correo);
    return parteLocalValida(vista.substr(0, arroba)) &&
           dominioValido(vista.substr(arroba + 1));
}

bool ValidadorCorreo::esDominioPersonal(const std::string& correo) {
    const std::size_t arroba = correo.rfind('@');
    if (arroba == std::string::npos) {
        return false;
    }

    const std::string dominio = normalizar(correo.substr(arroba + 1));
    return std::find(kDominiosPersonales.begin(), kDominiosPersonales.end(),
                     std::string_view(dominio)) != kDominiosPersonales.end();
}

bool ValidadorCorreo::esInstitucionalOCorporativo(const std::string& correo) {
    return tieneFormatoValido(correo) && !esDominioPersonal(correo);
}
