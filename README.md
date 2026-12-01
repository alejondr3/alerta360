# Alerta360

**Incidencias del campus UPSA, con registro simple y mapa sobre la imagen generada.**

[![Compilación y pruebas](https://github.com/alejondr3/alerta360/actions/workflows/ci.yml/badge.svg)](https://github.com/alejondr3/alerta360/actions/workflows/ci.yml)
![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C)
![Pruebas](https://img.shields.io/badge/escenarios-32-165c46)

Registrá un problema con **bloque, aula, ID y gravedad**, consultá su ubicación sobre la **imagen generada basada en el plano de Postgrado UPSA** y administrá su atención por prioridad. El registro y las operaciones se hacen en consola; el mapa se abre en el navegador. Funciona sin servidor ni conexión a Internet, con la imagen incorporada en el ejecutable.

## Inicio rápido

```sh
git clone https://github.com/alejondr3/alerta360.git
cd alerta360
g++ -std=c++20 -Wall -Wextra -pedantic *.cpp -o alerta360
./alerta360
```

En Windows, compilá con `-o alerta360.exe` y ejecutá `./alerta360.exe`. El ZIP de entrega también incluye el ejecutable estático de Windows. Se necesita un compilador C++20 para compilar desde las fuentes; no hay paquetes externos.

Con CMake 3.20 o posterior:

```sh
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

El ejecutable queda en `build/alerta360` con generadores de una configuración; Visual Studio usa `build/Debug/alerta360.exe`. También se incluyen `make` y `make test`.

## Uso

```text
=== ALERTA360 ===
1 Registrar incidencia
2 Ver incidencias
3 Ver mapa de la UPSA
4 Mas opciones
0 Salir
```

La opción **1** pide exactamente cuatro campos:

```text
Bloque: D
Aula: 203
ID de incidencia: 101
Gravedad (1-5): 5
```

**5 es la mayor urgencia.** El registro se clasifica automáticamente respetando la cola de recepción y queda pendiente. El ID es único durante la sesión. Se reconocen tanto `D` y `Bloque D` como `203` y `D-203`.

## Mapa de la UPSA con imagen

![Imagen generada del campus UPSA](datos/campus-upsa-vista-limpia.png)

La opción **3** abre `mapa_alerta360.html` en el navegador con la imagen generada, sus referencias numeradas y las incidencias de la sesión. La pantalla principal tiene dos selectores, **Bloque** y **Aula**, el mapa y la lista de incidencias. Al seleccionar un reporte se muestra su gravedad, estado y ubicación. **Limpiar** quita la selección; los botones **+**, **−** y **Ver todo** permiten navegar el plano.

La ilustración generada con IA es el único fondo incorporado en el ejecutable y funciona sin Internet. La imagen original de Postgrado UPSA se conserva en `datos/` como fuente de referencia. Las aulas se reconocen por el catálogo; sus marcadores indican una ubicación **aproximada por bloque**, sin inventar planos interiores. Los lugares sin posición verificada mantienen su información en el listado.

La consola actualiza el archivo del mapa después de cada operación mientras el mapa esté activo. El navegador lo recarga cuando no se está interactuando. El panel **Más opciones**, cerrado al iniciar, reúne filtros, búsqueda del catálogo, plantas y el grafo académico.

### Esquema de consola opcional

**4 → 10** conserva el mapa ASCII. Muestra cantidades y gravedad máxima por bloque, permite consultar las aulas de un bloque y buscar una incidencia por ID. Las canceladas y resueltas se conservan en el historial. [Ejemplo del esquema](docs/mapa-consola.txt).

## Más opciones

| Opción del submenú | Acción |
| :---: | :--- |
| **1** | Buscar por ID. |
| **2** | Cambiar gravedad. |
| **3** | Deshacer el último cambio de gravedad. |
| **4** | Asignar la siguiente por prioridad. |
| **5** | Resolver una asignada. |
| **6** | Cancelar una recibida o pendiente. |
| **7** | Gestionar costos, cierres y restauraciones de rutas. |
| **8** | Vincular un lugar del catálogo; ingresar **206** para listar los lugares en consola. |
| **9** | Vincular una referencia numerada de la imagen generada. |
| **10** | Consultar el esquema por bloques en consola. |
| **0** | Volver. |

Las correcciones de gravedad se deshacen mientras la incidencia siga pendiente. Si una asignación no tiene ruta, la incidencia permanece pendiente. Los registros de bloque y aula esperan una configuración verificada de rutas por bloque; no se inventa una conexión con el grafo académico.

## Catálogo y fuentes

El catálogo incorporado procede de [maps.upsa.edu.bo](https://maps.upsa.edu.bo/) y conserva 205 lugares de referencia. La copia verificada el **26/11/2026** contiene 122 espacios en la categoría docente: A 32, B 49, C 5, D 18 y E 18. De ellos, 72 incluyen la palabra *Aula*. Es una copia de referencia, no una certificación del inventario actual de la universidad.

Por ejemplo, **D-203** figura como **Laboratorio de Redes · 2da. Planta**. Un aula ausente del catálogo conserva los datos ingresados sin asignarle otra sala. La falta de entradas de un bloque no demuestra que no tenga aulas.

[Catálogo docente](datos/espacios-docentes.json) · [Fuentes del plano](datos/FUENTE_PLANO.md) · [Alcance de los datos](datos/LEEME.md)

## Estructuras y arquitectura

| Estructura propia | Responsabilidad |
| :--- | :--- |
| Lista doblemente enlazada | Propiedad de los registros e historial. |
| Cola FIFO enlazada | Clasificación en orden de recepción. |
| BST por ID | Búsqueda sobre los registros originales. |
| Heap máximo | Gravedad descendente y antigüedad ante empates. |
| Pila LIFO | Historial de cambios de gravedad. |
| Grafo ponderado y Dijkstra | Rutas mínimas sobre los ocho nodos académicos. |

`main.cpp` gestiona las entradas. `SistemaAlerta360` coordina las operaciones; `MapaVisual` genera la vista sobre la imagen generada y `MapaConsola` conserva el esquema de texto como alternativa. `UbicacionesCampus` contiene el catálogo. `DatosJSON` conserva la serialización de datos para la vista del mapa y las verificaciones.

El grafo académico parte de **0 · Central de soporte** y conserva las zonas y pesos de la consigna. Las rutas de control cuestan 8 minutos hacia la zona 3 y 13 hacia la zona 7. Sus pesos no representan mediciones reales sobre el campus.

[Arquitectura, invariantes y complejidades](docs/ARQUITECTURA.md).

## Modos de ejecución

| Argumento | Resultado |
| :--- | :--- |
| Sin argumentos | Menú principal en consola. |
| `--mapa` | Genera y abre un mapa vacío con la imagen generada, y termina. |
| `--visual` | Abre el mapa con imagen al iniciar y continúa con la consola. |
| `--consigna` | Registro y menú académico originales; opción **11** abre el mapa con imagen. |
| `--pruebas` | Ejecuta los 32 escenarios automáticos y devuelve 0 si pasan. |

En `--consigna`, las opciones son: 1 registrar, 2 clasificar, 3 cambiar gravedad, 4 deshacer, 5 asignar, 6 resolver, 7 cancelar, 8 buscar, 9 informes, 10 rutas, 11 mapa, 12 catálogo, 13 referencia y 0 salir.

## Verificación

```sh
./alerta360 --pruebas
```

```text
=== Resumen: 32 aprobadas, 0 fallidas ===
```

La suite verifica prioridad, cancelaciones, estructuras, Dijkstra, validaciones, catálogo y mapa de consola. El caso **T25** comprueba el esquema de consola y la consulta sin cambios de datos. **T32** verifica la imagen generada incorporada, la actualización del archivo y el manejo seguro de errores de escritura. GitHub Actions compila y ejecuta las pruebas en Linux y Windows; Linux también utiliza AddressSanitizer y UndefinedBehaviorSanitizer.

Para reproducir una sesión completa en PowerShell:

```powershell
Get-Content pruebas/entrada_consola.txt | ./alerta360.exe
Get-Content pruebas/entrada_aceptacion.txt | ./alerta360.exe --consigna
```

[Casos y entradas reproducibles](pruebas/CASOS.md) · [Verificación](pruebas/VERIFICACION.txt) · [Resultados de CI](https://github.com/alejondr3/alerta360/actions)

## Alcance

Las incidencias permanecen en memoria hasta cerrar la aplicación. El programa libera las estructuras al salir o recibir fin de entrada. `mapa_alerta360.html` conserva una instantánea visual; no recupera la sesión al reiniciar. Cada sesión visual debe usar su propia carpeta para evitar compartir el archivo generado. El fondo actual es `datos/campus-upsa-vista-limpia.png`. Se retiraron capturas antiguas, salidas de prueba regenerables y recursos de interfaz sin uso.

Proyecto académico de Estructuras de Datos, UPSA. No es un producto oficial de la universidad. La asistencia de IA se declara en [uso_IA.txt](uso_IA.txt).


## Archivos del proyecto

- **Código:** archivos `.cpp`, `.h` y `.inc` en la raíz. El `.inc` de la imagen permite abrir el mapa sin depender de archivos externos.
- **datos/**: ilustración utilizada, imagen de origen, catálogo y procedencia.
- **pruebas/**: casos, entradas reproducibles y resumen de verificación. Los resultados completos se generan con `--pruebas` o se consultan en CI.
- **docs/**: arquitectura y ejemplo del esquema opcional.
- **CMakeLists.txt, Makefile y .github/**: compilación y verificaciones automáticas.

El ejecutable local de Windows se llama **alerta360.exe**. Los binarios y el HTML de sesión se excluyen de GitHub; no se necesita un segundo ejecutable con sufijo `actualizado`.
