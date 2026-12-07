GhostUnlock — Samsung Galaxy S23 Ultra (SM-S918U1, dm3q)

GhostUnlock es un método de acceso root temporal para el Samsung Galaxy S23 Ultra estadounidense, que mantiene el bootloader bloqueado.

Está diseñado para el modelo SM-S918U1, equipado con Snapdragon 8 Gen 2, utilizando Android 16 original y One UI. Es compatible con la generación de firmware S918U1UES8FZG1, con parche de seguridad del 5 de julio de 2026.

Es una adaptación de GhostLock / CVE-2026-43499 para el Galaxy S23 Ultra estadounidense con Snapdragon.

Qué incluye el proyecto:
- prebuilt/cve-2026-43499-app.so: payload de explotación.
- prebuilt/cve-2026-43499-root: herramienta auxiliar y cliente.
- target/target.h: desplazamientos de memoria específicos.
- target/p0_fingerprint.h: tabla de identificación P0/KASLR.
- evidence/: información de estructuras y desplazamientos.
- patches/: modificaciones respecto al proyecto original.
- scripts/: scripts de ejecución, carga de KernelSU y verificación.

No se distribuye ningún firmware de Samsung ni componentes GPL de KernelSU.

Requisitos:
- Samsung SM-S918U1 con compilación S918U1UES8FZG1.
- Depuración USB activada.
- Android Platform Tools.
- KernelSU Manager APK.
- Componentes ksud y módulo correspondiente del repositorio BuSung-dev/Root-My-Galaxy-Payloads.

Inicio rápido:
El procedimiento pretende transferir los archivos necesarios mediante ADB, preparar permisos, ejecutar el mecanismo de explotación y comprobar los privilegios root y el estado de SELinux.

El éxito no está garantizado y depende de determinadas condiciones internas del kernel.

Obtener acceso su (KernelSU):
Samsung utiliza DEFEX Safeplace, que puede impedir la ejecución de determinados binarios ubicados en /data cuando se inician desde una shell.

El proyecto incorpora un mecanismo de carga posterior de KernelSU para evitar ese comportamiento y permitir que la shell pueda utilizar su.

Importante:
- No ejecutar ksud directamente desde una shell.
- La configuración de SELinux puede verse afectada.
- Si SELinux vuelve a activarse antes de completar la carga de KernelSU, será necesario reiniciar.
- Tanto el acceso root como KernelSU son temporales y desaparecen al reiniciar.

Cambios respecto al proyecto original:
- 0001-root-umh-publish-retry.patch: añade reintentos y mecanismos de recuperación.
- 0002-su-daemon-late-load-args.patch: modifica los argumentos de carga de KernelSU.
- 0003-target-makefile-stanza.patch: añade la configuración de compilación para el dispositivo.

Procedencia de los desplazamientos:
Los valores de target/target.h se obtuvieron de la imagen del kernel S918U1UES8FZG1 mediante kallsyms, BTF y desensamblado.

Advertencias:
- Es una vulnerabilidad que implica corrupción de memoria del kernel.
- Un intento fallido puede dejar estados internos sin restaurar.
- No modificar ni instalar imágenes en las particiones.
- El acceso root desaparece al reiniciar.
- SELinux permanece en modo permisivo hasta que KernelSU vuelve a aplicar sus restricciones.
- Utilizar únicamente en dispositivos propios.

Créditos:
- BuSung-dev/Root-My-Galaxy-Payloads.
- NebuSec/CyberMeowfia.
- tiann/KernelSU.
- Comunidad XDA y Reddit.

Licencia: Apache-2.0.
