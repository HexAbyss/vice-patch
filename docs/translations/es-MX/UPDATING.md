# Actualización

[English](../../UPDATING.md) · [Português (Brasil)](../pt-BR/UPDATING.md) · [Português (Portugal)](../pt-PT/UPDATING.md) · [Español (España)](../es-ES/UPDATING.md) · **Español (México)** · [Français](../fr-FR/UPDATING.md) · [Deutsch](../de-DE/UPDATING.md) · [Italiano](../it-IT/UPDATING.md) · [Polski](../pl-PL/UPDATING.md) · [Русский](../ru-RU/UPDATING.md) · [한국어](../ko-KR/UPDATING.md) · [简体中文](../zh-CN/UPDATING.md) · [繁體中文](../zh-TW/UPDATING.md)

A partir de la versión siguiente a 0.1.0-alpha, la DLL puede actualizarse desde dentro del juego. Pregunta antes y nunca reinicia el juego.

## Lo que ves

Cuando el juego arranca, la DLL busca una versión más nueva antes de que corra cualquier otra cosa del mod. El manifiesto se descarga en segundo plano mientras el juego carga, así que la página, cuando la hay, aparece en cuanto se muestra la apertura del juego. Si la hay, aparece una página de pantalla completa sobre la pantalla de título, con los mods que tienen actualización a la izquierda y los detalles y notas de versión del seleccionado a la derecha. Skip-start y las demás correcciones esperan tu respuesta:

- **Actualizar todo** descarga los archivos nuevos y los pone en su lugar. La fila de cada mod muestra una barra mientras se instala, luego una palomita o un signo de exclamación, y mientras tanto puedes moverte entre los mods. Al terminar, **Cerrar el juego** cierra el juego para que cargue la versión nueva, y **Seguir jugando** regresa al juego, que ya está cargado.
- **Más tarde** cierra la página y no vuelve a preguntar durante un día.

La página se maneja con teclado, control o mouse, y el juego no recibe ninguna entrada mientras está abierta. Abajo a la izquierda, una tira de pestañas de idioma (flechas izquierda y derecha, LB y RB en el control, o un clic) cambia el idioma de la página. Empieza en el idioma del juego, y la elección se recuerda.

Después de una actualización que salió bien, la página ofrece una vez abrir el repositorio en el navegador para que le des una estrella. No se marca nada a tu nombre: solo abre la página.

Los archivos se revisan antes de reemplazar nada, y si algo falla los archivos anteriores se quedan como estaban.

Para apagar todo esto, abre la página Mods desde el menú de pausa y apaga "Buscar al iniciar" en Actualizaciones. Aplica la próxima vez que abras el juego, y entonces no se hace ninguna solicitud: la verificación se omite antes de abrir cualquier conexión. El interruptor es `updates=0` en la sección `[Vice Patch]` de `hexabyss-update.ini`, junto con las demás elecciones del mod. Lo que elegiste (el idioma, el "más tarde" de cada mod, si se ofreció la estrella) se guarda en `hexabyss-update.ini` de la misma carpeta.

La única solicitud que se hace es a GitHub, así que GitHub ve tu dirección IP y un nombre de cliente genérico. No se envía nada más.

## Cómo funciona

1. La release más reciente del repositorio del mod tiene `update.json` (el manifiesto) y `update.json.sig`. El manifiesto contiene el nombre del mod, la versión, la etiqueta de la release, opcionalmente las notas de versión y, para cada archivo, su nombre, el adjunto de la release de donde sale, su SHA-256 y su tamaño. Las notas son un texto o un texto por idioma (hasta 16 idiomas, tan largo como permitan los 128 KiB del manifiesto); la página muestra el del idioma del jugador, si no el mismo idioma de otra región, si no inglés. Un renglón puede empezar con una marca que lo pone en una sección: `[new]` (Novedades), `[better]` (Mejoras), `[fix]` (Correcciones) o `[thanks]` (Agradecimientos). La propia página escribe los títulos de sección en el idioma del jugador, muestra solo las secciones que tienen renglones y se desplaza cuando las notas son largas (flechas, cruceta o stick, o la rueda del mouse). Un renglón sin marca se muestra como texto normal arriba de las secciones.
2. La DLL descarga ambos, verifica la firma con la llave pública que trae incorporada e ignora la release si no está firmada, no es de este mod o no es más nueva que la versión instalada.
3. Si se acepta, se descarga cada archivo y su tamaño y SHA-256 se comparan con el manifiesto.
4. En Windows una DLL cargada no se puede sobrescribir ni borrar, pero sí renombrar. Así que `VicePatch.dll` pasa a ser `VicePatch.dll.old`, el archivo nuevo toma el nombre y el `.old` se borra la próxima vez que abras el juego. Si algún paso falla, se deshacen los que ya se hicieron.

### Seguridad

- La firma es ECDSA P-256 sobre el SHA-256 del manifiesto, verificada con la criptografía del propio Windows. Apoderarse de la cuenta de GitHub no basta para distribuir una actualización: la llave privada está en la computadora del responsable, no en GitHub.
- Solo HTTPS, solo `github.com/<the mod's repository>/releases/`, solo nombres de archivo formados por letras, dígitos y `. _ -`, sin carpetas.
- Se ignora cualquier versión que no sea mayor que la instalada, así que un manifiesto viejo firmado no puede regresar a nadie a una versión anterior.
- Si se renombró la DLL, las actualizaciones quedan apagadas, porque la actualización dejaría una segunda copia junto a la renombrada.

### Varios mods

Los mods que traen este módulo se encuentran dentro del juego mediante un bloque de memoria con nombre (con el nombre del proceso). El primero en arrancar es el líder: revisa todos los mods registrados y muestra una sola página con todas las actualizaciones. Los demás solo se registran. Cada actualización se verifica con la llave del mod al que pertenece. El interruptor propio de un mod (`updates=0` en su sección de `hexabyss-update.ini`) evita que se revise ese mod. El líder hace la verificación por todos, así que si el interruptor del líder está apagado no se revisa nada en ese juego.

## Publicar una release (responsables)

Una sola vez: `powershell -File scripts\sign-update.ps1 -NewKey`. Guarda la llave privada en `%USERPROFILE%\update-key.json` (o en el archivo indicado en `UPDATE_KEY_FILE`, si está definida) e imprime la llave pública para `src/features/update/config.h`. Respalda la llave privada y mantenla fuera de cualquier repositorio. Si se pierde, las copias instaladas nunca más se podrán actualizar, porque solo confían en la llave pública anterior.

Para cada release:

1. Pon `kVersion` en `src/features/update/config.h` y ejecuta `build.bat`.
2. `powershell -File scripts\sign-update.ps1 -Name "Vice Patch" -Version <version> -Files build\dist\VicePatch.dll -Out dist`, agregando `-Notes` para las notas de versión: un texto, o `@{ en = '...'; 'pt-BR' = '...' }` para uno por idioma. Una tabla de textos solo funciona cuando el script se ejecuta desde una consola de PowerShell (`.\scripts\sign-update.ps1 ...`), no mediante `powershell -File`, que la convierte en una cadena.
3. Crea `VicePatch.zip` como antes.
4. Crea la release con la etiqueta `v<version>` y sube `VicePatch.zip`, `update.json`, `update.json.sig` y `VicePatch.dll.upd`.

La release no se debe marcar como prerelease: el "latest" de GitHub se las salta, y la DLL lee `releases/latest`.

## Agregar el módulo a otro mod

Copia `src/shared/update/`, llama a `update::start` con el nombre del mod, su repositorio, versión, carpeta, lista de archivos y llave pública (desde el hook `start` del mod, ya que arrancó el juego) y maneja la página desde el ciclo del propio mod (ver `src/features/update/update_feature.cpp`). El módulo no dibuja nada. Solo se muestra la página del líder, así que los demás mods no necesitan pantalla propia.

## Verificaciones

`test.bat` compila y ejecuta `tests\update_test.cpp`: versiones, el lector de JSON, hashes y firmas, intercambio de archivos incluida una DLL cargada, la reversa ante una falla, la elección del líder, la elección de notas de versión por idioma.

Para probar las pantallas en el juego sin una release, compila con `set CL=-DVP_UPDATE_FAKE` antes de `build.bat`. Esa compilación finge que dos mods tienen actualización, y la instalación tarda cinco segundos, con un éxito y una falla. Borra `hexabyss-update.ini` para volver a ver la página después de elegir Más tarde o después de que se ofreció la estrella.
