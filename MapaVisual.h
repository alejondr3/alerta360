#pragma once
#include <iosfwd>
#include <string>

class SistemaAlerta360;
bool guardarMapaVisual(const SistemaAlerta360& sistema, const std::string& archivo,
                       std::string& error);
bool abrirMapaVisual(const std::string& archivo);
