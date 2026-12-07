
<h1>GhostUnlock — Samsung Galaxy S23 Ultra (SM-S918U1, dm3q)</h1>

<p><strong>Acceso root temporal con el bootloader bloqueado</strong> para el Samsung Galaxy S23 Ultra estadounidense.</p>

<p>Adaptación de GhostLock / CVE-2026-43499 para el Samsung Galaxy S23 Ultra estadounidense con Snapdragon 8 Gen 2.</p>

<blockquote>
<strong>IMPORTANTE:</strong> Este proyecto está diseñado para el modelo SM-S918U1 con firmware S918U1UES8FZG1, parche de seguridad 2026-07-05 y kernel 5.15.189-android13-8-33413713-abS918U1UES8FZG1.
</blockquote>

<hr>

<h2>Información del dispositivo</h2>

<table>
<thead>
<tr><th>Característica</th><th>Información</th></tr>
</thead>
<tbody>
<tr><td>Dispositivo</td><td>Samsung Galaxy S23 Ultra</td></tr>
<tr><td>Modelo</td><td>SM-S918U1</td></tr>
<tr><td>Identificador de dispositivo</td><td>dm3q</td></tr>
<tr><td>Procesador</td><td>Snapdragon 8 Gen 2</td></tr>
<tr><td>Plataforma</td><td>kalama</td></tr>
<tr><td>Sistema operativo</td><td>Android 16</td></tr>
<tr><td>Interfaz</td><td>One UI</td></tr>
<tr><td>Firmware</td><td>S918U1UES8FZG1</td></tr>
<tr><td>Parche de seguridad</td><td>2026-07-05</td></tr>
<tr><td>Versión del kernel</td><td>5.15.189</td></tr>
<tr><td>Identificador del kernel</td><td>android13-8-33413713-abS918U1UES8FZG1</td></tr>
<tr><td>Bootloader</td><td>Bloqueado</td></tr>
<tr><td>Acceso root</td><td>Temporal</td></tr>
</tbody>
</table>

<h2>Descripción técnica</h2>

<p>GhostUnlock es una adaptación de GhostLock / CVE-2026-43499 para el hardware Snapdragon del Galaxy S23 Ultra estadounidense.</p>

<p>La investigación original describe una cadena de técnicas que involucra mecanismos de memoria del kernel, recuperación de objetos, operaciones de escritura y lectura de memoria física e integración posterior con KernelSU.</p>

<p>La arquitectura documentada contempla las siguientes etapas:</p>

<ol>
<li>Identificación del desplazamiento KASLR mediante tracefs.</li>
<li>Preparación de estructuras de memoria del kernel.</li>
<li>Recuperación controlada de objetos SKB.</li>
<li>Interacción con componentes de la pila MCAST.</li>
<li>Uso de estructuras ashmem.</li>
<li>Integración con configfs.</li>
<li>Acceso a operaciones de lectura y escritura de memoria.</li>
<li>Integración con el mecanismo root usermode helper.</li>
<li>Carga posterior de KernelSU.</li>
<li>Verificación de privilegios y aplicación de las políticas de SELinux.</li>
</ol>

<p>La referencia de contexto de seguridad del proceso root helper es <code>uid=0, u:r:kernel:s0</code>.</p>

<h2>Bootloader y compatibilidad</h2>

<p>Los dispositivos Samsung Snapdragon vendidos en Estados Unidos presentan restricciones importantes para el desbloqueo del bootloader.</p>

<p>GhostUnlock está diseñado como una alternativa temporal que mantiene el bootloader bloqueado y no necesita modificar su estado.</p>

<p>La compatibilidad indicada corresponde exclusivamente a la compilación:</p>

<pre><code>S918U1UES8FZG1</code></pre>

<p>Otras compilaciones necesitan una validación independiente de sus desplazamientos y estructuras internas.</p>

<hr>

<h2>Contenido del proyecto</h2>

<table>
<thead>
<tr><th>Ruta</th><th>Descripción</th></tr>
</thead>
<tbody>
<tr>
<td><code>prebuilt/cve-2026-43499-app.so</code></td>
<td>Payload de explotación correspondiente a la compilación exacta. Está basado en el código original Apache-2.0 e incluye una modificación para los reintentos de publicación del root-UMH.</td>
</tr>
<tr>
<td><code>prebuilt/cve-2026-43499-root</code></td>
<td>Herramienta auxiliar, ejecutor y cliente. También incluye una modificación de ejecución compatible con DEFEX durante la carga posterior de KernelSU.</td>
</tr>
<tr>
<td><code>target/target.h</code></td>
<td>Desplazamientos específicos del dispositivo, con comentarios sobre la procedencia de cada valor.</td>
</tr>
<tr>
<td><code>target/p0_fingerprint.h</code></td>
<td>Tabla de huellas digitales P0/KASLR generada a partir de la imagen exacta del kernel.</td>
</tr>
<tr>
<td><code>evidence/</code></td>
<td>Distribuciones de estructuras derivadas de BTF y manifiesto de desplazamientos.</td>
</tr>
<tr>
<td><code>patches/</code></td>
<td>Las tres modificaciones adicionales incorporadas a esta adaptación.</td>
</tr>
<tr>
<td><code>scripts/</code></td>
<td>Scripts de ejecución, carga posterior de KernelSU y verificación.</td>
</tr>
</tbody>
</table>

<h3>Firmware y componentes distribuidos</h3>

<ul>
<li>No se distribuye ningún firmware de Samsung.</li>
<li>Los desplazamientos y las huellas digitales se obtuvieron de la imagen de arranque exacta S918U1UES8FZG1.</li>
<li>No se incluyen componentes GPL de KernelSU.</li>
<li>El módulo se carga durante la ejecución a partir de archivos obtenidos del repositorio original.</li>
</ul>

<h2>Requisitos</h2>

<ul>
<li>Samsung SM-S918U1 con compilación S918U1UES8FZG1.</li>
<li>Depuración USB activada.</li>
<li>Android Platform Tools.</li>
<li>KernelSU Manager en formato APK.</li>
<li>Componente <code>ksud</code> y módulo KernelSU correspondiente.</li>
</ul>

<p>Repositorio de componentes:</p>

<p><a href="https://github.com/BuSung-dev/Root-My-Galaxy-Payloads">BuSung-dev/Root-My-Galaxy-Payloads</a></p>

<p>La familia de compilación requerida para los componentes de KernelSU es:</p>

<pre><code>5.15.189-33413713</code></pre>

<p>Según la documentación original, se verificó la presencia de las importaciones de módulos necesarias en este kernel.</p>

<h2>Procedimiento y verificación</h2>

<p>El procedimiento original contempla la transferencia de archivos mediante ADB, la preparación de los permisos correspondientes, la ejecución del mecanismo de explotación y la comprobación del estado de privilegios.</p>

<p>También documenta la configuración de los tiempos de espera, el origen de la información KASLR y el registro de los resultados.</p>

<p>Los parámetros originales incluyen referencias a:</p>

<ul>
<li><code>SLIDE_SOURCE</code>: origen de la información del desplazamiento KASLR.</li>
<li><code>EXPLOIT_ATTEMPTS</code>: número de intentos configurados.</li>
<li><code>P0_ATTEMPT_TIMEOUT_SEC</code>: tiempo de espera de la etapa P0.</li>
<li><code>EXPLOIT_ATTEMPT_TIMEOUT_SEC</code>: tiempo de espera de la ejecución.</li>
</ul>

<h3>Verificación del acceso</h3>

<p>La documentación contempla comprobar los siguientes elementos:</p>

<ul>
<li>Identidad del usuario del proceso.</li>
<li>Disponibilidad de privilegios root.</li>
<li>Contexto de seguridad SELinux.</li>
<li>Estado de aplicación de las políticas SELinux.</li>
</ul>

<h2>Probabilidad de éxito y persistencia</h2>

<p>El éxito de la investigación es probabilístico.</p>

<p>El mecanismo root-UMH depende de condiciones de sincronización con elementos de trabajo reales del kernel.</p>

<p>Esta adaptación incorpora una modificación de reintentos con recuperación controlada. La versión original documentaba la interrupción después de un único intento.</p>

<p>La probabilidad de éxito puede variar dependiendo del estado del dispositivo y del momento en que se realiza la operación.</p>

<blockquote>
<strong>NOTA:</strong> El acceso root no es permanente. Tanto el mecanismo root como KernelSU desaparecen después de reiniciar el dispositivo.
</blockquote>

<h2>Integración con KernelSU</h2>

<h3>DEFEX Safeplace</h3>

<p>Samsung incorpora un mecanismo de seguridad denominado DEFEX Safeplace.</p>

<p>Este mecanismo puede impedir la ejecución de binarios ubicados en <code>/data</code> cuando se inician desde el entorno <code>sh</code>, incluso cuando el proceso dispone de privilegios root.</p>

<p>La adaptación incluye una ruta de carga posterior de KernelSU que contempla el uso de un espacio de nombres de montaje privado y un mecanismo de ejecución alternativo.</p>

<h3>Modificaciones de ejecución</h3>

<p>La adaptación también modifica los argumentos utilizados durante la integración de KernelSU.</p>

<p>En particular, sustituye el argumento <code>--ephemeral</code>, que no está soportado por las compilaciones de ksud distribuidas con este proyecto, por <code>--allow-shell</code>.</p>

<p>El objetivo es permitir que el dominio de shell pueda resolver y utilizar <code>su</code>.</p>

<h3>SELinux y seguridad</h3>

<p>El proceso de explotación puede dejar SELinux en modo permisivo temporalmente.</p>

<p>KernelSU vuelve a aplicar las restricciones de SELinux durante su integración.</p>

<blockquote>
<strong>ADVERTENCIA:</strong> No se debe asumir que SELinux permanece en modo enforcing durante todas las etapas del procedimiento. El estado de seguridad debe verificarse antes de utilizar el dispositivo normalmente.
</blockquote>

<p>El proyecto también documenta restricciones relacionadas con el socket del daemon y la ejecución de binarios desde el entorno de shell.</p>

<h2>Modificaciones respecto al proyecto original</h2>

<table>
<thead>
<tr><th>Parche</th><th>Motivo</th></tr>
</thead>
<tbody>
<tr>
<td><code>0001-root-umh-publish-retry.patch</code></td>
<td>El mecanismo de publicación de root-UMH podía entrar en conflicto con elementos de trabajo reales de system_unbound_wq. Esta modificación incorpora hasta ocho reintentos con recuperación controlada. Es una adaptación de la corrección PR #231 del proyecto original.</td>
</tr>
<tr>
<td><code>0002-su-daemon-late-load-args.patch</code></td>
<td>El argumento --ephemeral no está soportado por las compilaciones de ksud distribuidas. Se sustituye por --allow-shell para permitir el acceso su desde el dominio shell.</td>
</tr>
<tr>
<td><code>0003-target-makefile-stanza.patch</code></td>
<td>Incorpora la configuración de compilación para el nuevo objetivo de hardware y el mecanismo de escritura de la pila MCAST.</td>
</tr>
</tbody>
</table>

<h2>Procedencia de los desplazamientos</h2>

<p>Todos los valores de <code>target/target.h</code> se obtuvieron de la imagen exacta del kernel correspondiente a:</p>

<pre><code>S918U1UES8FZG1</code></pre>

<p>Las fuentes utilizadas para obtener estos valores incluyen:</p>

<ul>
<li>Símbolos kallsyms recuperados.</li>
<li>Información BTF (<code>vmlinux.btf</code>).</li>
<li>Desensamblado del kernel.</li>
</ul>

<h3>Comparación con dm2q</h3>

<p>El proyecto utiliza como referencia el perfil dm2q-S916BXXSAFZG1, previamente verificado en hardware y perteneciente a la misma familia de compilación del kernel.</p>

<p>Las diferencias documentadas incluyen:</p>

<table>
<thead>
<tr><th>Elemento</th><th>Información</th></tr>
</thead>
<tbody>
<tr><td><code>KMALLOC_CACHES</code></td><td>Diferencia de +0x500</td></tr>
<tr><td><code>ANON_PIPE_BUF_OPS</code></td><td>Diferencia de +0x500</td></tr>
<tr><td><code>ASHMEM_FOPS</code></td><td>Diferencia de +0x500</td></tr>
<tr><td><code>SLIDE_NFULNL_LOGGER_NAME</code></td><td>0x1d5e353</td></tr>
<tr><td><code>MCAST_WAITER_OFF</code></td><td>0x78</td></tr>
</tbody>
</table>

<p>Los siguientes elementos se documentan como idénticos entre las referencias:</p>

<ul>
<li>Secciones de texto del kernel.</li>
<li>Funciones de llamada de tracefs.</li>
<li>Estado de SELinux (<code>selinux_state</code>).</li>
<li>Desplazamientos de identificación del boot ID.</li>
<li>Distribuciones de estructuras internas.</li>
</ul>

<p>Las referencias de desensamblado incluyen:</p>

<ul>
<li><code>worker_thread+0x78</code></li>
<li><code>wait_for_vfork_done+0x44</code></li>
</ul>

<p>El desplazamiento <code>MCAST_WAITER_OFF 0x78</code> también cuenta con verificación mediante desensamblado.</p>

<h3>Documentación de procedencia</h3>

<p>Los comentarios completos sobre la procedencia de los valores se encuentran en:</p>

<ul>
<li><code>target/target.h</code>: comentarios de procedencia.</li>
<li><code>evidence/target.manifest.json</code>: procedencia individual de cada valor.</li>
</ul>

<h2>Advertencias</h2>

<ul>
<li>Se trata de una vulnerabilidad que implica corrupción de memoria del kernel.</li>
<li>Los desplazamientos se verifican automáticamente y el mecanismo está diseñado para detenerse cuando no coinciden.</li>
<li>Un intento fallido después de determinadas etapas puede dejar estados internos obsoletos.</li>
<li>La documentación original recomienda reiniciar entre intentos.</li>
<li>No se deben instalar imágenes ni modificar particiones.</li>
<li>El proyecto no necesita desbloquear el bootloader.</li>
<li>Ningún componente de acceso root permanece después de reiniciar.</li>
<li>SELinux puede permanecer temporalmente en modo permisivo hasta que KernelSU vuelve a aplicar sus restricciones.</li>
<li>Se recomienda utilizar exclusivamente en dispositivos propios.</li>
</ul>

<h2>Créditos</h2>

<ul>
<li>
<strong>BuSung-dev/Root-My-Galaxy-Payloads</strong><br>
<a href="https://github.com/BuSung-dev/Root-My-Galaxy-Payloads">Repositorio original</a><br>
Licencia Apache-2.0. Motor principal, documentación de ejecución y perfiles de referencia dm2q/dm3q verificados en hardware.
</li>

<li>
<strong>NebuSec/CyberMeowfia</strong><br>
<a href="https://github.com/NebuSec/CyberMeowfia">Repositorio original</a><br>
Investigación original de CVE-2026-43499. Licencia Apache-2.0.
</li>

<li>
<strong>tiann/KernelSU</strong><br>
<a href="https://github.com/tiann/KernelSU">Repositorio oficial</a><br>
Diseño de carga posterior. Los componentes del módulo GPL permanecen en el repositorio original.
</li>

<li>
<strong>Comunidad XDA y Reddit</strong><br>
Colaboradores que aportaron informes y evidencias de hardware relacionadas con dm2q/dm3q.
</li>
</ul>

<p>Consulta el archivo <code>NOTICE</code> para obtener el texto completo de atribución.</p>

<h2>Licencia</h2>

<p><strong>Apache License 2.0</strong></p>

<p>La licencia es la misma que utilizan los proyectos originales incorporados a esta adaptación.</p>

<hr>

<p align="center">
<strong>GhostUnlock</strong><br>
Samsung Galaxy S23 Ultra — SM-S918U1<br>
<em>Temporary Root · Bootloader Locked</em>
</p>
