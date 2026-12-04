// Prueba el codigo de sincronizacion real sin abrir el navegador.
const fs=require('node:fs'),vm=require('node:vm'),assert=require('node:assert/strict'),path=require('node:path');
const plantilla=fs.readFileSync(path.join(__dirname,'../MapaPlantilla.inc'),'utf8');
assert(!plantilla.includes('window.location.reload'));
const codigo=plantilla.slice(plantilla.indexOf('let firmaDatos=')).split('</script>')[0];
let renders=0,seq=0;
const scripts=[],timers=new Map();
const elementos=Object.fromEntries(['map-viewport','incidents','room-grid','zones','sync'].map(id=>[id,{
    scrollLeft:42,scrollTop:88,scrollTo(x,y){this.scrollLeft=x;this.scrollTop=y;},textContent:''
}]));
const foco={isConnected:true,selectionStart:2,selectionEnd:5,focus(){this.restaurado=true;},setSelectionRange(a,b){this.rango=[a,b];}};
const sandbox={S:{incidencias:[]},sesionActiva:null,URL,Date,JSON,Array,
    window:{location:{href:'file:///C:/carpeta%20de%20prueba/mapa.html'}},
    document:{activeElement:foco,createElement(){return {remove(){this.eliminado=true;}};},head:{append(s){scripts.push(s);}}},
    $:id=>elementos[id],render(){renders++;Object.values(elementos).forEach(e=>{e.scrollLeft=0;e.scrollTop=0;});},
    setTimeout(fn,ms){const id=++seq;timers.set(id,{fn,ms});return id;},clearTimeout(id){timers.delete(id);}
};
vm.createContext(sandbox);vm.runInContext(codigo,sandbox);
assert.equal(scripts.length,1);
assert.equal(new URL(scripts[0].src).pathname,'/C:/carpeta%20de%20prueba/mapa.html.datos.js');
vm.runInContext('consultarDatos()',sandbox);assert.equal(scripts.length,1,'No superpone consultas');
const dato={activa:true,sistema:{incidencias:[{id:101,estado:'PENDIENTE'}]}};
sandbox.window.actualizarAlerta360(dato);
assert.equal(sandbox.S.incidencias[0].id,101);assert.equal(renders,1);
assert.equal(elementos['map-viewport'].scrollLeft,42);assert.equal(elementos['map-viewport'].scrollTop,88);
assert.deepEqual(foco.rango,[2,5]);assert(foco.restaurado);
sandbox.window.actualizarAlerta360(dato);assert.equal(renders,1,'No redibuja datos identicos');
scripts[0].onload();assert(scripts[0].eliminado);assert([...timers.values()].some(t=>t.ms===750));
vm.runInContext('consultarDatos()',sandbox);assert.equal(scripts.length,2);
scripts[1].onerror();assert.equal(elementos.sync.textContent,'Esperando datos de la consola…');
vm.runInContext('consultarDatos()',sandbox);assert.equal(scripts.length,3,'Reintenta despues de un error');
sandbox.window.actualizarAlerta360(dato);assert.equal(elementos.sync.textContent,'Actualización automática');
sandbox.window.actualizarAlerta360({activa:false,sistema:{incidencias:[{id:101,estado:'CANCELADA'}]}});
assert.equal(sandbox.S.incidencias[0].estado,'CANCELADA');assert.equal(sandbox.sesionActiva,false);assert.equal(renders,2);
sandbox.window.actualizarAlerta360({activa:true,sistema:{}});assert.equal(renders,2,'Ignora datos invalidos');
console.log('Sincronizacion sin recarga, consulta serial, reintento, cancelacion, cierre y preservacion de scroll/foco: OK');
