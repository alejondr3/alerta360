#include "MapaVisual.h"
#include "DatosJSON.h"
#include "SistemaAlerta360.h"
#include "UbicacionesCampus.h"
#include <filesystem>
#include <fstream>
#include <ostream>
#include <stdexcept>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include <shellapi.h>
#elif defined(__unix__) || defined(__APPLE__)
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#endif

namespace {
struct LimpiezaTemporal {
    std::filesystem::path ruta;
    ~LimpiezaTemporal() {
        std::error_code ignorado;
        std::filesystem::remove(ruta,ignorado);
    }
};
void reemplazarArchivo(const std::filesystem::path& temporal, const std::filesystem::path& destino) {
#ifdef _WIN32
    if (!MoveFileExW(temporal.c_str(),destino.c_str(),MOVEFILE_REPLACE_EXISTING))
        throw std::runtime_error("No se pudo reemplazar el archivo del mapa.");
#else
    std::filesystem::rename(temporal,destino);
#endif
}
}

bool guardarActualizacionMapa(const SistemaAlerta360& sistema, const std::string& archivo,
                             std::string& error, bool sesionActiva) {
    try {
        auto destino=std::filesystem::path{std::u8string(archivo.begin(),archivo.end())};
        destino += ".datos.js";
        auto temporal=destino;temporal += ".tmp";
        const LimpiezaTemporal limpieza{temporal};
        std::ofstream out(temporal,std::ios::binary|std::ios::trunc);
        if (!out) throw std::runtime_error("No se pudieron publicar los datos del mapa.");
        out << "window.actualizarAlerta360({\"activa\":" << (sesionActiva?"true":"false") << ",\"sistema\":";
        sistema.exportarDatosMapa(out);
        out << "});\n";
        out.close();
        if (!out) throw std::runtime_error("No se pudo completar la actualizacion del mapa.");
        reemplazarArchivo(temporal,destino);
        error.clear();return true;
    } catch (const std::exception& e) {error=e.what();return false;}
}

bool guardarMapaVisual(const SistemaAlerta360& sistema, const std::string& archivo, std::string& error) {
    try {
        const std::filesystem::path destino{std::u8string(archivo.begin(),archivo.end())};
        auto temporal = destino;
        temporal += ".tmp";
        const LimpiezaTemporal limpieza{temporal};
        std::ofstream out(temporal, std::ios::binary | std::ios::trunc);
        if (!out) { error = "No se pudo crear el mapa en esta carpeta."; return false; }
        out << "<!doctype html><html lang=\"es\"><head><meta charset=\"utf-8\">"
            "<meta name=\"viewport\" content=\"width=device-width,initial-scale=1\">"
            "<title>Alerta360 | Mapa de incidencias</title></head><body>"
            "<script id=\"datos\" type=\"application/json\">{";
        out << "\"campus\":";
        escribirUbicacionesCampusJSON(out);
        out << ",\"sistema\":";
        sistema.exportarDatosMapa(out);
        out << "}</script>";
        // Fragmentos cortos para respetar el limite de literales de MSVC.
        static const char* const imagenCampus[] = {
#include "MapaCampusLimpio.inc"
        };
        out << "<script id=\"imagen-campus\" type=\"application/json\">{\"uri\":\"data:image/png;base64,";
        for (const char* fragmento : imagenCampus) out << fragmento;
        out << "\"}</script>";
        out <<
#include "MapaPlantilla.inc"
        ;
        out << "</body></html>";
        out.close();
        if (!out) { error = "No se pudo completar la escritura del mapa."; return false; }
        reemplazarArchivo(temporal,destino);
        return guardarActualizacionMapa(sistema,archivo,error);
    } catch (const std::exception& e) { error = e.what(); return false; }
}
bool abrirMapaVisual(const std::string& archivo) {
    const auto ruta = std::filesystem::absolute(std::filesystem::path{std::u8string(archivo.begin(),archivo.end())});
#ifdef _WIN32
    const auto resultado = ShellExecuteW(nullptr, L"open", ruta.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
    return reinterpret_cast<INT_PTR>(resultado) > 32;
#elif defined(__unix__) || defined(__APPLE__)
    // Sin shell: un nombre de archivo nunca se interpreta como un comando.
    pid_t pid = fork();
    if (pid < 0) return false;
    if (pid == 0) {
        pid_t nieto = fork();
        if (nieto < 0) _exit(1);
        if (nieto > 0) _exit(0);
#ifdef __APPLE__
        execlp("open", "open", ruta.c_str(), static_cast<char*>(nullptr));
#else
        execlp("xdg-open", "xdg-open", ruta.c_str(), static_cast<char*>(nullptr));
#endif
        _exit(127);
    }
    int estado = 0;
    return waitpid(pid, &estado, 0) == pid && WIFEXITED(estado) && WEXITSTATUS(estado) == 0;
#else
    return false;
#endif
}
