# Alerta360 · UPSA

Centro de incidencias técnicas en consola, C++20. El historial y las modificaciones del grafo duran una sesión. No requiere red, base de datos ni bibliotecas externas.

## Compilación y ejecución

Desde la carpeta del proyecto con GCC y una terminal UTF-8, ejecute

```sh
g++ -std=c++20 -Wall -Wextra -pedantic *.cpp -o alerta360
./alerta360
./alerta360 --pruebas
```

En Windows use PowerShell, `chcp 65001` y `./alerta360.exe`. También se puede usar `make` y `make test`.

## Menú

| Opción | Operación |
|---|---|
| 01 | Registrar ID positivo único, tipo (1 energía, 2 red, 3 equipo, 4 clima, 5 infraestructura, 6 otro), descripción de 10 a 120 caracteres, bloque UPSA, aula y zona del grafo 1–7. |
| 02 | Clasificar la primera recibida vigente con gravedad 1–5. El 5 es más urgente. |
| 03 | Cambiar gravedad por ID de una pendiente. |
| 04 | Deshacer la última corrección o descartarla si dejó de ser pendiente. |
| 05 | Asignar la más urgente, con preferencia por la más antigua en empate. Si no hay ruta permanece en espera. |
| 06 | Resolver por ID solo si está asignada. |
| 07 | Cancelar una recibida o pendiente. |
| 08 | Buscar por ID y consultar la ruta histórica cuando exista. |
| 09 | Ver historial en ambos sentidos, BST en orden, altura, totales y cinco próximas. |
| 10 | Consultar vías, cambiar minutos (1), cerrar (2), restaurar el último costo (3) o volver (0). Elegir dos extremos de una vía existente. |
| 11 | Abrir el mapa visual UPSA en el navegador. |
| 00 | Liberar estructuras, mostrar cantidades y salir. |

## Registro y mapa UPSA

Ejemplo de registro en la opción 01, una respuesta por línea, en este orden
\`\`\`text
101
2
Falla de conexion
D
203
2
\`\`\`

El bloque D y el aula 203 identifican el Laboratorio de Redes de la segunda planta. También se acepta D-203 en el campo de aula. El 0 permite cambiar de bloque o volver. El catálogo de referencia procede de maps.upsa.edu.bo y contiene 122 espacios docentes. El número final es la zona del ejercicio. Las zonas del PDF no tienen equivalencias oficiales por bloque. La opción 02 clasifica y la 05 calcula automáticamente la ruta del aviso con mayor prioridad.

Use la opción 11 o inicie con \`./alerta360 --visual\`. La ilustración generada a partir del plano de Postgrado UPSA señala posiciones aproximadas por bloque. Elija una incidencia asignada y pulse **Ver ruta en el grafo**. Los minutos pertenecen al ejercicio. El mapa se actualiza mientras funciona la consola. Para ver resueltas o canceladas seleccione Todas en Más opciones.

El mapa usa mapa_alerta360.html y mapa_alerta360.html.datos.js en la carpeta de ejecución. Manténgalos juntos y use una sesión por carpeta. Al cerrar queda una copia local de los últimos datos, que puede eliminarse. No se recupera al reiniciar.

## Grafo inicial

0 Central de soporte, 1 Biblioteca, 2 Laboratorios, 3 Coliseo, 4 Residencias, 5 Cafetería, 6 Centro de salud universitario, 7 Estadio.

| Vía | Minutos | Vía | Minutos | Vía | Minutos |
|---|---:|---|---:|---|---:|
|0–1|4|0–2|2|1–2|1|
|1–3|5|2–3|8|2–4|10|
|3–4|2|3–5|6|4–5|3|
|4–6|1|5–7|4|6–7|2|

El grafo es simétrico. La diagonal vale 0 y −1 indica ausencia o cierre. Desde 0 se llega a 3 en 8 minutos por 0–2–1–3 y a 7 en 13 por 0–2–1–3–4–6–7.

## Evidencia reproducible

T01–T10 comparten una sesión. T11–T24 preparan casos independientes. Las entradas programadas están en Pruebas.cpp y el registro con comprobaciones y operaciones en pruebas/resultados.txt. El código de salida es 0 si todas pasan.

En PowerShell reproduzca la sesión de aceptación con

```powershell
Get-Content pruebas/entrada_aceptacion.txt | ./alerta360.exe
```

En Linux use `./alerta360 < pruebas/entrada_aceptacion.txt`. Sustituya `aceptacion` por `invalidas` o `fin_entrada` para los otros casos. Cada archivo esperado contiene fragmentos que deben aparecer en la salida correspondiente. La redirección no imprime las teclas ingresadas.

En Linux con GCC o Clang se puede comprobar memoria con `cmake -S . -B build -DENABLE_SANITIZERS=ON`, `cmake --build build` y `ctest --test-dir build --output-on-failure`.
