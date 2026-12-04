# Arquitectura y decisiones de diseño

[Volver al README](../README.md)

## Componentes y propiedad de memoria

```text
alerta360/
  main.cpp                   Menu y entrada de datos
  Incidencia.h               Modelo de dominio
  Estructuras.h/.cpp         Lista, cola, BST, heap y pila
  GrafoCampus.h/.cpp         Mapa y Dijkstra
  SistemaAlerta360.h/.cpp    Reglas y coordinacion
  Pruebas.cpp                Suite automatica
  pruebas/                   Entradas, matriz y evidencia
  datos/                     Catalogo de referencia UPSA
  CMakeLists.txt              Compilacion y CTest
  Makefile                   Compilacion alternativa
  .github/workflows/ci.yml   Verificacion automatica
  uso_IA.txt                 Declaracion de asistencia
```

```mermaid
flowchart TD
    Menu[Menu de consola] --> Sistema[SistemaAlerta360]
    Sistema --> Lista[Lista doble: propietaria de incidencias]
    Sistema --> BST[BST: indice por ID]
    Sistema --> Cola[Cola FIFO: IDs por clasificar]
    Sistema --> Heap[Heap: IDs y metadatos de prioridad]
    Sistema --> Pila[Pila: ID y gravedad anterior]
    Sistema --> Grafo[Grafo: matriz y Dijkstra]
    BST -. referencia no propietaria .-> Lista
    Heap -. posicion en registro original .-> Lista
```

- `Incidencia.h`: dominio, estados, tipos y ruta de hasta ocho nodos.
- `Estructuras.h/.cpp`: lista, cola, indice BST, heap y pila.
- `GrafoCampus.h/.cpp`: matriz 8x8 y Dijkstra con reconstruccion de camino.
- `SistemaAlerta360.h/.cpp`: reglas, coordinacion, consultas e invariantes.
- `main.cpp`: entrada validada, menu y manejo de EOF.
- `Pruebas.cpp`: 33 escenarios reproducibles con verificaciones automaticas.
- `MapaConsola.h/.cpp`: esquema ASCII, conteos e incidencias por bloque.
- `DatosJSON.h/.cpp`: serializacion independiente de la interfaz.
- `UbicacionesCampus.h/.cpp`: catalogo compilado de los 205 lugares UPSA.

La lista es la unica propietaria de los registros. El BST guarda punteros no
propietarios. Cola y pila guardan IDs. Cada entrada del heap guarda ID,
metadatos de prioridad y un puntero no propietario al campo `posicionHeap` del
registro. No hay copias completas de incidencias. Las gravedades del registro
y del heap se actualizan juntas mediante `cambiarGravedad`.

El campo de posicion permite retirar o reajustar una incidencia conocida sin
buscar linealmente en el heap. Cada intercambio actualiza las posiciones.
La lista no elimina incidencias individuales: canceladas y resueltas conservan
sus direcciones hasta el cierre. Heap y BST se vacian antes de liberar la lista.
Los destructores tambien limpian al terminar por excepcion. No se permite
copiar las clases propietarias para evitar double free. El cierre es idempotente.

Invariantes: enlaces dobles reciprocos; IDs unicos; BST apunta al original;
cola contiene RECIBIDAS y canceladas aun no descartadas; heap contiene todas y
solo las PENDIENTES, una vez cada una; padre con prioridad mayor o igual a hijos;
ASIGNADAS y RESUELTAS del grafo conservan ruta; las RESUELTAS por aula pueden cerrarse sin una ruta configurada. `validarConsistencia()` verifica estas
condiciones en pruebas y no se ejecuta en cada accion del menu.

## Complejidad

n = incidencias; p = pendientes; h = altura BST; V = zonas; k = resultados.

| Operacion | Tiempo | Espacio auxiliar |
| --- | --- | --- |
| Insertar al final de lista | O(1) | O(1) por nodo |
| Buscar por recorrido de lista | O(n) | O(1) |
| Encolar / desencolar | O(1) | O(1) por nodo |
| Insertar / buscar BST | O(h), peor O(n) | O(1), implementacion iterativa |
| Registrar (incluye validar ID e insertar BST) | O(h + longitud descripcion) | O(longitud descripcion) |
| Insertar heap | O(log p) amortizado | O(p) al ampliar arreglo |
| Extraer / retirar / cambiar prioridad heap | O(log p) | O(1) |
| Cambiar gravedad o cancelar por ID | O(h + log p) | O(1) |
| Apilar / desapilar | O(1) | O(1) por nodo |
| Deshacer | O(h + log p) | O(1) |
| Dijkstra con matriz | O(V^2) | O(V) |
| Asignar | O(h + V^2 + log p) | O(V) |
| Proximos k sin modificar heap | O(p + k log p) | O(p) |
| Recorrido/altura BST | O(n) | O(h) por recursion |
| Validacion global de diagnostico | O(n^2 + n*h + V^2) | O(h) |

La ampliacion geometrica del arreglo del heap cuesta O(p) en esa insercion
particular; por eso la insercion se expresa como amortizada. Clasificar puede
ademas descartar c IDs cancelados y hacer c busquedas BST. El espacio total es
O(n + p + q + u + V^2), con q IDs en cola y u correcciones en pila. El BST no se
autobalancea; las inserciones ordenadas lo degeneran. Altura, inorden y validacion
del BST son recursivos: un arbol extremadamente grande y degenerado puede agotar
la pila de llamadas. Su destructor es iterativo.


## Vista visual y exportación

La consola conserva la lógica de negocio. `MapaVisual.cpp` exporta una instantánea
HTML autosuficiente con JSON escapado y la ilustracion generada incorporada.
`MapaPlantilla.inc` contiene la interfaz; `MapaCampusLimpio.inc`, los fragmentos
base64 del PNG generado. No se requiere un servidor ni se abre un puerto.

Las referencias de la foto (1–36), los ID del catálogo (1–205) y los nodos del
grafo (0–7) son identificadores independientes. Una incidencia puede vincularse
a una referencia o a un lugar del catálogo; elegir uno retira el otro.
La posición visual no modifica los cálculos de Dijkstra.

## Costos de la vista opcional

El HTML incorpora imagen y catalogo al abrir el mapa. Las operaciones posteriores solo publican el estado JSON como script local, con reemplazo atomico. Esa escritura recorre las n incidencias, sin volver a incorporar imagen ni catalogo. Las complejidades de las estructuras de la tabla
anterior describen el núcleo; la exportación agrega O(n + B) tiempo y tamaño
de salida, con B correspondiente a los recursos incorporados.

## Límites del modelo

Los registros permanecen en memoria hasta cerrar el programa. El HTML final
es una instantánea de consulta y no un archivo de recuperación. El BST es
convencional, sin balanceo automático; sus recorridos recursivos consumen O(h)
de pila. El grafo de ocho nodos corresponde a la consigna y no representa
una red peatonal medida del campus real.

## Registro simplificado por bloque y aula

`registrarAula` valida bloque, aula, ID y gravedad antes de crear el registro.
La gravedad solicitada se guarda mientras el ID atraviesa la cola FIFO; cuando
llega al frente, la clasificación automática fija la gravedad y lo inserta en
el heap. Una recibida antigua sin gravedad no se salta. Las operaciones originales permanecen verificadas por la suite del núcleo.

El valor interno `zona = -1` identifica un reporte por bloque/aula que todavía
no tiene correspondencia con el grafo. Se admite solo con ambos campos válidos.
La asignación lo rechaza sin extraerlo del heap, hasta configurar sus rutas
con el nuevo mapa. Bloque y aula se exportan como JSON escapado y no se usan
como coordenadas sobre el plano anterior.

## Catalogo docente y vista por planta

Cada ubicacion conserva una marca `docente` segun `cat-classrooms` en la fuente.
Se publican 122 entradas de esa categoria, 72 con la palabra Aula. El resto
incluye laboratorios, salas y talleres; no se interpreta como 122 aulas.
`buscarAulaCampus` reconoce codigos de sala y comprueba que pertenezcan al
bloque indicado. El alta vincula el ID del catalogo sin modificar el grafo.
La interfaz filtra por bloque y planta y presenta tarjetas de espacios; no
reconstruye habitaciones o pasillos interiores a partir de la foto exterior.

El fondo incorporado es la ilustracion IA generada a partir del plano original. Los anclajes de bloque son aproximados, no
coordenadas de aula. La seleccion del catalogo no equivale a una medicion
geografica y no produce tiempos de recorrido reales.


## Mapa de consola

`SistemaAlerta360::mostrarMapaConsola` pasa su lista como referencia constante al renderizador. El renderizador cuenta las incidencias activas (recibidas, pendientes y asignadas), agrupa por bloque y muestra el detalle en orden de ingreso. Resueltas y canceladas conservan su ficha en el historial.

Una ubicacion del catalogo elegida explicitamente prevalece sobre el bloque ingresado. Las referencias del plano sin correspondencia de bloque se listan sin inventar una posicion. La vista no modifica el heap, el BST, la cola ni los estados. Su recorrido cuesta O(n) con un catalogo fijo de 205 entradas; los seis contadores requieren O(1) memoria auxiliar. No usa HTML, imagenes incorporadas, APIs de apertura del navegador ni bibliotecas externas.

La consola tiene un unico menu principal de cinco opciones y una decision breve de estado, sin menu alternativo. Los caracteres del esquema son ASCII y los nombres del catalogo se imprimen en UTF-8.


## Fondo y actualizacion del mapa

`MapaVisual` incorpora exclusivamente `MapaCampusLimpio.inc`, que codifica el PNG `datos/campus-upsa-vista-limpia.png` en literales cortos compatibles con MSVC. La imagen original se mantiene como fuente en datos, fuera del ejecutable. La plantilla presenta bloques, aulas e incidencias sobre la ilustracion, con controles avanzados plegados.

La opcion 3 abre el mapa; registrar o cancelar con el mapa activo actualiza el HTML de forma atomica. --visual abre esa vista al iniciar. El renderizador de texto se conserva como componente verificado del nucleo, sin agregar acciones al menu. Los datos de ubicacion no alteran las rutas del grafo.


## Consola de cinco opciones

El menu ofrece registrar, listar, abrir mapa, actualizar estado y salir. Actualizar estado pide ID y una decision breve: resuelta, cancelada o volver. No hay un menu academico separado. La lista simple recorre la lista propietaria sin modificarla; cada linea muestra ID, bloque, aula, gravedad y estado. El alta y la cancelacion mantienen las reglas del coordinador. Las operaciones adicionales de las estructuras siguen disponibles en el nucleo y se comprueban en las 33 pruebas.


## Sincronizacion sin recarga

`guardarActualizacionMapa` genera el archivo hermano `.html.datos.js` con estado de sesion y datos del sistema. Los datos se escapan con el serializador existente; se escribe primero un temporal y se reemplaza atomicamente. No hay un servidor ni lecturas de las estructuras desde otro hilo.

La pagina carga ese script local cada 750 ms con una URL sin cache. Esto funciona con archivos locales sin usar fetch. El callback valida el paquete y solo redibuja si cambio el estado. Conserva las variables de zoom, seleccion y filtros, y restaura desplazamientos y foco. Las consultas son seriales, tienen limite de espera y reintentan los errores. El cierre normal publica activa=false antes de liberar los registros; la pagina conserva los datos finales. El boton Actualizar tambien consulta datos, sin recargar HTML.

La exportacion completa cuesta O(n+B), con B imagen y catalogo; la actualizacion posterior cuesta O(n) respecto del numero de registros y su texto. No se repite la exportacion de la imagen en cada operacion.


## Resolucion por aula

`marcarResuelta` permite cerrar una PENDIENTE registrada por bloque y aula (zona=-1): la retira del heap y conserva sus datos en la lista y el BST. No inventa una ruta. Si ya esta ASIGNADA, delega en la transicion `resolver` del grafo, que mantiene sus reglas originales. Una RESUELTA o CANCELADA no puede cerrarse de nuevo; las correcciones previas se descartan al intentar deshacer sobre un registro cerrado.

La validacion distingue las resueltas del grafo, con ruta registrada, de las resueltas por aula sin ruta. Actualizar el estado publica los mismos datos ligeros del mapa; la vista de activas excluye ambos tipos de cierre y el filtro Todas permite consultar el historial.
