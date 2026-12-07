
<h1>GhostUnlock — Samsung Galaxy S23 Ultra (SM-S918U1, dm3q)</h1>

<p><strong>Método temporal de acceso root con el bootloader bloqueado</strong> para el Samsung Galaxy S23 Ultra estadounidense.</p>

<p>GhostUnlock es una adaptación de GhostLock / CVE-2026-43499 para el Samsung Galaxy S23 Ultra con Snapdragon 8 Gen 2.</p>

<blockquote>
<strong>IMPORTANTE:</strong> Este proyecto está diseñado específicamente para el modelo SM-S918U1 y la compilación de firmware S918U1UES8FZG1. No se garantiza la compatibilidad con otras versiones.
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
<tr><td>Procesador</td><td>Snapdragon 8 Gen 2</td></tr>
<tr><td>Plataforma</td><td>kalama</td></tr>
<tr><td>Sistema operativo</td><td>Android 16</td></tr>
<tr><td>Interfaz</td><td>One UI</td></tr>
<tr><td>Firmware</td><td>S918U1UES8FZG1</td></tr>
<tr><td>Parche de seguridad</td><td>2026-07-05</td></tr>
<tr><td>Kernel</td><td>5.15.189</td></tr>
<tr><td>Bootloader</td><td>Bloqueado</td></tr>
<tr><td>Acceso root</td><td>Temporal</td></tr>
</tbody>
</table>

<h2>Características</h2>

<ul>
<li>Acceso root temporal.</li>
<li>No requiere desbloquear el bootloader.</li>
<li>Compatibilidad específica con el firmware indicado.</li>
<li>Integración con KernelSU.</li>
<li>Verificación de privilegios root.</li>
<li>Mantiene el bootloader bloqueado.</li>
<li>No requiere modificar las particiones del dispositivo.</li>
</ul>

<h2>Estructura del proyecto</h2>

<table>
<thead>
<tr><th>Ruta</th><th>Descripción</th></tr>
</thead>
<tbody>
<tr><td><code>prebuilt/</code></td><td>Archivos precompilados del proyecto.</td></tr>
<tr><td><code>target/</code></td><td>Configuración específica del dispositivo.</td></tr>
<tr><td><code>evidence/</code></td><td>Documentación técnica y evidencias.</td></tr>
<tr><td><code>patches/</code></td><td>Modificaciones respecto al proyecto original.</td></tr>
<tr><td><code>scripts/</code></td><td>Scripts auxiliares.</td></tr>
</tbody>
</table>

<h3>Archivos principales</h3>

<ul>
<li><code>prebuilt/cve-2026-43499-app.so</code>: payload de explotación.</li>
<li><code>prebuilt/cve-2026-43499-root</code>: herramienta auxiliar y cliente.</li>
<li><code>target/target.h</code>: desplazamientos de memoria específicos.</li>
<li><code>target/p0_fingerprint.h</code>: tabla de identificación P0/KASLR.</li>
</ul>

<h2>Requisitos</h2>

<ul>
<li>Samsung Galaxy S23 Ultra SM-S918U1.</li>
<li>Firmware S918U1UES8FZG1.</li>
<li>Depuración USB activada.</li>
<li>Android Platform Tools (ADB).</li>
<li>KernelSU Manager.</li>
<li>Componentes compatibles de KernelSU.</li>
</ul>

<p>Repositorio de referencia:</p>

<p><a href="https://github.com/BuSung-dev/Root-My-Galaxy-Payloads">BuSung-dev/Root-My-Galaxy-Payloads</a></p>

<h2>Integración con KernelSU</h2>

<p>El proyecto contempla la integración de KernelSU mediante un mecanismo de carga posterior (<em>late-load</em>).</p>

<p>Samsung utiliza DEFEX Safeplace, un mecanismo de seguridad que puede bloquear la ejecución de determinados binarios desde el entorno de shell.</p>

<p>La adaptación incorpora modificaciones para facilitar la integración con KernelSU y permitir el acceso <code>su</code> desde la shell.</p>

<blockquote>
<strong>ADVERTENCIA:</strong> El acceso root y KernelSU son temporales. Ambos desaparecen después de reiniciar el dispositivo.
</blockquote>

<h2>Modificaciones respecto al proyecto original</h2>

<table>
<thead>
<tr><th>Archivo</th><th>Descripción</th></tr>
</thead>
<tbody>
<tr><td><code>0001-root-umh-publish-retry.patch</code></td><td>Incorpora reintentos y mecanismos de recuperación.</td></tr>
<tr><td><code>0002-su-daemon-late-load-args.patch</code></td><td>Modifica los argumentos de carga de KernelSU.</td></tr>
<tr><td><code>0003-target-makefile-stanza.patch</code></td><td>Incorpora la configuración de compilación para el dispositivo.</td></tr>
</tbody>
</table>

<h2>Advertencias importantes</h2>

<ul>
<li>Este proyecto utiliza una vulnerabilidad relacionada con la corrupción de memoria del kernel.</li>
<li>El resultado de la ejecución es probabilístico.</li>
<li>Un intento fallido puede dejar estados internos sin restaurar.</li>
<li>No se deben modificar ni instalar imágenes en las particiones del dispositivo.</li>
<li>El acceso root no permanece después de reiniciar.</li>
<li>SELinux puede permanecer temporalmente en modo permisivo.</li>
<li>Se recomienda utilizar exclusivamente en dispositivos propios.</li>
</ul>

<h2>Créditos y agradecimientos</h2>

<p>Este proyecto se basa en investigaciones y trabajos de otros desarrolladores.</p>

<ul>
<li><a href="https://github.com/BuSung-dev/Root-My-Galaxy-Payloads">BuSung-dev/Root-My-Galaxy-Payloads</a> — Motor principal, documentación y perfiles de referencia.</li>
<li><a href="https://github.com/NebuSec/CyberMeowfia">NebuSec/CyberMeowfia</a> — Investigación de CVE-2026-43499.</li>
<li><a href="https://github.com/tiann/KernelSU">tiann/KernelSU</a> — Diseño de integración de KernelSU.</li>
<li>Comunidad XDA y Reddit — Informes y evidencias relacionadas con los dispositivos dm2q/dm3q.</li>
</ul>

<p>Consulta el archivo <code>NOTICE</code> para obtener información completa sobre las atribuciones.</p>

<h2>Licencia</h2>

<p>Este proyecto utiliza la licencia <strong>Apache License 2.0</strong>, de acuerdo con los proyectos originales utilizados.</p>

<hr>

<p align="center">
<strong>GhostUnlock</strong><br>
Samsung Galaxy S23 Ultra — SM-S918U1<br>
<em>Temporary Root · Bootloader Locked</em>
</p>
