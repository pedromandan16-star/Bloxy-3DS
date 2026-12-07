# Bloxy 3DS – menú principal

Primera prueba: pantalla de inicio y menú con 4 botones (Jugar, Construir, Opciones, Salir).
Cruceta + A, o toca la pantalla inferior. B vuelve, START sale.

## Compilar con GitHub (lo más fácil, sin instalar nada)
1. Sube esta carpeta a un repositorio de GitHub.
2. En la pestaña **Actions**, abre la ejecución de "Compilar 3DS" y descarga el artefacto `bloxy-3ds`.
   Dentro están `bloques3ds.cia` (para instalar) y `bloques3ds.3dsx` (para el Homebrew Launcher).

## Compilar en tu PC
1. Instala devkitPro (https://devkitpro.org/wiki/Getting_Started) y el grupo `3ds-dev`.
2. Para el `.3dsx`, abre la terminal de devkitPro en esta carpeta y ejecuta `make`.
3. Para el `.cia` necesitas además `makerom` (Project_CTR) y `bannertool` en el PATH.
   Después ejecuta `make cia`.

## Instalar el .cia
Copia `bloques3ds.cia` a la SD, abre FBI → SD → elige el archivo → Install CIA.
(El QR de FBI necesita que el archivo esté en una dirección web accesible desde la consola;
con la SD es más simple.)

## Imágenes del CIA
`cia/make_assets.py` regenera el icono, el banner y el audio (silencio) con las letras de bloques.
Necesita Pillow (`pip install pillow`).
