#include "SistemaAlerta360.h"
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include "UbicacionesCampus.h"
#include "MapaVisual.h"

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
        bool valido=primero!=std::string::npos && longitudTexto(linea)>=10 && longitudTexto(linea)<=limite;
        for (unsigned char c:linea) if (c<32 || c==127) valido=false;
        if (valido) return linea;
        std::cout << "Campo invalido. Ingrese de 10 a " << limite << " caracteres.\n";
    }
}

int leerId() {
    return leerEntero("ID: ", 1, std::numeric_limits<int>::max());
}

const UbicacionCampus* leerAula() {
    for (;;) {
        std::cout << "Bloque UPSA (A-E, 0 para volver): ";
        std::string entrada;
        if (!std::getline(std::cin, entrada)) throw FinEntrada{};
        const auto bloque = normalizarBloqueCampus(entrada);
        if (bloque == "0") return nullptr;
        if (bloque.size() != 1 || bloque[0] < 'A' || bloque[0] > 'E') {
            std::cout << "Bloque invalido.\n";
            continue;
        }
        std::cout << "Aulas y laboratorios del bloque " << bloque << ":\n";
        for (int id = 1; id <= 205; ++id) {
            const auto* p = buscarUbicacionCampus(id);
            if (!p || !p->docente || normalizarBloqueCampus(p->bloque) != bloque) continue;
            const std::string nombre = p->nombre;
            std::cout << (nombre[1] == '-' ? nombre.substr(2,3) : "CIAP") << "  ";
        }
        for (;;) {
            std::cout << "\nAula (0 para cambiar bloque): ";
            if (!std::getline(std::cin, entrada)) throw FinEntrada{};
            if (entrada == "0") break;
            if (const auto* lugar = buscarAulaCampus(bloque, entrada)) {
                std::cout << lugar->nombre << " | " << lugar->planta << '\n';
                return lugar;
            }
            std::cout << "Aula no encontrada en ese bloque.";
        }
    }
}

void registrar(SistemaAlerta360& sistema) {
    const int id = leerId();
    if (sistema.buscar(id)) {
        std::cout << "El ID ya existe.\n";
        return;
    }
    std::cout << "1 Energia   2 Red   3 Equipo   4 Clima   5 Infraestructura   6 Otro\n";
    const auto tipo = static_cast<Tipo>(leerEntero("Tipo: ", 1, 6));
    const auto descripcion = leerCampo("Descripcion (10-120 caracteres): ", 120);
    const auto* aula = leerAula();
    if (!aula) return;
    std::cout << "Zona del ejercicio para Dijkstra (independiente del aula UPSA):\n";
    for (int i = 1; i < GrafoCampus::ZONAS; ++i)
        std::cout << i << " " << GrafoCampus::nombreZona(i) << '\n';
    const int zona = leerEntero("Zona: ", 1, 7);
    sistema.registrar(id, descripcion, tipo, zona, std::cout, aula->id);
}

void gestionarRutas(GrafoCampus& grafo) {
    for (;;) {
        grafo.mostrar(std::cout);
        const int op = leerEntero("1 Cambiar costo | 2 Cerrar via | 3 Restaurar via | 0 Volver\nOpcion: ", 0, 3);
        if (!op) return;
        const int a = leerEntero("Primer nodo (0-7): ", 0, 7);
        const int b = leerEntero("Segundo nodo (0-7): ", 0, 7);
        bool cambio = false;
        if (op == 1) {
            if (grafo.costo(a,b) <= 0) {
                std::cout << "Elija una via abierta para cambiar el costo.\n";
                continue;
            }
            const int minutos = leerEntero("Minutos: ", 1, std::numeric_limits<int>::max());
            cambio = grafo.cambiarCosto(a,b,minutos);
        } else if (op == 2) cambio = grafo.cerrar(a,b);
        else cambio = grafo.restaurar(a,b);
        std::cout << (cambio ? "Via actualizada en ambos sentidos.\n" :
                               "Via inexistente o ya en ese estado.\n");
    }
}

void menu(SistemaAlerta360& sistema, bool visual) {
    const std::string archivo = "mapa_alerta360.html";
    std::string error;
    bool activo = false;
    auto abrir = [&]() {
        if (!guardarMapaVisual(sistema, archivo, error)) {
            std::cerr << error << '\n';
            return;
        }
        activo = true;
        if (!abrirMapaVisual(archivo)) std::cout << "Abra " << archivo << " en su navegador.\n";
    };
    auto publicar = [&](bool enCurso) {
        if (activo && !guardarActualizacionMapa(sistema, archivo, error, enCurso))
            std::cerr << error << '\n';
    };
    if (visual) abrir();
    try {
        using std::cout;
        for (;;) {
            cout << "\n=== ALERTA360 | SOPORTE DEL CAMPUS ===\n"
                    "01 Registrar\n02 Clasificar siguiente\n03 Cambiar gravedad\n"
                    "04 Deshacer gravedad\n05 Asignar siguiente\n06 Resolver\n"
                    "07 Cancelar\n08 Buscar por ID\n09 Listados e indicadores\n"
                    "10 Gestionar rutas\n11 Ver mapa UPSA\n00 Salir\n";
            switch (leerEntero("Opcion: ", 0, 11)) {
                case 0: publicar(false); return;
                case 1: registrar(sistema); break;
                case 2: {
                    const int id = sistema.siguienteClasificacion(cout);
                    if (id) {
                        sistema.mostrarIncidencia(id, cout);
                        sistema.clasificarSiguiente(leerEntero("Gravedad (1-5): ", 1, 5), cout);
                    }
                    break;
                }
                case 3: {
                    const int id = leerId();
                    const auto* dato = sistema.buscar(id);
                    if (!dato) cout << "ID inexistente.\n";
                    else if (dato->estado != Estado::PENDIENTE) cout << "Solo se cambia una PENDIENTE.\n";
                    else {
                        cout << "Gravedad actual: " << dato->gravedad << '\n';
                        sistema.cambiarGravedad(id, leerEntero("Nueva gravedad (1-5): ", 1, 5), cout);
                    }
                    break;
                }
                case 4: sistema.deshacerGravedad(cout); break;
                case 5: sistema.asignarSiguiente(cout); break;
                case 6: sistema.resolver(leerId(), cout); break;
                case 7: sistema.cancelar(leerId(), cout); break;
                case 8: sistema.mostrarIncidencia(leerId(), cout); break;
                case 9: sistema.mostrarInformes(cout); break;
                case 10: gestionarRutas(sistema.grafo()); break;
                case 11: abrir(); break;
            }
            publicar(true);
        }
    } catch (const FinEntrada&) {
        publicar(false);
        throw;
    }
}
}

int main(int argc, char* argv[]) {
    try {
        if (argc == 2 && std::string(argv[1]) == "--pruebas") return ejecutarPruebas(std::cout);
        const bool visual = argc == 2 && std::string(argv[1]) == "--visual";
        if (argc != 1 && !visual) {
            std::cerr << "Uso: alerta360 [--pruebas | --visual]\n";
            return 2;
        }
        SistemaAlerta360 sistema;
        try { menu(sistema, visual); }
        catch (const FinEntrada&) { std::cout << "\nFin de entrada.\n"; }
        sistema.cerrar(std::cout);
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
