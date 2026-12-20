#ifndef TEXTO_H
#define TEXTO_H

#include <algorithm>
#include <cctype>
#include <string>

namespace texto {

// Elimina los espacios en blanco del inicio y del final.
inline std::string recortar(const std::string& valor) {
    const auto noEspacio = [](char c) {
        return std::isspace(static_cast<unsigned char>(c)) == 0;
    };
    const auto inicio = std::find_if(valor.begin(), valor.end(), noEspacio);
    const auto fin = std::find_if(valor.rbegin(),
                                  std::string::const_reverse_iterator(inicio),
                                  noEspacio).base();
    return std::string(inicio, fin);
}

}  // namespace texto

#endif
