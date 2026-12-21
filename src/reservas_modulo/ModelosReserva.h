#ifndef MODELOSRESERVA_H
#define MODELOSRESERVA_H

#include <string>
#include <utility>

namespace cict {

enum class EstadoCuenta {
    Pendiente,
    Aprobado,
    Denegado
};

inline std::string estadoCuentaToString(EstadoCuenta e) {
    switch (e) {
        case EstadoCuenta::Pendiente: return "Pendiente";
        case EstadoCuenta::Aprobado:  return "Aprobado";
        case EstadoCuenta::Denegado:  return "Denegado";
    }
    return "Desconocido";
}

struct Usuario {
    int id = 0;
    std::string nombre;
    std::string correo;
    std::string afiliacion;
    EstadoCuenta estadoCuenta = EstadoCuenta::Pendiente;

    virtual ~Usuario() = default;
    virtual std::string tipo() const = 0;
    virtual int prioridad() const { return 0; }
};

struct InvestigadorUCO : Usuario {
    InvestigadorUCO(int i, std::string n, std::string a,
                    EstadoCuenta estado = EstadoCuenta::Aprobado,
                    std::string mail = "") {
        id = i;
        nombre = std::move(n);
        afiliacion = std::move(a);
        estadoCuenta = estado;
        correo = std::move(mail);
    }
    std::string tipo() const override { return "UCO"; }
    int prioridad() const override { return 2; }
};

struct InvestigadorExterno : Usuario {
    InvestigadorExterno(int i, std::string n, std::string a,
                        EstadoCuenta estado = EstadoCuenta::Aprobado,
                        std::string mail = "") {
        id = i;
        nombre = std::move(n);
        afiliacion = std::move(a);
        estadoCuenta = estado;
        correo = std::move(mail);
    }
    std::string tipo() const override { return "Externo"; }
    int prioridad() const override { return 1; }
};

struct SesionUso {
    float inicioReal = 0.0f;
    float finReal = 0.0f;
    bool finalizada = false;

    SesionUso() = default;
    SesionUso(float ini, float fin, bool finOk)
        : inicioReal(ini), finReal(fin), finalizada(finOk) {}

    float horasReales() const { return finalizada ? (finReal - inicioReal) : 0.0f; }
};

struct Reserva {
    int id = 0;
    int idUsuario = 0;
    int idEquipo = 0;
    std::string fecha;
    float horaInicio = 0.0f;
    float horaFin = 0.0f;
    bool activa = true;
    bool solicitaTecnico = false;
    SesionUso sesion;

    Reserva() = default;
    Reserva(int i, int u, int eq, std::string fec, float ini, float fin,
            bool act = true, SesionUso ses = SesionUso(), bool solTec = false)
        : id(i), idUsuario(u), idEquipo(eq), fecha(std::move(fec)),
          horaInicio(ini), horaFin(fin), activa(act), solicitaTecnico(solTec), sesion(ses) {}

    static bool esFechaValida(const std::string& fecha) {
        return fecha.size() == 10 && fecha[4] == '-' && fecha[7] == '-';
    }

    bool solapa(int eq, const std::string& fec, float ini, float fin) const {
        return activa && idEquipo == eq && fecha == fec && (horaInicio < fin && ini < horaFin);
    }
};

}  // namespace cict

#endif
