# Pruebas de Alerta360

La suite incluye 33 escenarios y se ejecuta con `./alerta360 --pruebas` o CTest. El proceso devuelve 0 si pasan todos. El registro completo se imprime en consola; no se versionan copias de las salidas.

| Caso | Verificacion |
| :--- | :--- |
| T01 | Registrar 101 zona 3, 102 zona 7 y 103 zona 2 |
| T02 | Clasificar FIFO con gravedades 5,5,3 |
| T03 | Cambiar gravedad de 103: 3 a 5 |
| T04 | Deshacer cambio de 103 |
| T05 | Asignar 101 con ruta de control |
| T06 | Resolver 101 dos veces |
| T07 | Cerrar 5-7 y 6-7; asignacion sin ruta |
| T08 | Restaurar 6-7 y asignar 102 |
| T09 | Cancelar 104 RECIBIDA y saltarla en cola |
| T10 | ID inexistente, cancelar resuelta y heap vacio |
| T11 | Validaciones y transiciones prohibidas |
| T12 | Cancelar desde heap y corregir prioridades repetidas |
| T13 | Pila vacia y correcciones de incidencias que ya no estan pendientes |
| T14 | Crecimiento del heap y consultas sin efectos secundarios |
| T15 | BST ascendente frente a insercion equilibrada |
| T16 | Origen a si mismo, aislamiento y validaciones del grafo |
| T17 | Ruta historica independiente de cambios posteriores |
| T18 | Limpieza explicita, reutilizacion y destruccion repetida |
| T19 | Empate defensivo de gravedad y secuencia en heap aislado |
| T20 | Costos grandes sin desbordamiento de int |
| T21 | FIFO con varias canceladas y deshacer una sola entrada por intento |
| T22 | Longitud UTF-8 y cambio de gravedad al mismo valor |
| T23 | Ubicacion exacta independiente de la zona del grafo |
| T24 | Exportacion segura y sin efectos sobre el sistema |
| T25 | Mapa de consola fiel al estado y sin efectos secundarios |
| T26 | Referencias 1-36 de la foto sin alterar estados ni prioridades |
| T27 | Registro de cuatro campos y clasificacion automatica |
| T28 | Validaciones del registro simplificado sin datos parciales |
| T29 | Registros nuevos respetan recibidas anteriores de la cola |
| T30 | Catalogo docente verificado por bloque y planta |
| T31 | Vinculacion automatica del aula sin nuevas preguntas |
| T32 | Mapa con imagen generada, actualizacion y errores de escritura |

| T33 | Resolver por aula conserva historial, heap y sincronizacion |

## Consola de cinco opciones

`python pruebas/verificar_menu.py` localiza el ejecutable compilado o acepta su ruta como argumento. Comprueba que cada menu tenga exactamente cinco acciones, con el selector breve de estado y sin modo alternativo; prueba registro de cuatro campos, listado breve, resolucion, cancelacion, volver sin cambios, ID duplicado, entradas invalidas y cierre seguro por fin de entrada.

Entradas disponibles: `entrada_registro.txt`, `entrada_aulas.txt` y `entrada_invalidas.txt`. Se reproducen sin argumentos, por ejemplo: `Get-Content pruebas/entrada_registro.txt | ./alerta360.exe`. No abren el navegador.

Los antiguos casos de aceptacion, rutas y operaciones avanzadas siguen cubiertos en `Pruebas.cpp`; las entradas que dependian de menus retirados fueron eliminadas. T25 verifica el renderizador de texto del nucleo; T32 verifica el mapa con imagen generada y la escritura segura del HTML.


## Sincronizacion del mapa

T32 comprueba que publicar una nueva incidencia deja el HTML byte por byte intacto y actualiza el archivo ligero sin imagenes. Tambien verifica cancelacion y cierre de sesion. `node pruebas/verificar_sincronizacion.cjs` ejecuta el sincronizador real en un entorno de prueba y comprueba actualizacion sin recarga, consultas seriales, reintentos, preservacion de desplazamientos y foco, datos identicos y cierre. No necesita abrir el navegador.
