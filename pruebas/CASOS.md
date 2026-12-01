# Pruebas de Alerta360

La suite incluye 32 escenarios y se ejecuta con `./alerta360 --pruebas` o CTest. El proceso devuelve 0 si pasan todos. El registro completo se imprime en consola; no se versionan copias de las salidas.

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

## Sesiones reproducibles

En PowerShell: `Get-Content pruebas/entrada_registro.txt | ./alerta360.exe`.

| Entrada | Modo | Cobertura |
| :--- | :--- | :--- |
| entrada_aceptacion.txt | --consigna | Casos academicos, rutas, estados y prioridad. |
| entrada_invalidas.txt | --consigna | Entradas incorrectas y operaciones rechazadas. |
| entrada_foto.txt | --consigna | Vinculacion de referencia de la fuente. |
| entrada_mapa.txt | --consigna | Vinculacion de lugar del catalogo. |
| entrada_registro.txt | Normal | Registro de cuatro campos y consulta. |
| entrada_aulas.txt | Normal | Reconocimiento y conservacion de aulas. |
| entrada_interfaz_simple.txt | Normal | Menu, correccion, deshacer y cancelacion. |
| entrada_consola.txt | Normal | Esquema opcional, aulas, detalle y cancelacion. |

Estas sesiones no abren mapas en el navegador. T32 verifica el HTML generado, imagen PNG unica, sustitucion de la instantanea y errores de escritura seguros. T25 comprueba que consultar el esquema de texto no cambie los datos.
