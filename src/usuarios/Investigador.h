#ifndef INVESTIGADOR_H
#define INVESTIGADOR_H

#include <string>
#include <utility>
#include "Usuario.h"

enum class TipoInvestigador {
    UCO,
    Externo
};

inline std::string tipoInvestigadorToString(TipoInvestigador tipo) {
    switch (tipo) {
        case TipoInvestigador::UCO:     return "UCO";
        case TipoInvestigador::Externo: return "Externo";
    }
    return "Desconocido";
}

class Investigador : public Usuario {
private:
    TipoInvestigador tipo_;
    std::string empresa_; // Solo se rellena si tipo_ == Externo

public:
    Investigador(int idUsuario,
                 std::string nombre,
                 std::string dniPasaporte,
                 std::string correoInstitucional,
                 std::string afiliacion,
                 std::string contrasena,
                 TipoInvestigador tipo = TipoInvestigador::UCO,
                 std::string empresa = "",
                 EstadoCuenta estado = EstadoCuenta::Pendiente)
        : Usuario(idUsuario, std::move(nombre), std::move(dniPasaporte),
                  std::move(correoInstitucional), std::move(afiliacion),
                  std::move(contrasena), estado),
          tipo_(tipo),
          empresa_(std::move(empresa)) {}

    TipoInvestigador getTipo() const { return tipo_; }
    void setTipo(TipoInvestigador nuevoTipo) { tipo_ = nuevoTipo; }

    const std::string& getEmpresa() const { return empresa_; }
    void setEmpresa(std::string empresa) { empresa_ = std::move(empresa); }

    // Prioridad numérica mayor = mayor preferencia (UCO > Externo).
    int obtenerPrioridad() const {
        return (tipo_ == TipoInvestigador::UCO) ? 2 : 1;
    }

    std::string getRol() const override {
        return (tipo_ == TipoInvestigador::UCO) ? "Investigador UCO"
                                                : "Investigador Externo";
    }

    // Pendientes para Sprints 2-3 (cuando existan Equipo, Reserva e Incidencia):
    // consultarCatalogo(), reservarEquipo(), modificarReserva(),
    // cancelarReserva(), abrirIncidencia().
};

#endif