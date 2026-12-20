#include "Reserva.h"
#include <cctype>
#include <cstddef>
#include <utility>

namespace {

bool esBisiesto(int anio) {
    return (anio % 4 == 0 && anio % 100 != 0) || (anio % 400 == 0);
}

int diasEnMes(int anio, int mes) {
    static const int dias[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (mes == 2 && esBisiesto(anio)) {
        return 29;
    }
    return dias[mes - 1];
}

// Conversión exacta de fecha civil a días absolutos (sin problemas de DST ni zona horaria).
long long diasDesdeEpoca(int y, int m, int d) {
    y -= (m <= 2) ? 1 : 0;
    const long long era = (y >= 0 ? y : y - 399) / 400;
    const long long yoe = static_cast<long long>(y) - era * 400;
    const long long mp = m + (m > 2 ? -3 : 9);
    const long long doy = (153 * mp + 2) / 5 + d - 1;
    const long long doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

bool parsearFecha(const std::string& fecha, int& anio, int& mes, int& dia) {
    if (fecha.size() != 10 || fecha[4] != '-' || fecha[7] != '-') {
        return false;
    }
    for (std::size_t i = 0; i < fecha.size(); ++i) {
        if (i == 4 || i == 7) {
            continue;
        }
        if (!std::isdigit(static_cast<unsigned char>(fecha[i]))) {
            return false;
        }
    }
    anio = std::stoi(fecha.substr(0, 4));
    mes = std::stoi(fecha.substr(5, 2));
    dia = std::stoi(fecha.substr(8, 2));
    if (anio < 2000 || anio > 2100 || mes < 1 || mes > 12) {
        return false;
    }
    return dia >= 1 && dia <= diasEnMes(anio, mes);
}

bool fechaHoraAHoras(const std::string& fecha, int hora, long long& totalHoras) {
    int anio = 0;
    int mes = 0;
    int dia = 0;
    if (!parsearFecha(fecha, anio, mes, dia) || hora < 0 || hora > 23) {
        return false;
    }
    totalHoras = diasDesdeEpoca(anio, mes, dia) * 24LL + hora;
    return true;
}

}  // namespace

Reserva::Reserva(int idReserva,
                 int idUsuario,
                 int idEquipo,
                 std::string fecha,
                 int horaInicio,
                 int horaFin,
                 bool solicitaTecnico,
                 EstadoReserva estado)
    : idReserva_(idReserva),
      idUsuario_(idUsuario),
      idEquipo_(idEquipo),
      fecha_(std::move(fecha)),
      horaInicio_(horaInicio),
      horaFin_(horaFin),
      solicitaTecnico_(solicitaTecnico),
      estado_(estado) {}

int Reserva::getIdReserva() const { return idReserva_; }
int Reserva::getIdUsuario() const { return idUsuario_; }
int Reserva::getIdEquipo() const { return idEquipo_; }
const std::string& Reserva::getFecha() const { return fecha_; }
int Reserva::getHoraInicio() const { return horaInicio_; }
int Reserva::getHoraFin() const { return horaFin_; }
bool Reserva::getSolicitaTecnico() const { return solicitaTecnico_; }
EstadoReserva Reserva::getEstado() const { return estado_; }

bool Reserva::esFechaValida(const std::string& fecha) {
    int anio = 0;
    int mes = 0;
    int dia = 0;
    return parsearFecha(fecha, anio, mes, dia);
}

bool Reserva::esFranjaValida(int horaInicio, int horaFin) {
    return horaInicio >= 0 && horaInicio < 24 &&
           horaFin > horaInicio && horaFin <= 24;
}

bool Reserva::calcularHorasEntre(const std::string& fechaDesde,
                                 int horaDesde,
                                 const std::string& fechaHasta,
                                 int horaHasta,
                                 long long& horasDiferencia) {
    long long hDesde = 0;
    long long hHasta = 0;
    if (!fechaHoraAHoras(fechaDesde, horaDesde, hDesde) ||
        !fechaHoraAHoras(fechaHasta, horaHasta, hHasta)) {
        return false;
    }
    horasDiferencia = hHasta - hDesde;
    return true;
}

bool Reserva::haySolapamiento(int idEquipo,
                              const std::string& fecha,
                              int horaInicio,
                              int horaFin) const {
    if (estado_ != EstadoReserva::Activa) {
        return false;
    }
    if (idEquipo_ != idEquipo || fecha_ != fecha) {
        return false;
    }
    if (!esFranjaValida(horaInicio, horaFin)) {
        return false;
    }
    return horaInicio_ < horaFin && horaInicio < horaFin_;
}

bool Reserva::puedeCancelar(const std::string& fechaActual,
                            int horaActual,
                            int horasAntelacion) const {
    if (estado_ != EstadoReserva::Activa || horasAntelacion < 0) {
        return false;
    }
    long long horasRestantes = 0;
    if (!calcularHorasEntre(fechaActual, horaActual, fecha_, horaInicio_, horasRestantes)) {
        return false;
    }
    return horasRestantes >= horasAntelacion;
}

bool Reserva::cancelar(const std::string& fechaActual,
                       int horaActual,
                       int horasAntelacion) {
    if (!puedeCancelar(fechaActual, horaActual, horasAntelacion)) {
        return false;
    }
    estado_ = EstadoReserva::Cancelada;
    return true;
}

bool Reserva::modificar(const std::string& nuevaFecha,
                        int nuevaHoraInicio,
                        int nuevaHoraFin) {
    if (estado_ != EstadoReserva::Activa) {
        return false;
    }
    if (!esFechaValida(nuevaFecha) || !esFranjaValida(nuevaHoraInicio, nuevaHoraFin)) {
        return false;
    }
    fecha_ = nuevaFecha;
    horaInicio_ = nuevaHoraInicio;
    horaFin_ = nuevaHoraFin;
    return true;
}