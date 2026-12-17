#pragma once
#include <iosfwd>
#include <string>

class SistemaAlerta360;
bool guardarMapaVisual(const SistemaAlerta360& sistema, const std::string& archivo,
                       std::string& error);
bool abrirMapaVisual(const std::string& archivo);
// Publica solo el estado ligero; el navegador conserva la pagina y la imagen.
bool guardarActualizacionMapa(const SistemaAlerta360& sistema, const std::string& archivo,
                             std::string& error, bool sesionActiva = true);
