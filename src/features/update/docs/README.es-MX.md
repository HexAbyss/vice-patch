# update

[English](../README.md) · [Português (Brasil)](README.pt-BR.md) · [Português (Portugal)](README.pt-PT.md) · [Español (España)](README.es-ES.md) · **Español (México)** · [Français](README.fr-FR.md) · [Deutsch](README.de-DE.md) · [Italiano](README.it-IT.md) · [Polski](README.pl-PL.md) · [Русский](README.ru-RU.md) · [한국어](README.ko-KR.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

Ofrece una versión más nueva en una página de pantalla completa, la instala y muestra cómo salió. La verificación, la descarga y el reemplazo de archivos están en `src/shared/update/`; el funcionamiento completo está en [docs/UPDATING.md](../../../../docs/translations/es-MX/UPDATING.md).

## Cuándo aparece

El arranque del juego tiene dos bloques (`Feature::first`, ejecutados por `main.cpp`). El primero empieza cuando el juego ya arrancó (`shared/gamestart.cpp`: se muestra el componente de HUD de la apertura del juego) y contiene el actualizador (y el pad cursor, que solo oculta el puntero): busca una versión y, si la hay, muestra la página sobre la pantalla de título. El segundo bloque, que son todas las demás funciones (skip-start, Salir del juego), solo empieza cuando termina el primero: no hay actualización, el jugador eligió Más tarde o Seguir jugando, o la actualización terminó. Si el jugador cierra el juego, no se ejecuta nada más.

El orden importa porque el juego carga dos veces. La página aparece sobre la primera carga. La segunda, después de pasar la pantalla de título, tapa cualquier ventana nuestra que siga abierta, sea cual sea. Por eso nada puede pasar la pantalla de título mientras la página está abierta, y la página ya se fue cuando skip-start presiona su botón.

Si el jugador apagó la verificación (`updates=0` en la sección del propio mod en `hexabyss-update.ini`, `[Vice Patch]` con los filtros, que escribe la página Mods), `update::checksOff` lo dice antes que nada: `prefetch` no hace ninguna solicitud y `start` no inicia ninguna verificación, así que el primer bloque termina de inmediato.

La verificación en sí empieza antes: cuando se carga la DLL, `update::prefetch` descarga en segundo plano el manifiesto del propio mod. El juego tarda varios segundos en cargar, así que cuando empieza el primer bloque la respuesta ya está lista y el bloque solo espera su pausa de un segundo (los demás mods que traen el módulo se registran en ese tiempo). Si la descarga anticipada no obtuvo una respuesta válida (todavía sin red), la verificación lo descarga otra vez.

El segundo bloque no espera más de 15 segundos a una verificación que no ha respondido (sin red, GitHub lento): la página se omite en esa sesión y el juego sigue.

## La página

Un atardecer con siluetas de palmeras, dibujado por código a partir de dos máscaras (`src/shared/palms_data.cpp`), acomodado como la pantalla de guardado del juego: el título arriba a la izquierda, los mods a la izquierda, los detalles y las notas de versión del mod seleccionado a la derecha, las indicaciones abajo a la derecha. Es una ventana transparente sobre toda la ventana del juego que nunca toma el foco y mantiene oculta la entrada del juego mientras está abierta.

El cielo tarda unos cientos de milisegundos en dibujarse, así que se dibuja una vez por tamaño de ventana y luego se copia. Si alguna ventana queda encima de la página, esta vuelve a ponerse arriba y lo registra.

Pasos:

1. **Preguntar:** una fila por mod con la versión instalada y la nueva. Confirmar actualiza; atrás significa más tarde (no vuelve a preguntar durante un día).
2. **Actualizando:** mientras un mod se instala, su fila muestra la parte que ha llegado y una barra en la parte de abajo; un mod que espera su turno tiene un anillo hueco; un mod terminado tiene una palomita verde azulada y uno que falló, un signo de exclamación naranja. Los detalles de la derecha dicen lo mismo con palabras. La selección se puede mover entre mods en cualquier momento. Atrás oculta la página y la actualización sigue.
3. **Resultado:** "reinicia el juego para terminar", o que no se cambió nada. Cerrar el juego termina el juego (termina el proceso en cuanto su ventana desaparece, o después de 10 segundos), seguir jugando oculta la página. Después de una actualización que salió bien, una tercera indicación ofrece abrir el repositorio en el navegador para darle una estrella. Se ofrece una vez por mod: `star=1` en la sección del mod en `hexabyss-update.ini` evita que vuelva a aparecer.

## Idioma

La página empieza en el idioma del juego (la configuración del launcher, si no el de Windows, si no el que muestre el menú de pausa) y el jugador puede cambiarlo con una tira de pestañas abajo a la izquierda, al estilo de las barras de pestañas del juego: flechas izquierda y derecha, LB y RB (L1 y R1 en PlayStation), o un clic en una pestaña o en los botones de los extremos. Tiene los 13 idiomas que ofrece el launcher. La elección se guarda como `language=` en `hexabyss-update.ini` y es para las pantallas de los propios mods; la fila Salir del juego sigue el idioma del juego.

Los textos de la página están en `strings.cpp` (las traducciones son de este proyecto). Las notas de versión vienen del manifiesto, un texto por idioma cuando quien mantiene el mod los proporciona. Cada renglón puede empezar con `[new]`, `[better]`, `[fix]` o `[thanks]`; la página agrupa los renglones bajo esos títulos (los títulos están en `strings.cpp`), en ese orden, y omite los grupos vacíos. Ver docs/UPDATING.md.

`config.h` contiene el nombre, el repositorio, la versión y la llave pública. Si la DLL no se llama `VicePatch.dll`, las actualizaciones quedan apagadas.
