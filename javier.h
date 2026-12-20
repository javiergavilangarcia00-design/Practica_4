#ifndef JAVIER_H
#define JAVIER_H

#include <iostream>
#include <string>
#include <vector>

// Jerarquía básica de usuarios (UML)
struct Usuario {
    int id;
    std::string nombre;
    std::string afiliacion;

    Usuario(int i, std::string n, std::string a) : id(i), nombre(n), afiliacion(a) {}
    virtual ~Usuario() {}
    virtual std::string tipo() const = 0;
    virtual int prioridad() const { return 0; }
};

struct InvestigadorUCO : public Usuario {
    InvestigadorUCO(int i, std::string n, std::string a) : Usuario(i, n, a) {}
    virtual std::string tipo() const { return "UCO"; }
    virtual int prioridad() const { return 2; } // Prioridad alta (RF-04)
};

struct InvestigadorExterno : public Usuario {
    InvestigadorExterno(int i, std::string n, std::string a) : Usuario(i, n, a) {}
    virtual std::string tipo() const { return "Externo"; }
    virtual int prioridad() const { return 1; } // Prioridad estándar
};

struct Equipo {
    int id;
    std::string nombre;
    std::string ubicacion;
    bool disponible;
    float costeHora;

    Equipo(int i, std::string n, std::string u, bool disp, float coste)
        : id(i), nombre(n), ubicacion(u), disponible(disp), costeHora(coste) {}
};

// HU-09: 
struct SesionUso {
    float inicioReal;
    float finReal;
    bool finalizada;

    SesionUso() : inicioReal(0.0f), finReal(0.0f), finalizada(false) {}
    SesionUso(float ini, float fin, bool finOk)
        : inicioReal(ini), finReal(fin), finalizada(finOk) {}

    float horasReales() const { return finalizada ? (finReal - inicioReal) : 0.0f; }
};

struct Reserva {
    int id;
    int idUsuario;
    int idEquipo;
    std::string fecha;
    float horaInicio;
    float horaFin;
    bool activa;
    SesionUso sesion;

    Reserva(int i, int u, int eq, std::string fec, float ini, float fin,
            bool act = true, SesionUso ses = SesionUso())
        : id(i), idUsuario(u), idEquipo(eq), fecha(fec),
          horaInicio(ini), horaFin(fin), activa(act), sesion(ses) {}

    bool solapa(int eq, const std::string& fec, float ini, float fin) const {
        return activa && idEquipo == eq && fecha == fec && (horaInicio < fin && ini < horaFin);
    }
};

// Funciones de tus 4 Historias de Usuario
void consultarCatalogo(const std::vector<Equipo>& equipos, const std::vector<Reserva>& reservas);
void reservarEquipo(Usuario* inv, const std::vector<Equipo>& equipos,
                    std::vector<Reserva>& reservas, const std::vector<Usuario*>& usuarios);
void registrarUsoReal(std::vector<Reserva>& reservas);
void generarInformeCSV(const std::vector<Reserva>& reservas, const std::vector<Equipo>& equipos,
                       const std::vector<Usuario*>& usuarios);

#endif