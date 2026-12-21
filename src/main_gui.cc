#ifdef _WIN32
  #ifndef _WIN32_WINNT
    #define _WIN32_WINNT 0x0601
  #endif
  #include <winsock2.h>
  #include <ws2tcpip.h>
  using SocketType = SOCKET;
  constexpr SocketType kInvalidSocket = INVALID_SOCKET;
  #define CLOSE_SOCKET closesocket
#else
  #include <arpa/inet.h>
  #include <netinet/in.h>
  #include <sys/socket.h>
  #include <unistd.h>
  using SocketType = int;
  constexpr SocketType kInvalidSocket = -1;
  #define CLOSE_SOCKET close
#endif

#include <cstdlib>
#include <cstring>
#include <iomanip>
#include <iostream>
#include <map>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

#include "ActualizacionEstado.h"
#include "AperturaIncidencias.h"
#include "CancelacionReservas.h"
#include "CatalogoEquipos.h"
#include "CierreIncidencias.h"
#include "ConsultaCatalogo.h"
#include "GestionInventario.h"
#include "GestionReservas.h"
#include "GestorIncidencias.h"
#include "GestorReservasCompat.h"
#include "InformesFacturacion.h"
#include "ModelosReserva.h"
#include "Notificaciones.h"
#include "RegistroUsuarios.h"
#include "SesionUsoReal.h"
#include "SupervisionTecnica.h"
#include "ValidacionUsuarios.h"

namespace {

std::string jsonEscape(const std::string& s) {
    std::string out;
    out.reserve(s.size() + 8);
    for (char c : s) {
        if (c == '\\') out += "\\\\";
        else if (c == '\"') out += "\\\"";
        else if (c == '\n') out += "\\n";
        else if (c == '\r') out += "\\r";
        else if (c == '\t') out += "\\t";
        else out += c;
    }
    return out;
}

std::string urlDecode(const std::string& in) {
    std::string out;
    for (size_t i = 0; i < in.size(); ++i) {
        if (in[i] == '+') {
            out += ' ';
        } else if (in[i] == '%' && i + 2 < in.size()) {
            int val = 0;
            std::istringstream iss(in.substr(i + 1, 2));
            if (iss >> std::hex >> val) {
                out += static_cast<char>(val);
                i += 2;
            }
        } else {
            out += in[i];
        }
    }
    return out;
}

std::map<std::string, std::string> parseQuery(const std::string& q) {
    std::map<std::string, std::string> params;
    size_t start = 0;
    while (start < q.size()) {
        size_t amp = q.find('&', start);
        if (amp == std::string::npos) amp = q.size();
        std::string pair = q.substr(start, amp - start);
        size_t eq = pair.find('=');
        if (eq != std::string::npos) {
            params[urlDecode(pair.substr(0, eq))] = urlDecode(pair.substr(eq + 1));
        }
        start = amp + 1;
    }
    return params;
}

struct EstadoApp {
    CatalogoEquipos catalogo;
    GestorIncidencias gestorInc;
    GestorReservas gestorRes;
    hu13::CentroNotificaciones notif;
    std::vector<std::unique_ptr<cict::Usuario>> usuarios;
    int siguienteIdUsuario = 4;
    int siguienteIdReserva = 3;
    int idUsuarioActivo = 1;

    EstadoApp() {
        catalogo.setAvisoCambioEstado([this](const Equipo& eq, EstadoEquipo anterior) {
            notif.enviar("El equipo " + eq.getDatos().nombre + " pasó de " +
                         estadoEquipoToString(anterior) + " a " + estadoEquipoToString(eq.getEstado()) + ".");
        });

        usuarios.push_back(std::make_unique<cict::InvestigadorUCO>(1, "Jesús", "Dpto. Informática", cict::EstadoCuenta::Aprobado, "jesus@uco.es"));
        usuarios.push_back(std::make_unique<cict::InvestigadorExterno>(2, "Laura", "BioTech S.L.", cict::EstadoCuenta::Aprobado, "laura@biotech.com"));
        usuarios.push_back(std::make_unique<cict::InvestigadorUCO>(3, "María", "Dpto. Física", cict::EstadoCuenta::Pendiente, "maria@uco.es"));

        hu07::darAlta(catalogo, gestorInc, {"Microscopio Confocal", "Zeiss-900", "Edificio C2", 55.0f, true});
        hu07::darAlta(catalogo, gestorInc, {"Espectrómetro", "S-100", "Rabanales", 60.0f, false});

        gestorRes.agregarReserva(cict::Reserva(1, 2, 1, "2026-12-22", 10.0f, 12.0f, true));
        gestorRes.agregarReserva(cict::Reserva(2, 1, 2, "2026-12-10", 9.0f, 12.0f, false, cict::SesionUso(9.0f, 11.5f, true)));
    }

    cict::Usuario* usuarioActivo() {
        for (auto& u : usuarios) {
            if (u->id == idUsuarioActivo) return u.get();
        }
        return nullptr;
    }

    std::string estadoJson(const std::string& filtro = "") {
        std::ostringstream oss;
        oss << "{\"usuarioActivoId\":" << idUsuarioActivo << ",\"usuarios\":[";
        for (size_t i = 0; i < usuarios.size(); ++i) {
            const auto& u = usuarios[i];
            if (i) oss << ",";
            oss << "{\"id\":" << u->id
                << ",\"nombre\":\"" << jsonEscape(u->nombre) << "\""
                << ",\"correo\":\"" << jsonEscape(u->correo) << "\""
                << ",\"afiliacion\":\"" << jsonEscape(u->afiliacion) << "\""
                << ",\"tipo\":\"" << jsonEscape(u->tipo()) << "\""
                << ",\"estado\":\"" << jsonEscape(cict::estadoCuentaToString(u->estadoCuenta)) << "\"}";
        }
        oss << "],\"equipos\":[";
        auto eqs = hu02::filtrarEquipos(catalogo, filtro);
        for (size_t i = 0; i < eqs.size(); ++i) {
            const Equipo* e = eqs[i];
            if (i) oss << ",";
            oss << "{\"id\":" << e->getIdEquipo()
                << ",\"nombre\":\"" << jsonEscape(e->getDatos().nombre) << "\""
                << ",\"modelo\":\"" << jsonEscape(e->getDatos().modelo) << "\""
                << ",\"ubicacion\":\"" << jsonEscape(e->getDatos().ubicacion) << "\""
                << ",\"costeHora\":" << e->getDatos().costeHora
                << ",\"supervision\":" << (hu05::admiteSupervision(*e) ? "true" : "false")
                << ",\"estado\":\"" << jsonEscape(estadoEquipoToString(e->getEstado())) << "\"}";
        }
        oss << "],\"reservas\":[";
        auto rs = gestorRes.listarTodas();
        for (size_t i = 0; i < rs.size(); ++i) {
            const auto& r = rs[i];
            if (i) oss << ",";
            oss << "{\"id\":" << r.id
                << ",\"idUsuario\":" << r.idUsuario
                << ",\"idEquipo\":" << r.idEquipo
                << ",\"fecha\":\"" << jsonEscape(r.fecha) << "\""
                << ",\"horaInicio\":" << r.horaInicio
                << ",\"horaFin\":" << r.horaFin
                << ",\"activa\":" << (r.activa ? "true" : "false")
                << ",\"solicitaTecnico\":" << (r.solicitaTecnico ? "true" : "false")
                << ",\"finalizada\":" << (r.sesion.finalizada ? "true" : "false")
                << ",\"horasReales\":" << r.sesion.horasReales() << "}";
        }
        oss << "],\"incidencias\":[";
        auto incs = gestorInc.listarTodas();
        for (size_t i = 0; i < incs.size(); ++i) {
            const auto& inc = incs[i];
            if (i) oss << ",";
            oss << "{\"id\":" << inc.getIdIncidencia()
                << ",\"idEquipo\":" << inc.getIdEquipo()
                << ",\"fecha\":\"" << jsonEscape(inc.getFechaReporte()) << "\""
                << ",\"descripcion\":\"" << jsonEscape(inc.getDescripcion()) << "\""
                << ",\"resolucion\":\"" << jsonEscape(inc.getResolucion()) << "\""
                << ",\"abierta\":" << (inc.estaAbierta() ? "true" : "false") << "}";
        }
        oss << "],\"notificaciones\":[";
        const auto& ns = notif.historial();
        for (size_t i = 0; i < ns.size(); ++i) {
            if (i) oss << ",";
            oss << "\"" << jsonEscape(ns[i]) << "\"";
        }
        oss << "]}";
        return oss.str();
    }
};

const char* HTML_UI = R"HTML(<!DOCTYPE html>
<html lang="es">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>Reservas de Laboratorio - UCO</title>
<style>
  :root { --bg:#f4f6f9; --card:#fff; --pri:#1b365d; --acc:#a51c30; --txt:#1f2937; --mut:#6b7280; --bd:#e5e7eb; --ok:#15803d; --warn:#b45309; --err:#b91c1c; }
  * { box-sizing:border-box; font-family:system-ui,-apple-system,Segoe UI,Roboto,sans-serif; }
  body { margin:0; background:var(--bg); color:var(--txt); }
  header { background:var(--pri); color:#fff; padding:16px 24px; display:flex; justify-content:space-between; align-items:center; flex-wrap:wrap; gap:12px; }
  header h1 { margin:0; font-size:20px; }
  .user-switch { display:flex; align-items:center; gap:8px; }
  .user-switch select { padding:6px 10px; border-radius:6px; border:none; }
  nav { display:flex; gap:8px; padding:12px 24px; background:#fff; border-bottom:1px solid var(--bd); flex-wrap:wrap; }
  nav button { padding:8px 14px; border:1px solid var(--bd); background:#fff; border-radius:8px; cursor:pointer; font-weight:600; color:var(--pri); }
  nav button.active { background:var(--pri); color:#fff; border-color:var(--pri); }
  main { max-width:1100px; margin:20px auto; padding:0 16px 40px; }
  .card { background:var(--card); border:1px solid var(--bd); border-radius:12px; padding:20px; margin-bottom:16px; box-shadow:0 1px 3px rgba(0,0,0,.04); }
  .card h2 { margin-top:0; font-size:18px; color:var(--pri); }
  table { width:100%; border-collapse:collapse; margin-top:10px; font-size:14px; }
  th, td { padding:10px 8px; border-bottom:1px solid var(--bd); text-align:left; }
  th { color:var(--mut); font-weight:600; }
  .badge { padding:3px 8px; border-radius:999px; font-size:12px; font-weight:600; }
  .b-ok { background:#dcfce7; color:var(--ok); }
  .b-warn { background:#fef3c7; color:var(--warn); }
  .b-err { background:#fee2e2; color:var(--err); }
  form.grid { display:grid; grid-template-columns:repeat(auto-fit,minmax(180px,1fr)); gap:10px; align-items:end; }
  label { display:flex; flex-direction:column; gap:4px; font-size:13px; font-weight:600; color:var(--mut); }
  input, select { padding:8px 10px; border:1px solid var(--bd); border-radius:8px; font-size:14px; }
  button.btn { padding:9px 14px; border:none; border-radius:8px; cursor:pointer; font-weight:600; background:var(--pri); color:#fff; }
  button.btn-acc { background:var(--acc); }
  button.btn-ok { background:var(--ok); }
  button.btn-sm { padding:5px 9px; font-size:12px; }
  #toast { position:fixed; bottom:20px; right:20px; background:#111827; color:#fff; padding:12px 18px; border-radius:10px; display:none; z-index:99; }
  .hidden { display:none; }
</style>
</head>
<body>
<header>
  <h1>Plataforma de Reservas de Laboratorio</h1>
  <div class="user-switch">
    <span>Sesión activa:</span>
    <select id="userSelect" onchange="cambiarUsuario(this.value)"></select>
  </div>
</header>
<nav id="tabs">
  <button class="active" onclick="verTab('catalogo', this)">Catálogo</button>
  <button onclick="verTab('reservas', this)">Reservas</button>
  <button onclick="verTab('incidencias', this)">Incidencias</button>
  <button onclick="verTab('usuarios', this)">Usuarios</button>
  <button onclick="verTab('informes', this)">Facturación</button>
</nav>
<main>
  <section id="tab-catalogo">
    <div class="card">
      <h2>Equipamiento disponible</h2>
      <div style="display:flex;gap:8px;margin-bottom:8px;">
        <input id="filtroEq" placeholder="Buscar por nombre o ubicación..." oninput="cargar()" style="flex:1;">
      </div>
      <table><thead><tr><th>ID</th><th>Equipo</th><th>Ubicación</th><th>Coste/h</th><th>Supervisión</th><th>Estado</th><th>Acción</th></tr></thead><tbody id="tbEquipos"></tbody></table>
    </div>
    <div class="card">
      <h2>Añadir nuevo equipo</h2>
      <form class="grid" onsubmit="altaEquipo(event)">
        <label>Nombre <input id="eqNom" required></label>
        <label>Modelo <input id="eqMod"></label>
        <label>Ubicación <input id="eqUbi" required></label>
        <label>Coste EUR/h <input id="eqCoste" type="number" step="0.5" min="0" value="40" required></label>
        <label>¿Requiere técnico? <select id="eqSup"><option value="0">No</option><option value="1">Sí</option></select></label>
        <button class="btn" type="submit">Dar de alta</button>
      </form>
    </div>
  </section>

  <section id="tab-reservas" class="hidden">
    <div class="card">
      <h2>Nueva reserva</h2>
      <form class="grid" onsubmit="crearReserva(event)">
        <label>Equipo <select id="resEq"></select></label>
        <label>Fecha <input id="resFecha" type="date" value="2026-12-22" required></label>
        <label>Hora inicio <input id="resIni" type="number" step="0.5" min="0" max="23.5" value="10" required></label>
        <label>Hora fin <input id="resFin" type="number" step="0.5" min="0.5" max="24" value="12" required></label>
        <label>¿Solicitar técnico? <select id="resTec"><option value="0">No</option><option value="1">Sí</option></select></label>
        <button class="btn" type="submit">Reservar</button>
      </form>
    </div>
    <div class="card">
      <h2>Reservas registradas</h2>
      <table><thead><tr><th>ID</th><th>Equipo</th><th>Usuario</th><th>Fecha</th><th>Franja</th><th>Estado</th><th>Acciones</th></tr></thead><tbody id="tbReservas"></tbody></table>
    </div>
  </section>

  <section id="tab-incidencias" class="hidden">
    <div class="card">
      <h2>Abrir parte de incidencia</h2>
      <form class="grid" onsubmit="abrirInc(event)">
        <label>Equipo <select id="incEq"></select></label>
        <label>Fecha <input id="incFecha" type="date" value="2026-12-21" required></label>
        <label>Descripción <input id="incDesc" placeholder="Describe el fallo..." required></label>
        <button class="btn btn-acc" type="submit">Reportar avería</button>
      </form>
    </div>
    <div class="card">
      <h2>Partes de incidencia</h2>
      <table><thead><tr><th>ID</th><th>Equipo</th><th>Fecha</th><th>Descripción</th><th>Estado / Resolución</th><th>Acción</th></tr></thead><tbody id="tbIncidencias"></tbody></table>
    </div>
  </section>

  <section id="tab-usuarios" class="hidden">
    <div class="card">
      <h2>Registro de investigador</h2>
      <form class="grid" onsubmit="registrarUsr(event)">
        <label>Nombre <input id="uNom" required></label>
        <label>Correo <input id="uMail" type="email" required></label>
        <label>Departamento / Empresa <input id="uAfi" required></label>
        <label>Perfil <select id="uTipo"><option value="1">Interno UCO</option><option value="0">Externo</option></select></label>
        <button class="btn" type="submit">Enviar solicitud</button>
      </form>
    </div>
    <div class="card">
      <h2>Gestión de cuentas</h2>
      <table><thead><tr><th>ID</th><th>Nombre</th><th>Correo</th><th>Afiliación</th><th>Perfil</th><th>Estado</th><th>Acción</th></tr></thead><tbody id="tbUsuarios"></tbody></table>
    </div>
  </section>

  <section id="tab-informes" class="hidden">
    <div class="card">
      <h2>Exportar informe de uso (CSV)</h2>
      <form class="grid" onsubmit="descargarCSV(event)">
        <label>Desde <input id="infIni" type="date" value="2026-12-01"></label>
        <label>Hasta <input id="infFin" type="date" value="2026-12-31"></label>
        <label>Entidad <select id="infEnt"><option value="TODOS">Todas</option><option value="UCO">UCO</option><option value="Externo">Externo</option></select></label>
        <button class="btn btn-ok" type="submit">Descargar CSV</button>
      </form>
    </div>
    <div class="card">
      <h2>Avisos recientes del sistema</h2>
      <ul id="ulNotif"></ul>
    </div>
  </section>
</main>
<div id="toast"></div>
<script>
let DATA = null;
function toast(msg) {
  const t = document.getElementById('toast');
  t.textContent = msg; t.style.display = 'block';
  setTimeout(() => t.style.display = 'none', 3200);
}
function verTab(id, btn) {
  document.querySelectorAll('main section').forEach(s => s.classList.add('hidden'));
  document.getElementById('tab-' + id).classList.remove('hidden');
  document.querySelectorAll('nav button').forEach(b => b.classList.remove('active'));
  btn.classList.add('active');
}
function badge(txt) {
  if (txt === 'Disponible' || txt === 'Aprobado' || txt === 'Activa' || txt === 'Cerrada') return `<span class="badge b-ok">${txt}</span>`;
  if (txt === 'Mantenimiento' || txt === 'Pendiente') return `<span class="badge b-warn">${txt}</span>`;
  return `<span class="badge b-err">${txt}</span>`;
}
async function api(url) {
  const r = await fetch(url);
  return await r.json();
}
async function cargar() {
  const filtro = encodeURIComponent(document.getElementById('filtroEq').value || '');
  DATA = await api('/api/state?filtro=' + filtro);
  const usel = document.getElementById('userSelect');
  usel.innerHTML = DATA.usuarios.map(u => `<option value="${u.id}" ${u.id===DATA.usuarioActivoId?'selected':''}>${u.nombre} (${u.tipo} - ${u.estado})</option>`).join('');
  const eqOpts = DATA.equipos.map(e => `<option value="${e.id}">${e.nombre} (${e.estado})</option>`).join('');
  document.getElementById('resEq').innerHTML = eqOpts;
  document.getElementById('incEq').innerHTML = eqOpts;

  document.getElementById('tbEquipos').innerHTML = DATA.equipos.map(e => `
    <tr>
      <td>${e.id}</td><td><b>${e.nombre}</b><br><small style="color:#6b7280">${e.modelo}</small></td>
      <td>${e.ubicacion}</td><td>${e.costeHora.toFixed(2)} €</td>
      <td>${e.supervision?'Sí':'No'}</td><td>${badge(e.estado)}</td>
      <td>
        <select onchange="cambiarEstadoEq(${e.id}, this.value)">
          <option value="">Cambiar...</option>
          <option value="Disponible">Disponible</option>
          <option value="Mantenimiento">Mantenimiento</option>
          <option value="Averiado">Averiado</option>
          <option value="BajaDefinitiva">Baja definitiva</option>
        </select>
      </td>
    </tr>`).join('');

  const mapEq = Object.fromEntries(DATA.equipos.map(e => [e.id, e.nombre]));
  const mapUs = Object.fromEntries(DATA.usuarios.map(u => [u.id, u.nombre]));
  document.getElementById('tbReservas').innerHTML = DATA.reservas.map(r => `
    <tr>
      <td>#${r.id}</td><td>${mapEq[r.idEquipo]||('Equipo '+r.idEquipo)}</td><td>${mapUs[r.idUsuario]||('Usuario '+r.idUsuario)}</td>
      <td>${r.fecha}</td><td>${r.horaInicio}h - ${r.horaFin}h ${r.solicitaTecnico?'(Técnico)':''}</td>
      <td>${badge(r.activa?'Activa':(r.finalizada?('Finalizada '+r.horasReales+'h'):'Cancelada'))}</td>
      <td>${r.activa?`<button class="btn btn-sm btn-ok" onclick="finalizarUso(${r.id}, ${r.horaInicio}, ${r.horaFin})">Uso real</button> <button class="btn btn-sm btn-acc" onclick="cancelarRes(${r.id})">Cancelar</button>`:'-'}</td>
    </tr>`).join('');

  document.getElementById('tbIncidencias').innerHTML = DATA.incidencias.map(i => `
    <tr>
      <td>#${i.id}</td><td>${mapEq[i.idEquipo]||('Equipo '+i.idEquipo)}</td><td>${i.fecha}</td><td>${i.descripcion}</td>
      <td>${badge(i.abierta?'Abierta':'Cerrada')} ${i.resolucion||''}</td>
      <td>${i.abierta?`<button class="btn btn-sm btn-ok" onclick="cerrarInc(${i.id})">Cerrar</button>`:'-'}</td>
    </tr>`).join('');

  document.getElementById('tbUsuarios').innerHTML = DATA.usuarios.map(u => `
    <tr>
      <td>#${u.id}</td><td>${u.nombre}</td><td>${u.correo}</td><td>${u.afiliacion}</td><td>${u.tipo}</td><td>${badge(u.estado)}</td>
      <td>${u.estado==='Pendiente'?`<button class="btn btn-sm btn-ok" onclick="validarUsr(${u.id},1)">Aprobar</button> <button class="btn btn-sm btn-acc" onclick="validarUsr(${u.id},0)">Denegar</button>`:'-'}</td>
    </tr>`).join('');

  document.getElementById('ulNotif').innerHTML = (DATA.notificaciones.length ? DATA.notificaciones.map(n => `<li>${n}</li>`).join('') : '<li>Sin avisos todavía.</li>');
}
async function cambiarUsuario(id) { await api('/api/user/switch?id='+id); cargar(); toast('Sesión actualizada'); }
async function altaEquipo(e) {
  e.preventDefault();
  const q = new URLSearchParams({ nombre: eqNom.value, modelo: eqMod.value, ubicacion: eqUbi.value, coste: eqCoste.value, sup: eqSup.value });
  const r = await api('/api/equipo/add?' + q); toast(r.msg); cargar();
}
async function cambiarEstadoEq(id, st) {
  if (!st) return;
  const r = await api('/api/equipo/estado?id='+id+'&estado='+encodeURIComponent(st)); toast(r.msg); cargar();
}
async function crearReserva(e) {
  e.preventDefault();
  const q = new URLSearchParams({ idEquipo: resEq.value, fecha: resFecha.value, ini: resIni.value, fin: resFin.value, tec: resTec.value });
  const r = await api('/api/reserva/add?' + q); toast(r.msg); cargar();
}
async function cancelarRes(id) { const r = await api('/api/reserva/cancel?id='+id); toast(r.msg); cargar(); }
async function finalizarUso(id, dIni, dFin) {
  const ini = prompt('Hora real de inicio:', dIni); if (ini===null) return;
  const fin = prompt('Hora real de fin:', dFin); if (fin===null) return;
  const r = await api('/api/reserva/uso?id='+id+'&ini='+ini+'&fin='+fin); toast(r.msg); cargar();
}
async function abrirInc(e) {
  e.preventDefault();
  const q = new URLSearchParams({ idEquipo: incEq.value, fecha: incFecha.value, desc: incDesc.value });
  const r = await api('/api/incidencia/add?' + q); toast(r.msg); cargar();
}
async function cerrarInc(id) {
  const res = prompt('Comentario de resolución:', 'Equipo revisado y reparado'); if (!res) return;
  const baja = confirm('¿Dar el equipo de baja definitiva? (Cancelar = volver a Disponible)') ? 1 : 0;
  const r = await api('/api/incidencia/close?id='+id+'&res='+encodeURIComponent(res)+'&baja='+baja); toast(r.msg); cargar();
}
async function registrarUsr(e) {
  e.preventDefault();
  const q = new URLSearchParams({ nombre: uNom.value, correo: uMail.value, afi: uAfi.value, uco: uTipo.value });
  const r = await api('/api/usuario/add?' + q); toast(r.msg); cargar();
}
async function validarUsr(id, ok) { const r = await api('/api/usuario/validar?id='+id+'&ok='+ok); toast(r.msg); cargar(); }
function descargarCSV(e) {
  e.preventDefault();
  window.location.href = '/api/informe.csv?ini=' + infIni.value + '&fin=' + infFin.value + '&ent=' + infEnt.value;
}
cargar();
</script>
</body>
</html>
)HTML";

void sendResponse(SocketType clientFd, const std::string& contentType, const std::string& body, const std::string& extraHeader = "") {
    std::ostringstream oss;
    oss << "HTTP/1.1 200 OK\r\n"
        << "Content-Type: " << contentType << "\r\n"
        << "Content-Length: " << body.size() << "\r\n"
        << "Connection: close\r\n"
        << extraHeader << "\r\n"
        << body;
    std::string resp = oss.str();
    #ifdef _WIN32
    send(clientFd, resp.data(), static_cast<int>(resp.size()), 0);
#else
    send(clientFd, resp.data(), resp.size(), 0);
#endif
}

}  // namespace

int main() {
#ifdef _WIN32
    WSADATA wsaData{};
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "Error al iniciar WinSock.\n";
        return 1;
    }
#endif
    EstadoApp app;
    const int port = 8080;

    SocketType serverFd = socket(AF_INET, SOCK_STREAM, 0);
    if (serverFd == kInvalidSocket) {
        std::cerr << "Error al crear socket local.\n";
#ifdef _WIN32
        WSACleanup();
#endif
        return 1;
    }
    int opt = 1;
    #ifdef _WIN32
    setsockopt(serverFd, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char*>(&opt), sizeof(opt));
#else
    setsockopt(serverFd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
#endif

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    addr.sin_port = htons(port);

    if (bind(serverFd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
        std::cerr << "El puerto " << port << " está ocupado.\n";
        CLOSE_SOCKET(serverFd);
#ifdef _WIN32
        WSACleanup();
#endif
        return 1;
    }
    listen(serverFd, 16);

    const std::string url = "http://localhost:" + std::to_string(port);
    std::cout << "Interfaz gráfica lista en: " << url << "\n";
    std::cout << "Pulsa Ctrl+C en esta ventana para cerrar la aplicación.\n";
#ifdef __APPLE__
    std::system(("open " + url + " >/dev/null 2>&1 &").c_str());
#else
    std::system(("xdg-open " + url + " >/dev/null 2>&1 &").c_str());
#endif

    while (true) {
        SocketType clientFd = accept(serverFd, nullptr, nullptr);
        if (clientFd == kInvalidSocket) continue;

        char buffer[8192];
        #ifdef _WIN32
        int n = recv(clientFd, buffer, sizeof(buffer) - 1, 0);
#else
        ssize_t n = recv(clientFd, buffer, sizeof(buffer) - 1, 0);
#endif
        if (n <= 0) {
            CLOSE_SOCKET(clientFd);
            continue;
        }
        buffer[n] = '\0';
        std::istringstream req(buffer);
        std::string method, target;
        req >> method >> target;

        std::string path = target;
        std::string query;
        auto qpos = target.find('?');
        if (qpos != std::string::npos) {
            path = target.substr(0, qpos);
            query = target.substr(qpos + 1);
        }
        auto p = parseQuery(query);

        if (path == "/" || path == "/index.html") {
            sendResponse(clientFd, "text/html; charset=utf-8", HTML_UI);
        } else if (path == "/api/state") {
            sendResponse(clientFd, "application/json; charset=utf-8", app.estadoJson(p["filtro"]));
        } else if (path == "/api/user/switch") {
            app.idUsuarioActivo = std::atoi(p["id"].c_str());
            sendResponse(clientFd, "application/json", "{\"ok\":true}");
        } else if (path == "/api/equipo/add") {
            DatosEquipo d{p["nombre"], p["modelo"], p["ubicacion"], std::strtof(p["coste"].c_str(), nullptr), p["sup"] == "1"};
            Equipo* eq = hu07::darAlta(app.catalogo, app.gestorInc, d);
            sendResponse(clientFd, "application/json", eq ? "{\"msg\":\"Equipo añadido al catálogo.\"}" : "{\"msg\":\"Revisa los datos del equipo.\"}");
        } else if (path == "/api/equipo/estado") {
            EstadoEquipo st = EstadoEquipo::Disponible;
            if (p["estado"] == "Mantenimiento") st = EstadoEquipo::Mantenimiento;
            else if (p["estado"] == "Averiado") st = EstadoEquipo::Averiado;
            else if (p["estado"] == "BajaDefinitiva") st = EstadoEquipo::BajaDefinitiva;
            bool ok = hu08::cambiarEstado(app.catalogo, app.gestorInc, std::atoi(p["id"].c_str()), st);
            sendResponse(clientFd, "application/json", ok ? "{\"msg\":\"Estado actualizado.\"}" : "{\"msg\":\"No se pudo actualizar.\"}");
        } else if (path == "/api/reserva/add") {
            auto r = hu03::reservarEquipo(app.usuarioActivo(), app.usuarios, app.catalogo, app.gestorRes,
                                          app.siguienteIdReserva, std::atoi(p["idEquipo"].c_str()), p["fecha"],
                                          std::strtof(p["ini"].c_str(), nullptr), std::strtof(p["fin"].c_str(), nullptr), p["tec"] == "1");
            if (r.idReserva > 0 && !r.desplazadas.empty()) {
                app.notif.enviar("Prioridad UCO aplicada en la reserva #" + std::to_string(r.idReserva) + ".");
            }
            sendResponse(clientFd, "application/json", "{\"msg\":\"" + jsonEscape(r.mensaje) + "\"}");
        } else if (path == "/api/reserva/cancel") {
            bool ok = hu04::cancelar(app.gestorRes, std::atoi(p["id"].c_str()), app.idUsuarioActivo);
            sendResponse(clientFd, "application/json", ok ? "{\"msg\":\"Reserva cancelada.\"}" : "{\"msg\":\"No se pudo cancelar.\"}");
        } else if (path == "/api/reserva/uso") {
            bool ok = hu09::confirmarUsoReal(app.gestorRes, std::atoi(p["id"].c_str()),
                                             std::strtof(p["ini"].c_str(), nullptr), std::strtof(p["fin"].c_str(), nullptr));
            sendResponse(clientFd, "application/json", ok ? "{\"msg\":\"Uso real registrado.\"}" : "{\"msg\":\"Horas no válidas.\"}");
        } else if (path == "/api/incidencia/add") {
            std::size_t canc = 0;
            int id = hu06::reportar(app.idUsuarioActivo, std::atoi(p["idEquipo"].c_str()), p["fecha"], 12,
                                    p["desc"], app.catalogo, app.gestorInc, app.gestorRes, &canc);
            std::string msg = (id > 0) ? ("Incidencia abierta. Reservas canceladas: " + std::to_string(canc) + ".") : "Error al abrir la incidencia.";
            sendResponse(clientFd, "application/json", "{\"msg\":\"" + msg + "\"}");
        } else if (path == "/api/incidencia/close") {
            bool ok = hu10::cerrar(app.catalogo, app.gestorInc, std::atoi(p["id"].c_str()), p["res"], p["baja"] == "1");
            sendResponse(clientFd, "application/json", ok ? "{\"msg\":\"Incidencia cerrada.\"}" : "{\"msg\":\"Error al cerrar.\"}");
        } else if (path == "/api/usuario/add") {
            int id = hu01::registrarUsuario(app.usuarios, app.siguienteIdUsuario, p["nombre"], p["correo"], p["afi"], p["uco"] == "1");
            std::string msg = (id > 0) ? "Solicitud enviada (pendiente de aprobación)." : (id == -2 ? "El correo ya está registrado." : "Datos o correo inválidos.");
            sendResponse(clientFd, "application/json", "{\"msg\":\"" + msg + "\"}");
        } else if (path == "/api/usuario/validar") {
            bool aprobar = (p["ok"] == "1");
            bool ok = hu12::resolverSolicitud(app.usuarios, std::atoi(p["id"].c_str()), aprobar);
            if (ok) app.notif.enviar(std::string("Solicitud de usuario ") + (aprobar ? "aprobada." : "denegada."));
            sendResponse(clientFd, "application/json", ok ? "{\"msg\":\"Cuenta actualizada.\"}" : "{\"msg\":\"Usuario no encontrado.\"}");
        } else if (path == "/api/informe.csv") {
            std::string csv = hu11::generarCSV(app.gestorRes, app.catalogo, app.usuarios, p["ini"], p["fin"], p["ent"]);
            sendResponse(clientFd, "text/csv; charset=utf-8", csv, "Content-Disposition: attachment; filename=\"informe_uso.csv\"\r\n");
        } else {
            sendResponse(clientFd, "text/plain", "Ruta no encontrada");
        }
        CLOSE_SOCKET(clientFd);
    }
    CLOSE_SOCKET(serverFd);
#ifdef _WIN32
    WSACleanup();
#endif
    return 0;
}
