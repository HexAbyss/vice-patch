# Agregar una fila al menú de pausa

[English](../../PAUSE-MENU-ROWS.md) · [Português (Brasil)](../pt-BR/PAUSE-MENU-ROWS.md) · [Português (Portugal)](../pt-PT/PAUSE-MENU-ROWS.md) · [Español (España)](../es-ES/PAUSE-MENU-ROWS.md) · **Español (México)** · [Français](../fr-FR/PAUSE-MENU-ROWS.md) · [Deutsch](../de-DE/PAUSE-MENU-ROWS.md) · [Italiano](../it-IT/PAUSE-MENU-ROWS.md) · [Polski](../pl-PL/PAUSE-MENU-ROWS.md) · [Русский](../ru-RU/PAUSE-MENU-ROWS.md) · [한국어](../ko-KR/PAUSE-MENU-ROWS.md) · [简体中文](../zh-CN/PAUSE-MENU-ROWS.md) · [繁體中文](../zh-TW/PAUSE-MENU-ROWS.md)

Cualquier mod puede agregar una fila a la lista de pausa del juego, y cada uno se escribe sin conocer a los demás. El juego no los coordina, así que filas que funcionan solas se pueden romper juntas: una etiqueta cae en la fila equivocada, dos filas se encienden a la vez, un clic abre la pantalla de otro mod. Vice Patch agrega sus filas (Mods y Salir del juego) como describe esta página, y siguen correctas cuando otros mods agregan filas antes o después. Si todos los mods siguen las mismas reglas, mods que nunca han oído unos de otros siguen siendo compatibles.

Las direcciones y desplazamientos de esta versión del juego están en [`src/shared/pausehook.cpp`](../../../src/shared/pausehook.cpp), que además es el ejemplo funcionando.

## Cómo arma el juego la lista

Cada vez que se abre el menú de pausa, el juego lee una descripción de diseño: seis filas (de Mapa a Ajustes), cada una con sus propios hijos, y al final un panel apilado oculto. Una función analizadora lee la descripción y un momento después se acoplan los widgets. La lista tiene un widget de fila por cada fila de la descripción.

Una fila se agrega copiando la descripción de la fila de Ajustes con la función de copia del propio juego y enlazando la copia en la descripción antes de que el analizador la lea. Entonces el juego construye, coloca y anima la copia como sus propias filas. Una copia empieza con tres cosas que son de Ajustes y hay que cambiar: un nombre, una etiqueta y un ícono.

## Reglas

1. Enlaza la copia después de la última fila, antes del panel apilado. Un lugar fijo como "la séptima fila" es donde todos los demás mods ponen también la suya. Por la misma razón, no exijas que la descripción tenga exactamente siete hijos: puede que ya estén las filas de otros mods.
2. Ponle a la copia un nombre que nadie más use. El juego encuentra el foco y los comandos de una fila por su nombre, y las copias de una misma descripción empiezan con el mismo nombre. Con dos nombres iguales, las dos filas se encienden juntas. El nombre es texto en un búfer que pertenece a la copia, así que sobrescribe sus dos últimos caracteres con `~` y una letra que ninguna otra fila de la descripción use. Lee antes sus nombres. Un dígito como `~1` es la primera opción de muchos mods, así que evita los dígitos.
3. Dale a la fila una etiqueta propia. La etiqueta es un hash que el juego busca en sus tablas de texto. Elige un hash fuera de las del juego y contéstalo en el hook de búsqueda de texto (Vice Patch usa `0x56504D00` más un número de ranura). Esa etiqueta es también la identidad de la fila: de ahí en adelante, la fila es la que la muestra.
4. Encuentra tu fila por lo que es, no por dónde está. La lista no siempre coincide fila por fila con la descripción, porque otros mods pueden agregar widgets directo a la lista después de acoplarla. Una copia recién acoplada todavía muestra la etiqueta de Ajustes, y la fila de Ajustes del propio juego va antes. Así que las filas agregadas son las últimas que todavía muestran la etiqueta de Ajustes. Ya etiquetada, reconoce la fila por su propia etiqueta.
5. Pon la etiqueta y el ícono después de que regrese la función original de acoplamiento. Los hooks instalados antes que el tuyo ya habrán hecho su trabajo, y lo que pongan en tu fila no se queda.
6. Toma Aceptar solo en tu fila. En el hook de comandos, revisa por la etiqueta que la fila seleccionada sea la tuya y deja pasar sin tocar cualquier otro comando. Lee la fila seleccionada de la memoria del juego (ver `pausemenu::selectedRow()`), no de dónde está el puntero.
7. No toques las filas que no agregaste. Ni etiqueta, ni ícono, ni nombre, ni acción en una fila que no es tuya.
8. Pon los hooks pensando en otros mods. Los mods arrancan juntos e interceptan las mismas funciones. Cuando la función ya empiece con un salto, encadénate a él: tu hook llama como original a lo que alcanza ese salto. Lee los primeros 8 bytes una vez, arma el trampolín a partir de esa copia y escribe el salto solo si los bytes siguen iguales (un compare-and-swap); si no, vuelve a empezar desde lo que haya. `hook::installOrChain` hace esto.
9. Si una revisión falla, no cambies nada. Cuando los bytes no son los esperados, o no se encuentran la lista o las filas, el menú de pausa se queda como lo hace el juego.

## Lo que sigue fuera de alcance

Un mod que elija su fila por un lugar fijo o reutilice un nombre puede romper las filas de los mods que hacen lo mismo. Seguir estas reglas mantiene tu fila correcta en esa compañía; no puede arreglar las de ellos.

## Revisar una fila

Abre el juego con tu mod y uno o más mods que agreguen filas. El orden en que los mods instalan sus hooks cambia de una ejecución a otra, así que ábrelo varias veces. Luego revisa, con teclado, mouse y control:

- cada fila muestra su propio texto e ícono;
- solo se enciende una barra de resaltado a la vez, y las flechas pasan por todas las filas;
- cada fila abre su propia pantalla, y la fila de Ajustes abre Ajustes;
- el registro de tu mod muestra los hooks instalados y ninguna falla.
