#include "SistemaAlerta360.h"
#include "MapaVisual.h"
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <sstream>

int ejecutarPruebas(std::ostream&);

namespace {
struct FinEntrada {};

// Se consume una linea completa: evita bucles por failbit y acepta EOF limpio.
int leerEntero(const std::string& mensaje, int minimo, int maximo) {
    for (;;) {
        std::cout << mensaje;
        std::string linea;
        if (!std::getline(std::cin, linea)) throw FinEntrada{};
        std::size_t inicio = linea.find_first_not_of(" \t\r");
        std::size_t final = linea.find_last_not_of(" \t\r");
        if (inicio != std::string::npos) {
            try {
                const std::string valor = linea.substr(inicio, final - inicio + 1);
                std::size_t usados = 0;
                long long numero = std::stoll(valor, &usados);
                if (usados == valor.size() && numero >= minimo && numero <= maximo)
                    return static_cast<int>(numero);
            } catch (const std::invalid_argument&) {
            } catch (const std::out_of_range&) {}
        }
        std::cout << "Entrada invalida. Ingrese un entero entre " << minimo << " y " << maximo << ".\n";
    }
}
std::string leerCampo(const std::string& mensaje, std::size_t limite) {
    for (;;) {
        std::cout << mensaje;
        std::string linea;
        if (!std::getline(std::cin, linea)) throw FinEntrada{};
        const auto primero = linea.find_first_not_of(" \t\r");
        const auto ultimo = linea.find_last_not_of(" \t\r");
        if (primero != std::string::npos) linea = linea.substr(primero, ultimo - primero + 1);
        bool valido=primero!=std::string::npos && longitudTexto(linea)<=limite;
        for (unsigned char c:linea) if (c<32 || c==127) valido=false;
        if (valido) return linea;
        std::cout << "Campo invalido. Ingrese de 1 a " << limite << " caracteres.\n";
    }
}
void menu() {
    std::cout << "\n=== ALERTA360 ===\n"
        "1 Registrar incidencia\n2 Ver incidencias\n3 Ver mapa\n4 Actualizar estado\n0 Salir\n";
}
}

int main(int argc, char* argv[]) {
    try {
        if (argc==2 && std::string(argv[1])=="--pruebas") return ejecutarPruebas(std::cout);
        const bool soloMapa=argc==2 && std::string(argv[1])=="--mapa";
        const bool inicioVisual=argc==2 && std::string(argv[1])=="--visual";
        if (argc!=1 && !soloMapa && !inicioVisual) {
            std::cerr << "Uso: alerta360 [--pruebas | --mapa | --visual]\n";
            return 2;
        }
        SistemaAlerta360 sistema;
        const std::string archivoMapa="mapa_alerta360.html";
        bool mapaActivo=false;
        auto actualizarMapa=[&]() {
            std::string error;
            if (guardarActualizacionMapa(sistema,archivoMapa,error)) return true;
            std::cerr << "No se pudo actualizar el mapa: " << error << '\n';
            return false;
        };
        auto mostrarMapa=[&]() {
            std::string error;
            if (!guardarMapaVisual(sistema,archivoMapa,error)) {
                std::cerr << "No se pudo abrir el mapa: " << error << '\n';
                return false;
            }
            mapaActivo=true;
            if (!abrirMapaVisual(archivoMapa)) std::cout << "Abra " << archivoMapa << " con su navegador.\n";
            else std::cout << "Mapa abierto.\n";
            return true;
        };
        if (soloMapa) {
            if (!mostrarMapa()) return 1;
            std::string error;
            return guardarActualizacionMapa(sistema,archivoMapa,error,false)?0:1;
        }
        if (inicioVisual) mostrarMapa();
        try {
            for (;;) {
                menu();
                const int opcion=leerEntero("Opcion: ",0,4);
                if (!opcion) break;
                if (opcion==1) {
                    const std::string bloque=leerCampo("Bloque: ",20);
                    const std::string aula=leerCampo("Aula: ",30);
                    const int id=leerEntero("ID de incidencia: ",1,std::numeric_limits<int>::max());
                    if (sistema.buscar(id)) {std::cout << "El ID ya existe.\n";continue;}
                    const int gravedad=leerEntero("Gravedad (1-5): ",1,5);
                    std::ostringstream detalle;
                    if (sistema.registrarAula(bloque,aula,id,gravedad,detalle)) {
                        std::cout << "Incidencia #" << id << " registrada.\n";
                        if (!sistema.buscar(id)->ubicacionCampus)
                            std::cout << "Aula no verificada en el catalogo. Se conservaron el bloque y el aula ingresados.\n";
                    } else std::cout << detalle.str();
                } else if (opcion==2) sistema.mostrarListadoSimple(std::cout);
                else if (opcion==3) mostrarMapa();
                else {
                    const int id=leerEntero("ID de incidencia: ",1,std::numeric_limits<int>::max());
                    if (!sistema.buscar(id)) {std::cout << "ID inexistente.\n";continue;}
                    const int estado=leerEntero("1 Resuelta | 2 Cancelada | 0 Volver: ",0,2);
                    if (!estado) continue;
                    if (estado==1) sistema.marcarResuelta(id,std::cout);
                    else sistema.cancelar(id,std::cout);
                }
                if (mapaActivo && (opcion==1 || opcion==4)) actualizarMapa();
            }
        } catch (const FinEntrada&) {
            std::cout << "\nFin de entrada.\n";
        }
        std::ostringstream cierre;
        if (mapaActivo) {
            std::string error;
            if (!guardarActualizacionMapa(sistema,archivoMapa,error,false)) std::cerr << error << '\n';
        }
        sistema.cerrar(cierre);
        std::cout << "Hasta luego.\n";
        return 0;
    } catch (const std::bad_alloc&) {
        std::cerr << "Memoria insuficiente.\n";
        return 1;
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
