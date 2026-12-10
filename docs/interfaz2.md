# Interfaz 2: propuesta (2026-12-10)
Pedido de Jorge: que se vea más como un Nord Lead, que sea funcional, con el osciloscopio más chico, y con más detalle
en menús y distribución (comparado con InfeKt-FM1). Maqueta: `ui/prototipo2.html` (servirla con
`python3 -m http.server` desde la raíz; `?captura=home`, `?captura=hoja`… da las capturas). El firmware no se ha tocado.

## Decisión (2026-12-10)
Jorge eligió **C · Lectura** y la afinó en dos rondas, ya aplicadas en la maqueta:
- **Display de LEDs más grande:** los 3 dígitos pasan de 9 × 15 a 15 × 28 px, en marco oscuro. La cabecera crece de 26
  a 40 filas; el nombre va al lado y debajo, en una línea, banco, tempo, octava, MIDI y PLAY/STOP.
- **La placa gris lavanda del panel del Nerd Lead** (la de `Sinte AI/ui/estilo.css`: placa `#cacbe0`, franja
  `#9094bb`, serigrafía `#2b2833`): las perillas viven en esa placa, no sobre el rojo. La franja de arriba lleva el
  título o las pestañas en minúsculas; la pestaña activa es del color de la placa y se une a ella.
- **Perillas como las del panel:** tapa negra con brillo, raya blanca, 11 marcas serigrafiadas y arco rojo desde el
  cero hasta el valor (dorado en el tramo de Morph). El nombre va debajo en pastilla lavanda y el valor en negro.
  Los interruptores son botones de goma negros con su LED encima.
- **Dibujos serigrafiados que explican cada control:** la forma ADSR con la etapa marcada en grueso sobre Attack,
  Decay, Sustain y Release (y AD en la envolvente de modulación); la forma de onda elegida sobre Wave; la curva del
  filtro elegido sobre Type; curva con corte, pico de resonancia, seno para las velocidades, escalón para Glide,
  sierras apiladas para Unison, barras que decaen para Feedback, barras crecientes para Velocity, etc. Los extremos de
  la escala van a los lados de la perilla: `-60 / +60`, `- / +`, `dry / wet`, `dark / bright`, `off / full`.

- **Tercera ronda, legibilidad y gráficas (ideas tomadas de las pantallas de SHRUB, sin copiar su aspecto):**
  - Sin detalles de 1 px: las 11 marcas finas de cada perilla se cambian por una pista de 3 px a lo largo del
    recorrido, con el arco rojo del valor encima. Perillas de radio 17 (antes 14) y raya de 3 px.
  - Los dibujos van en trazo de 2 px y la etapa o el tramo que controla la perilla va en rojo (Attack: la subida).
  - Textos chicos de 10 px pasan a 12 px: pastillas, franja, subtítulo de la cabecera, título del bloque. Se quitó el
    pie con la ayuda de los controles. Los extremos de la escala van arriba de la perilla, en una fila: «dry → wet».
  - Gráficas de la pantalla negra: relleno degradado bajo la curva, halo oscuro, línea de 2 px y puntos blancos en los
    quiebres de las envolventes.
  - Osciloscopio de Inicio a todo el ancho (226 × 54): la onda que suena y tres ciclos anteriores en cintas que se
    alejan arriba a la derecha y se van apagando, como una tabla de ondas en 3D. La cinta de adelante lleva relleno
    degradado y halo. CPU, voces, MIDI y reloj pasan a una franja de 14 filas debajo.

Zonas de C para `ui.c`: cabecera 0-40, pantalla negra 42-104 (con la rueda de Morph junto al título del bloque),
franja 108-122, placa 122-237: dibujo o extremos +3, perilla centrada en +41 (radio 17, pista en r+3), pastilla +66,
valor +84. En Inicio: pantalla 42-114 (osciloscopio 226 × 54 y franja de estado en 98), franja de la placa en 118 con
los LEDs de los efectos y las cuatro perillas desde 130. Los dibujos son trazos de 2 px con `cv_line`/`cv_rect`, sin
bitmaps: una tabla de polilíneas de 25 × 10 px. El osciloscopio guarda 4 capturas de 64 muestras en int8 (256 B) y
cada cinta es un `cv_rect` vertical por columna más la línea; el relleno degradado son 3 tramos por columna.

**En el firmware (2026-12-10).** `firmware/ui.c` ya dibuja «Lectura». Diferencias con la maqueta: el osciloscopio guarda
4 capturas de 96 muestras (384 B), tomadas cada 33 ms desde un cruce por cero de `ondaViva`; las listas de más de cinco
opciones se ven como una ventana de cinco alrededor de la elegida, con flechas; los paneles conservan sus índices (0 Inicio,
22 secuenciador), así que las pruebas del simulador no cambian. `firmware/tests/pantallas.txt` saca una captura de cada
pantalla (27 tomas).

**Etiquetas legibles y dibujo cuidado (2026-12-10).** Se probó letra de 20 px, valores en azul y pestañas en cápsula
(commit e020cf6 y siguientes); Jorge prefirió la disposición original y pidió solo dos cosas: que las pastillas azules de los
nombres se lean (blanco sobre `C_BANDA` daba 2.7:1; ahora `C_BANDA` es RGB 80,86,142: 6:1, también en la franja de pestañas
y en STOP) y que las perillas y botones se vean hechos a mano, como Shrub. Las perillas, los botones de goma y los LEDs se
dibujan suavizados (`mezclar`, `disco_aa`, `disco_degradado`, `arco_aa`, `trazo_aa`, `rrect` en `ui.c`): arco de puntas
redondas, tapa con filo, falda y cara en degradado iluminadas desde arriba y un brillo; goma en degradado; LED redondo con
halo. Mismo tamaño y lugar que antes. Cada primitiva recorta sus filas a la franja que se dibuja.

**Todo alineado (2026-12-10).** Inicio tenía la pantalla 10 px más alta y la placa y las perillas 10 px más abajo que las
demás. Ahora todas las pantallas tienen el mismo alto (62 px; el osciloscopio de Inicio, 44), la franja en y = 108 y las
perillas, pastillas y valores en las mismas filas. Los efectos de la franja de Inicio se reparten según su ancho.

## Lo que comparten las tres direcciones
**Módulos y bloques.** Cada botón abre un módulo; sus bloques de 4 perillas se nombran en pestañas. Volver a pulsar el
botón, o girar SELECT, pasa al siguiente bloque (SELECT sigue de largo al módulo siguiente, como hoy).

| Botón | Pestañas (bloques de K1-K4) |
|---|---|
| HOME | Inicio: programa, CPU, voces, MIDI, reloj, FX encendidos, osciloscopio y PERFORM (Cutoff, Reso, Env Amt, Decay) |
| EDIT | OSC 1 · OSC 2 · MOD (Sync, Ring, Kbd Trk, Pulse W) · MIX (Osc 1, Osc 2, Noise, FM) · FILTER · FILT 2 |
| ENV | AMP (ADSR) · LEVEL (Velocity, Gain, **Volume**) · FILTER (ADSR) · MOD (A, D, Amount, Dest) |
| LFO | LFO 1 · LFO 2 |
| FX | DRIVE · CHORUS · DELAY (On, **Time, Feedback, Mix**) · DLY 2 (Sync, Free ms) · REVERB |
| ARP | ARP (On, Mode, Rate, Gate) · ARP 2 (Range, Sync, Free Hz) |
| GLO | VOICE (Mode, Octave, Glide, Auto) · UNISON (Unison, Morph Src) · **SETUP** (menú) |
| SEQ | Los 16 pasos (Step, Note, Gate, Tempo) |

Cambios frente a hoy: Volume pasa de GLO a ENV › LEVEL (es el nivel del programa); el bloque principal de DELAY junta
lo que más se mueve (Time, Feedback, Mix) y Sync y Free ms quedan en DLY 2. Los 76 parámetros siguen al alcance de
K1-K4 (la maqueta lo comprueba al cargar).

**Gramática de tres controles** (idea de InfeKt; código y aspecto propios):
- **SELECT** mueve: bloque, cursor de lista, menú o campo.
- **REC** abre o confirma en listas, menús y diálogos. Fuera de ellos sigue armando la grabación de pasos, como hoy.
- **HOME** regresa un nivel (cierra lista, menú o diálogo); desde un bloque va a Inicio.

**Atajos con SEL mantenido:** SEL + perilla = Morph (igual que hoy) · SEL + SELECT = salta de módulo · SEL + PRESET =
solo favoritos · SEL + REC = deshacer · SEL + HOME = pánico · SEL + ARP = HOLD · SEL + SAVE = volver al de fábrica, ahora
con confirmación (REC sí, HOME no).

**Pantallas nuevas:**
- **Lista al primer clic:** en una opción (onda, tipo, destino), el primer clic de la perilla abre la lista sin cambiar
  el valor; los siguientes eligen. Se cierra sola a los 1.8 s, con REC o con HOME.
- **Programas:** al girar PRESET el programa cambia al instante (como hoy) y aparece la lista con los vecinos y las
  estrellas; REC pone o quita la estrella. Se cierra sola.
- **Guardar:** SAVE abre el diálogo: nombre de 16 letras (K1 cursor, K2 letra), destino (K3 o PRESET), favorito (K4),
  SAVE/CANCEL con SELECT y REC. SAVE dos veces guarda en el mismo lugar, igual de rápido que hoy.
- **Setup** (GLO, tercera pestaña): MIDI Channel, Clock, Arp Hold, Key Velocity, Undo Last Edit, Compare Saved, Init
  Program, Factory Restore, Panic, About. MIDI Channel, Clock y Compare son nuevos en el firmware.

## Las tres direcciones
| | A · Panel | B · Pantalla | C · Lectura |
|---|---|---|---|
| Idea | La pantalla es una sección del frente: ventana de LEDs, dos hileras de perillas | Tabla: 4 filas con valor grande y barra | La aprobada en octubre, afinada |
| Nord | La más parecida: rojo, serigrafía blanca, LEDs, 7 segmentos grandes | Rojo solo en la cabecera | Rojo con perillas claras |
| Se ven | 8 controles (el bloque activo y su vecino, apagado) | 4 controles en 23 px + gráfica | 4 controles + dato grande |
| Opciones | Selector de LEDs si son ≤ 5; lista si son más | Lista desplegable | LEDs en la pantalla negra si son ≤ 5; lista si son más |
| Gráfica | Miniatura de 58 × 30 junto al nombre | Franja de 224 × 52 abajo | 104 × 64 en la pantalla negra |
| Osciloscopio | Solo en Inicio, 216 × 36 | Solo en Inicio, 146 × 52 | Solo en Inicio, 128 × 72 |
| Contra | Valores en 12 px; más dibujo (dos hileras) | Sin perillas dibujadas | Muestra menos a la vez |

Hoy la gráfica ocupa 220 × 74 en todas las páginas; en las tres propuestas se queda grande solo en Inicio.

## Qué cambiaría en `firmware/ui.c`
1. **Tablas:** `PANELES[]` + `FAMILIAS[]` pasan a `MODULOS[]` con sus `BLOQUES[]` (`tab`, `titulo`, `k[4]`, `grafica`,
   `destacado`). Se generan igual que hoy desde el mismo mapa (la maqueta ya lo tiene en `MODS`).
2. **Zonas de dibujo:** se cambian `dibujar_cabecera`, `dibujar_placa` y `dibujar_modulo` por las zonas de la dirección
   elegida, cada una con su bandera de sucio, dibujadas con `franjas()` como hoy (lienzo de 240 × 64, sin búfer
   de pantalla completa). En A: ventana (0-47), pestañas (48-63), hilera 1 (66-150) y hilera 2 (152-236). En B:
   cabecera, pestañas, una franja por fila y la gráfica. En C: cabecera, placa (28-100), pestañas y módulo. Girar una
   perilla solo vuelve a dibujar su celda y la lectura.
3. **Piezas nuevas de dibujo:** `led()`, `perilla()` con estilo oscuro o claro (la de hoy, sin pastilla), selector de
   LEDs, pestañas, lista emergente, filas de menú y la estrella (7 × 7 en rectángulos). Todo con `cv_rect`, `cv_line`
   y `cv_text`; sin fuentes nuevas (T, XS, S, B, M y L de Barlow; L solo mayúsculas y números).
4. **Estado de la interfaz:** `ui.lista` y su plazo, `ui.capa` (nada, programas, guardar, confirmar), cursor de menú,
   campo y cursor de Guardar, foto para deshacer (76 + 28 valores, unos 420 bytes en `.bss`).
5. **Entrada:** `entrada()` pasa a repartir por capa: lista › diálogo › menú › bloque. REC deja de ir directo a
   `ui.grabando` y solo arma la grabación cuando no hay capa abierta; HOME y SAVE con SEL ganan los atajos.
6. **Inicio:** CPU de `plat_cpu_pct()`, voces de `vocesVistas` y un contador de MIDI de entrada; los tres viven en
   `app.c`, que hoy trabaja la otra sesión: hay que leerlos desde ahí (o pedir un `app_estado()`), sin tocar el motor.

**Fuera de `ui.c` (para después, al aprobar):**
- **Nombres y favoritos:** no caben en `sonido_t` (424 bytes × 9 = 3,816 de 3,840 por sector) ni en `sonido_corto_t`
  (214 × 17 = 3,638; con 16 bytes más pasa de 3,840). Propuesta: una tabla aparte de 198 × 16 bytes más 25 bytes de
  estrellas junto a los ajustes, en el sector de `AJUSTES_FLASH` (unos 3,250 bytes de 3,840), respetando 0xF00-0xF07.
- **MIDI Channel y Clock** en Setup necesitan sus campos en `ajustes_t_app` y su lectura en `app.c`.
- **HOLD** del arpegiador: sostener las notas en `app.c` hasta soltarlo.

## Riesgos
- A dibuja ocho celdas en vez de cuatro: hay que medir cuadros por segundo con 8 voces (hoy, unos 30 con la onda en vivo).
- La lista al primer clic cambia la costumbre: un clic en una opción ya no cambia el valor. Se puede limitar a las opciones
  de más de 5 si molesta.
- La maqueta trae los 41 programas de `ui/datos.js`; el aparato tiene 198. El Morph del ejemplo (A03) es inventado para
  ver el anillo dorado.
