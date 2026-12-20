Port del mod CR7 (Psych Engine) a x1uper/psxfunkin
====================================================
Copia el CONTENIDO de esta carpeta encima de la raiz del repo (sobrescribe los archivos modificados) y compila con `make` como siempre.

NUEVOS
 iso/characters/cr7/        sprites (PNG+txt) y cr7.json del personaje Cristiano
 iso/stages/stadio/         fondo del estadio (2 paginas 8bpp)
 iso/songs/cr7/             Inst/Voices .ogg, charts .json y events.json
 iso/songs/week2a.mus.txt   lista de canales XA (2 canciones + 2 null = 4 canales)
 src/stages/stadio.c/.h     escenario

MODIFICADOS (reemplazar)
 Makefile.tim, funkin.xml, iso/hud/hud1.png, iso/menu/hud1.png,
 src/psx/{audio.h,audio_def.h,stage.h,stage.c,stagedef_disc1.h}, src/menu/menu.c

AJUSTES POSIBLES
 - Velocidad de notas: campo "speed" (3.0) en iso/songs/cr7/cr7*.json
 - Tamano/posicion de Cristiano: "scale" y "camera_position" en cr7.json
 - Parallax/tamano del estadio: src/stages/stadio.c
 - Las partidas guardadas viejas no son compatibles (StageId_Max cambia)
 - Eventos Psych (Text, Flash Camera, Zoom...) y scripts Lua no se portaron
