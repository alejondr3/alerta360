"""Comprueba el menu publico sin abrir ventanas ni generar salidas versionadas."""
from pathlib import Path
import subprocess
import re
import sys

base=Path(__file__).resolve().parent.parent
candidatos=[Path(sys.argv[1]).resolve()] if len(sys.argv)>1 else [
    base/'build/Debug/alerta360.exe',base/'build/alerta360.exe',
    base/'build/alerta360',base/'alerta360.exe',base/'alerta360']
exe=next((p for p in candidatos if p.is_file()),None)
assert exe is not None,'No se encontro el ejecutable; compile el proyecto primero.'
menu='1 Registrar incidencia\n2 Ver incidencias\n3 Ver mapa\n4 Actualizar estado\n0 Salir'

def ejecutar(data):
    r=subprocess.run([str(exe)],input=data,capture_output=True,encoding='utf-8',cwd=base,timeout=20)
    assert r.returncode==0 and not r.stderr,r.stderr
    bloques=re.findall(r'=== ALERTA360 ===\n(.*?)Opcion:',r.stdout,re.S)
    assert bloques and all(b.strip()==menu for b in bloques),'El menu debe tener exactamente cinco opciones.'
    assert 'Mas opciones' not in r.stdout
    return r.stdout

registro=ejecutar((base/'pruebas/entrada_registro.txt').read_text(encoding='utf-8'))
assert 'Incidencia #101 registrada.' in registro
assert '#101 | Bloque D | Aula 203 | Gravedad 5 | PENDIENTE' in registro
assert 'Cancelada 101' in registro and '| CANCELADA' in registro
assert registro.count('Bloque: ')==1 and registro.count('Aula: ')==1
assert registro.count('ID de incidencia: ')==2 and registro.count('Gravedad (1-5): ')==1
aulas=ejecutar((base/'pruebas/entrada_aulas.txt').read_text(encoding='utf-8'))
assert '#801 | Bloque D | Aula D-203' in aulas and '#802 | Bloque E | Aula 999' in aulas
assert aulas.count('Aula no verificada') == 1
assert aulas.index('Aula no verificada') > aulas.index('Incidencia #802 registrada.')
invalidas=ejecutar((base/'pruebas/entrada_invalidas.txt').read_text(encoding='utf-8'))
assert 'Entrada invalida' in invalidas and 'El ID ya existe.' in invalidas and 'ID inexistente.' in invalidas
assert invalidas.count(' registrada.')==1
assert 'No hay incidencias registradas.' in ejecutar('2\n0\n')
resuelta=ejecutar('1\nD\n203\n301\n5\n4\n301\n1\n2\n4\n301\n2\n0\n')
assert 'Resuelta 301' in resuelta and '| RESUELTA' in resuelta
assert 'No se cancela una RESUELTA.' in resuelta
volver=ejecutar('1\nA\n108\n302\n3\n4\n302\n0\n2\n0\n')
assert '#302 | Bloque A | Aula 108 | Gravedad 3 | PENDIENTE' in volver
assert 'Cancelada 302' not in volver and 'Resuelta 302' not in volver

for data in ['', '1\nD\n203\n', '4\n']:
    texto=ejecutar(data)
    assert 'Fin de entrada.' in texto and 'Hasta luego.' in texto
    assert ' registrada.' not in texto
r=subprocess.run([str(exe),'--consigna'],capture_output=True,encoding='utf-8',timeout=20)
assert r.returncode==2,'No debe existir un menu alternativo con mas opciones.'
print('Menu de cinco opciones, registro, resolucion, cancelacion, volver, validaciones y EOF: OK')
