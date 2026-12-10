// SPDX-License-Identifier: MPL-2.0
// Copyright (C) 2026 Jorge Conde
// La interfaz «Lectura» de ui/prototipo2.html (docs/interfaz2.md): chasis rojo con el display de LEDs grande y una pantalla
// negra con el dato grande y su gráfica; abajo, la placa gris lavanda del panel del Nerd Lead, con pestañas, perillas negras
// con arco rojo, dibujos serigrafiados que explican cada control y el nombre en pastilla. En HOME, un osciloscopio en 3D a
// todo el ancho. Solo se redibuja la zona que cambió (cabecera, pantalla, placa), por franjas de 64 filas.
#include "ui_datos.h"

#define C_ROJO     RGB (192, 48, 58)      // el chasis (el mismo de APP_SPLASH_RGB)
#define C_BLANCO   RGB (247, 243, 239)
#define C_PALIDO   RGB (244, 182, 177)
#define C_GRIS     RGB (160, 150, 154)
#define C_NEGRO    RGB (11, 7, 8)
#define C_MARCO    RGB (43, 40, 51)       // marco de las pantallas y filo de la placa
#define C_DISPLAY  RGB (22, 4, 5)
#define C_REJA     RGB (64, 18, 20)
#define C_SEG      RGB (255, 59, 40)
#define C_SEGOFF   RGB (36, 6, 6)
#define C_LED      RGB (255, 59, 40)
#define C_LEDOFF   RGB (90, 17, 21)
#define C_ORO      RGB (255, 192, 48)
// La placa gris lavanda del panel: placa, sombra, franja del título, serigrafía.
#define C_LAV      RGB (202, 203, 224)
#define C_LAV2     RGB (169, 170, 198)
#define C_LAV3     RGB (125, 127, 158)
#define C_BANDA    RGB (80, 86, 142)       // pastillas y franja: letra blanca a 6:1 (era 144,148,187: 2.7:1)
#define C_BANDA2   RGB (108, 114, 166)
#define C_SERIG    RGB (43, 40, 51)
// Perillas: arco del valor, pista del recorrido y tapa negra.
#define C_ARCO     RGB (232, 32, 26)
#define C_PISTA    RGB (165, 167, 196)
#define C_TAPA     RGB (30, 29, 33)
#define C_TAPA2    RGB (58, 57, 63)
// Gráficas: relleno degradado bajo la curva y halo; cintas del osciloscopio de adelante hacia atrás.
#define C_RELL1    RGB (38, 7, 6)
#define C_RELL2    RGB (66, 13, 8)
#define C_RELL3    RGB (122, 23, 14)
#define C_HALO     RGB (106, 21, 13)
static const uint16_t CAPA[4] = { RGB (255, 90, 60), RGB (176, 44, 27), RGB (124, 32, 21), RGB (85, 23, 15) };
static const uint16_t CINTA[4] = { 0, RGB (42, 8, 6), RGB (32, 6, 5), RGB (26, 5, 4) };
// La portada sigue con los de antes.
#define C_LAVANDA  C_LAV
#define C_VERDE    C_LED

enum { G_ONDA, G_OSC1, G_OSC2, G_MIXER, G_FILTRO, G_AENV, G_FENV, G_MENV, G_LFO1, G_LFO2, G_DRIVE, G_CHORUS, G_DELAY, G_REVERB, G_ARP, G_VOZ, G_MORPH, G_SEQ };
#define NINGUNO (-1)

// Un bloque de cuatro perillas: su título en la pantalla, su pestaña en la franja de la placa, la gráfica y el parámetro que la
// pantalla enseña cuando no se toca nada.
typedef struct { const char* titulo; const char* tab; int16_t k[4]; uint8_t grafica; int16_t destacado; } vista_t;

static const vista_t PANELES[] = {
    { "PERFORM",      "perform", { P_FILTRO_CORTE, P_FILTRO_RESO, P_FILTRO_ENV, P_AENV_D }, G_ONDA, NINGUNO },
    { "OSCILLATOR 1", "osc 1",   { P_OSC1_ONDA, P_OSC1_RANGO, P_OSC1_SEMI, P_OSC1_FINO }, G_OSC1, P_OSC1_SEMI },
    { "OSCILLATOR 2", "osc 2",   { P_OSC2_ONDA, P_OSC2_RANGO, P_OSC2_SEMI, P_OSC2_FINO }, G_OSC2, P_OSC2_SEMI },
    { "OSC MOD",      "mod",     { P_OSC_SYNC, P_OSC_RING, P_OSC2_TECLADO, P_OSC_PW }, G_OSC2, P_OSC_PW },
    { "MIXER",        "mix",     { P_MIX_OSC1, P_MIX_OSC2, P_MIX_RUIDO, P_OSC_FM }, G_MIXER, NINGUNO },
    { "FILTER",       "filter",  { P_FILTRO_TIPO, P_FILTRO_CORTE, P_FILTRO_RESO, P_FILTRO_ENV }, G_FILTRO, P_FILTRO_CORTE },
    { "FILTER MOD",   "filt 2",  { P_FILTRO_TECLADO, P_FILTRO_VEL, P_FILTRO_DIST, NINGUNO }, G_FILTRO, P_FILTRO_CORTE },
    { "AMP ENV",      "amp",     { P_AENV_A, P_AENV_D, P_AENV_S, P_AENV_R }, G_AENV, NINGUNO },
    { "AMP LEVEL",    "level",   { P_AMP_VEL, P_AMP_GAIN, P_VOLUMEN, NINGUNO }, G_AENV, NINGUNO },
    { "FILTER ENV",   "filter",  { P_FENV_A, P_FENV_D, P_FENV_S, P_FENV_R }, G_FENV, NINGUNO },
    { "MOD ENV",      "mod",     { P_MENV_ATAQUE, P_MENV_CAIDA, P_MENV_CANTIDAD, P_MENV_DESTINO }, G_MENV, NINGUNO },
    { "LFO 1",        "lfo 1",   { P_LFO1_ONDA, P_LFO1_VEL, P_LFO1_CANTIDAD, P_LFO1_DESTINO }, G_LFO1, P_LFO1_VEL },
    { "LFO 2",        "lfo 2",   { P_LFO2_VEL, P_LFO2_CANTIDAD, P_LFO2_DESTINO, NINGUNO }, G_LFO2, NINGUNO },
    { "DRIVE",        "drive",   { P_FX_DIST_ON, P_FX_DIST_DRIVE, P_FX_DIST_TONO, P_FX_DIST_MEZCLA }, G_DRIVE, P_FX_DIST_DRIVE },
    { "CHORUS",       "chorus",  { P_FX_CHORUS_ON, P_FX_CHORUS_VEL, P_FX_CHORUS_PROF, P_FX_CHORUS_MEZCLA }, G_CHORUS, P_FX_CHORUS_VEL },
    { "DELAY",        "delay",   { P_FX_DELAY_ON, P_FX_DELAY_DIV, P_FX_DELAY_FB, P_FX_DELAY_MEZCLA }, G_DELAY, P_FX_DELAY_DIV },
    { "DELAY TIME",   "dly 2",   { P_FX_DELAY_SYNC, P_FX_DELAY_MS, NINGUNO, NINGUNO }, G_DELAY, P_FX_DELAY_MS },
    { "REVERB",       "reverb",  { P_FX_REV_ON, P_FX_REV_TAM, P_FX_REV_AMORT, P_FX_REV_MEZCLA }, G_REVERB, P_FX_REV_TAM },
    { "ARPEGGIATOR",  "arp",     { P_ARP_ON, P_ARP_MODO, P_ARP_DIV, P_ARP_GATE }, G_ARP, P_ARP_DIV },
    { "ARP RANGE",    "arp 2",   { P_ARP_RANGO, P_ARP_SYNC, P_ARP_HZ, NINGUNO }, G_ARP, P_ARP_HZ },
    { "VOICE",        "voice",   { P_VOZ_MODO, P_OCTAVA, P_GLIDE, P_GLIDE_AUTO }, G_VOZ, P_GLIDE },
    { "UNISON",     "unison", { P_UNISON, P_MORPH_FUENTE, NINGUNO, NINGUNO }, G_MORPH, P_UNISON },
    { "SEQUENCER",    "sequencer", { NINGUNO, NINGUNO, NINGUNO, NINGUNO }, G_SEQ, NINGUNO },
};
#define N_PANELES ((int) (sizeof PANELES / sizeof PANELES[0]))

// Cada botón abre un módulo; volver a pulsarlo pasa a su siguiente panel (la siguiente pestaña).
static const struct { uint8_t boton, primero, cuantos; } FAMILIAS[] = {
    { B_HOME, 0, 1 }, { B_EDIT, 1, 6 }, { B_ENV, 7, 4 }, { B_LFO, 11, 2 }, { B_FX, 13, 5 }, { B_ARP, 18, 2 }, { B_GLO, 20, 2 }, { B_SEQ, 22, 1 },
};
#define N_FAMILIAS ((int) (sizeof FAMILIAS / sizeof FAMILIAS[0]))
#define PANEL_SEQ 22

// Zonas (docs/interfaz2.md): cabecera 0-40, pantalla negra 42-104 (HOME: 42-114), franja de la placa 108-122 (HOME: 118-131) y
// cuerpo de la placa con las cuatro columnas hasta 237.
#define H_CABECERA   40
#define Y_PANTALLA   42
#define H_PANTALLA   62
#define H_INICIO     H_PANTALLA            // Inicio, del mismo alto que las demás: la franja y las perillas no se mueven
#define Y_FRANJA     108
#define Y_FRANJA_INI Y_FRANJA
#define Y_CORTE      106                   // donde empieza la zona de la placa (la misma en todas)
#define Y_CORTE_INI  Y_CORTE
#define COL_X(i)     (34 + 57 * (i))      // centro de cada columna
#define COL_DIBUJO   3
#define COL_CY       41
#define COL_R        17
#define COL_PASTILLA 66
#define COL_VALOR    84
// La gráfica de la pantalla, a la derecha del dato grande.
#define X_GRAFICA    126
#define W_GRAFICA    104
// Osciloscopio de HOME: cuatro cintas, la de adelante y las tres capturas anteriores.
#define OSC_X        7
#define OSC_W        226
#define OSC_H        44
#define OSC_CAPAS    4
#define OSC_DX       12
#define OSC_DY       6
#define OSC_MUESTRAS 96                    // por captura, de dos en dos muestras del bloque

static struct
{
    uint32_t teclas, botones, avisoHasta, focoHasta, proximoOnda, midiHasta;
    uint8_t nota[NKEYS], sucio, sucioCab, sucioPlaca, sucioMod, recargar;
    int16_t foco;
    int panel, cursor, pasoVisto, bpmVisto;
    uint32_t tiempoVisto, estadoVisto, cambiosMidi, midiVisto;
    uint32_t introDesde, proximoIntro;   // la portada animada de los primeros segundos
    uint8_t intro;
    float introFase;                     // 0..1 a lo largo de la portada
    uint8_t grabando, focoSeq, editado;
    float rueda, par[P_NUM], mor[P_NUM];
    char aviso[24];
    int16_t trazo[W_GRAFICA], trazo2[W_GRAFICA];
    int16_t puntoX[3], puntoY[3];        // quiebres de las envolventes
    int nTrazo, nPuntos;
    int8_t captura[OSC_CAPAS][OSC_MUESTRAS];
    uint8_t capturaUltima;
    uint32_t cuadros, fps, marcaFps;
} ui;

// Senos y cosenos del recorrido de una perilla (-135° a +135°), en 120 pasos.
#define ARCO_PASOS 120
static float senoArco[ARCO_PASOS + 1], cosenoArco[ARCO_PASOS + 1];

// ---------- Texto ----------
static char* poner (char* d, const char* s) { while (*s) *d++ = *s++; *d = 0; return d; }

static char* poner_entero (char* d, int32_t v)
{
    char t[12];
    int n = 0;
    uint32_t u = (uint32_t) (v < 0 ? -v : v);
    do t[n++] = (char) ('0' + u % 10u); while ((u /= 10u) && n < 11);
    if (v < 0) *d++ = '-';
    while (n) *d++ = t[--n];
    *d = 0;
    return d;
}

static char* poner_decimal (char* d, float v, int decimales)
{
    const int32_t escala = decimales == 2 ? 100 : 10;
    const int32_t c = (int32_t) (fm_fabsf (v) * (float) escala + 0.5f);
    if (v < 0.0f && c) *d++ = '-';
    d = poner_entero (d, c / escala);
    *d++ = '.';
    int32_t f = c % escala;
    if (decimales == 2) *d++ = (char) ('0' + f / 10);
    *d++ = (char) ('0' + f % 10);
    *d = 0;
    return d;
}

static void texto_param (int id, char* d)
{
    const ui_param_t* p = &UI_PARAMS[id];
    const def_param_t* t = &TABLA_PARAMS[id];
    const float v = ui.par[id];
    if (p->tipo == UI_OPCION) { poner (d, p->opciones[(int) (v + 0.5f)]); return; }
    if (p->tipo == UI_BOOL) { poner (d, v > 0.5f ? "On" : "Off"); return; }
    if (p->unidad[0] == 's' && ! p->unidad[1])
    {
        if (v < 1.0f) poner (poner_entero (d, (int32_t) (v * 1000.0f + 0.5f)), " ms");
        else poner (poner_decimal (d, v, 2), " s");
        return;
    }
    if (p->unidad[0] == 'H')
    {
        if (v >= 1000.0f) poner (poner_decimal (d, v * 0.001f, 2), " kHz");
        else if (v < 10.0f) poner (poner_decimal (d, v, 2), " Hz");
        else poner (poner_entero (d, (int32_t) (v + 0.5f)), " Hz");
        return;
    }
    const int entero = t->paso > 0.0f || fm_fabsf (v) >= 10.0f || t->max - t->min >= 60.0f;
    char* e = entero ? poner_entero (d, (int32_t) (v + (v < 0.0f ? -0.5f : 0.5f))) : poner_decimal (d, v, 1);
    if (p->unidad[0] == '%') poner (e, "%");
    else if (p->unidad[0]) { *e++ = ' '; poner (e, p->unidad); }
}

static void centrado (const felucca_font_t* f, const char* s, int32_t cx, int32_t y, uint16_t k) { cv_text (cx - text_w (f, s) / 2, y, f, s, k); }
static void a_derecha (const felucca_font_t* f, const char* s, int32_t x, int32_t y, uint16_t k) { cv_text (x - text_w (f, s), y, f, s, k); }

// ---------- Piezas de dibujo ----------
static int redondo (float v) { return (int) (v + (v < 0.0f ? -0.5f : 0.5f)); }

static void disco (int cx, int cy, int r, uint16_t k)
{
    for (int y = -r; y <= r; ++y)
    {
        int w = 0;
        while ((w + 1) * (w + 1) + y * y <= r * r) ++w;
        cv_rect (cx - w, cy + y, 2 * w + 1, 1, k);
    }
}

// Línea de 2 px: los trazos de 1 px se pierden en la pantalla del FM-1.
static void linea2 (int x0, int y0, int x1, int y1, uint16_t k)
{
    const int dx = x1 - x0, dy = y1 - y0, ax = dx < 0 ? -dx : dx, ay = dy < 0 ? -dy : dy, n = ax > ay ? ax : (ay ? ay : 1);
    for (int i = 0; i <= n; ++i) cv_rect (x0 + redondo ((float) (dx * i) / (float) n), y0 + redondo ((float) (dy * i) / (float) n), 2, 2, k);
}

// ---------- Dibujo suavizado (antialiasing): bordes redondos y finos ----------
// Mezcla un color sobre el lienzo con cobertura a (0..256), en RGB565 (los tres canales a la vez, 5 bits de mezcla).
static inline void mezclar (int32_t x, int32_t y, uint16_t c, int a)
{
    if (a <= 0) return;
    y += cv_oy;
    if ((uint32_t) x >= cv_w || y < cv_y0 || y >= cv_y1) return;
    uint16_t* p = &cv_px[(uint32_t) y * cv_w + (uint32_t) x];
    if (a >= 248) { *p = swap16 (c); return; }
    const uint32_t d = swap16 (*p), a5 = (uint32_t) (a + 4) >> 3;
    const uint32_t ce = ((uint32_t) c | (uint32_t) c << 16) & 0x07E0F81Fu, de = (d | d << 16) & 0x07E0F81Fu;
    const uint32_t r = ((ce * a5 + de * (32u - a5)) >> 5) & 0x07E0F81Fu;
    *p = swap16 ((uint16_t) (r | r >> 16));
}

// Las filas a y b recortadas a la franja que se está dibujando (franjas() llama al dibujo una vez por franja: sin esto cada
// perilla se calcularía entera en todas).
static inline void recortar_filas (int* a, int* b)
{
    const int lo = (int) (cv_y0 - cv_oy), hi = (int) (cv_y1 - cv_oy) - 1;
    if (*a < lo) *a = lo;
    if (*b > hi) *b = hi;
}

// Cobertura de un píxel a distancia con signo d (negativa adentro) del borde.
static inline int cobertura (float d) { return d <= -0.5f ? 256 : d >= 0.5f ? 0 : (int) ((0.5f - d) * 256.0f); }

// Ángulo desde arriba, en sentido del reloj (radianes, -pi..pi): atan2 (x, -y) aproximado (error < 0.005).
static float angulo_arriba (float x, float y)
{
    const float ax = fm_fabsf (x), ay = fm_fabsf (y), mx = fm_maxf (ax, ay);
    if (mx < 1e-6f) return 0.0f;
    const float a = fm_minf (ax, ay) / mx, q = a * a;
    float r = ((-0.0464964749f * q + 0.15931422f) * q - 0.327622764f) * q * a + a;
    if (ax > ay) r = 1.57079637f - r;   // (con x horizontal y -y vertical: el ángulo crece hacia x)
    if (y > 0.0f) r = 3.14159274f - r;
    return x < 0.0f ? -r : r;
}

static void disco_aa (float cx, float cy, float r, uint16_t c, int alfa)
{
    const int x0 = (int) (cx - r - 1.0f), x1 = (int) (cx + r + 1.0f);
    int y0 = (int) (cy - r - 1.0f), y1 = (int) (cy + r + 1.0f);
    recortar_filas (&y0, &y1);
    for (int y = y0; y <= y1; ++y)
        for (int x = x0; x <= x1; ++x)
        {
            const float dx = (float) x + 0.5f - cx, dy = (float) y + 0.5f - cy;
            mezclar (x, y, c, cobertura (fm_sqrtf (dx * dx + dy * dy) - r) * alfa >> 8);
        }
}

// Disco con un degradado de arriba (a) a abajo (b), como una tapa iluminada desde arriba.
static uint16_t mezcla565 (uint16_t a, uint16_t b, float t)
{
    const int k = (int) (fm_clampf (t, 0.0f, 1.0f) * 32.0f + 0.5f);
    const uint32_t ae = ((uint32_t) a | (uint32_t) a << 16) & 0x07E0F81Fu, be = ((uint32_t) b | (uint32_t) b << 16) & 0x07E0F81Fu;
    const uint32_t r = ((ae * (uint32_t) (32 - k) + be * (uint32_t) k) >> 5) & 0x07E0F81Fu;
    return (uint16_t) (r | r >> 16);
}
static void disco_degradado (float cx, float cy, float r, uint16_t a, uint16_t b)
{
    const int x0 = (int) (cx - r - 1.0f), x1 = (int) (cx + r + 1.0f);
    int y0 = (int) (cy - r - 1.0f), y1 = (int) (cy + r + 1.0f);
    recortar_filas (&y0, &y1);
    for (int y = y0; y <= y1; ++y)
    {
        const float dy = (float) y + 0.5f - cy;
        const uint16_t c = mezcla565 (a, b, (dy + r) / (2.0f * r));
        for (int x = x0; x <= x1; ++x)
        {
            const float dx = (float) x + 0.5f - cx;
            mezclar (x, y, c, cobertura (fm_sqrtf (dx * dx + dy * dy) - r));
        }
    }
}

// Rectángulo con las esquinas redondeadas de radio r, bordes suavizados.
static void rrect (int x, int y, int w, int h, int r, uint16_t c)
{
    if (2 * r > h) r = h / 2;
    if (2 * r > w) r = w / 2;
    cv_rect (x + r, y, w - 2 * r, h, c);
    cv_rect (x, y + r, r, h - 2 * r, c);
    cv_rect (x + w - r, y + r, r, h - 2 * r, c);
    for (int j = 0; j < r; ++j)
        for (int i = 0; i < r; ++i)
        {
            const float dx = (float) (r - i) - 0.5f, dy = (float) (r - j) - 0.5f;
            const int a = cobertura (fm_sqrtf (dx * dx + dy * dy) - (float) r);
            mezclar (x + i, y + j, c, a);
            mezclar (x + w - 1 - i, y + j, c, a);
            mezclar (x + i, y + h - 1 - j, c, a);
            mezclar (x + w - 1 - i, y + h - 1 - j, c, a);
        }
}

// Trazo de grosor g entre dos puntos, con las puntas redondas.
static void trazo_aa (float x0, float y0, float x1, float y1, float g, uint16_t c)
{
    const float vx = x1 - x0, vy = y1 - y0, l2 = vx * vx + vy * vy + 1e-6f, m = g * 0.5f + 1.0f;
    const int ax = (int) (fm_minf (x0, x1) - m), bx = (int) (fm_maxf (x0, x1) + m);
    int ay = (int) (fm_minf (y0, y1) - m), by = (int) (fm_maxf (y0, y1) + m);
    recortar_filas (&ay, &by);
    for (int y = ay; y <= by; ++y)
        for (int x = ax; x <= bx; ++x)
        {
            const float px = (float) x + 0.5f - x0, py = (float) y + 0.5f - y0, t = fm_clampf ((px * vx + py * vy) / l2, 0.0f, 1.0f);
            const float ex = px - t * vx, ey = py - t * vy;
            mezclar (x, y, c, cobertura (fm_sqrtf (ex * ex + ey * ey) - g * 0.5f));
        }
}

// Arco de perilla de radio medio rm y grosor g, del tramo u0..u1 del recorrido (0 = -135°, 1 = +135°), puntas redondas.
static void arco_aa (float cx, float cy, float rm, float g, float u0, float u1, uint16_t c)
{
    if (u1 < u0) return;
    const float K = 4.71238898f, t0 = u0 * K - 2.35619449f, t1 = u1 * K - 2.35619449f;
    const float e0x = cx + rm * fm_sinf (t0), e0y = cy - rm * fm_cosf (t0), e1x = cx + rm * fm_sinf (t1), e1y = cy - rm * fm_cosf (t1);
    const int R = (int) (rm + g * 0.5f + 1.5f);
    int ya = (int) cy - R, yb = (int) cy + R;
    recortar_filas (&ya, &yb);
    for (int y = ya; y <= yb; ++y)
        for (int x = (int) cx - R; x <= (int) cx + R; ++x)
        {
            const float dx = (float) x + 0.5f - cx, dy = (float) y + 0.5f - cy, rho = fm_sqrtf (dx * dx + dy * dy);
            if (fm_fabsf (rho - rm) > g * 0.5f + 1.0f) continue;
            const float th = angulo_arriba (dx, dy);
            float d;
            if (th >= t0 && th <= t1) d = fm_fabsf (rho - rm) - g * 0.5f;
            else
            {
                const float ax = (float) x + 0.5f - e0x, ay = (float) y + 0.5f - e0y, bx = (float) x + 0.5f - e1x, by = (float) y + 0.5f - e1y;
                d = fm_sqrtf (fm_minf (ax * ax + ay * ay, bx * bx + by * by)) - g * 0.5f;
            }
            mezclar (x, y, c, cobertura (d));
        }
}

// LED redondo de diámetro t: aro negro, cuerpo con brillo arriba y, prendido, un halo suave alrededor.
static void led_ui (int x, int y, int prendido, int t)
{
    const float r = (float) t * 0.5f, cx = (float) x + r, cy = (float) y + r;
    if (prendido) disco_aa (cx, cy, r + 2.5f, C_LED, 70);
    disco_aa (cx, cy, r, C_NEGRO, 256);
    disco_aa (cx, cy, r - 1.0f, prendido ? C_LED : C_LEDOFF, 256);
    disco_aa (cx - r * 0.25f, cy - r * 0.3f, r * 0.38f, prendido ? RGB (255, 196, 186) : RGB (150, 60, 64), 150);
}

// Pastilla: un texto blanco sobre lavanda oscuro, con las esquinas redondeadas.
static void pastilla (int cx, int y, const char* t, uint16_t fondo, uint16_t letra, int minimo)
{
    int w = text_w (&FONT_XS, t) + 10;
    if (w < minimo) w = minimo;
    const int x = cx - w / 2;
    cv_rect (x + 1, y, w - 2, 15, fondo);
    cv_rect (x, y + 1, w, 13, fondo);
    centrado (&FONT_XS, t, cx, y, letra);
}

// ---------- Cabecera: display de LEDs de 3 dígitos, nombre, tempo, octava, MIDI y PLAY/STOP ----------
// 0-9, A (10) y b (11): A01…A99 y b01…b99, como en el panel del plugin.
static const char* const SEGMENTOS[12] = { "abcdef", "bc", "abged", "abgcd", "fgbc", "afgcd", "afgedc", "abc", "abcdefg", "abcdfg", "abcefg", "fgedc" };
static void digito (int i, int32_t x, int32_t y, int32_t a, int32_t h, int32_t t)
{
    const int32_t m = (h - t) / 2;
    const int32_t s[7][4] = { { x + t, y, a - 2 * t, t }, { x + a - t, y + t, t, m - t }, { x + a - t, y + m + t, t, h - m - 2 * t }, { x + t, y + h - t, a - 2 * t, t },
                              { x, y + m + t, t, h - m - 2 * t }, { x, y + t, t, m - t }, { x + t, y + m, a - 2 * t, t } };
    const char* on = SEGMENTOS[i];
    for (int k = 0; k < 7; ++k)
    {
        int prendido = 0;
        for (const char* c = on; *c; ++c) if (*c == 'a' + k) prendido = 1;
        cv_rect (s[k][0], s[k][1], s[k][2], s[k][3], prendido ? C_SEG : C_SEGOFF);
    }
}

static void dibujar_cabecera (void)
{
    cv_rect (4, 3, 68, 36, C_MARCO);
    cv_rect (6, 5, 64, 32, C_NEGRO);
    const uint32_t n = ajustes.programa % PROGRAMAS_POR_BANCO + 1u;
    digito (ajustes.programa < PROGRAMAS_POR_BANCO ? 10 : 11, 10, 7, 15, 28, 4);
    digito ((int) (n / 10u), 30, 7, 15, 28, 4);
    digito ((int) (n % 10u), 50, 7, 15, 28, 4);
    const int aviso = plat_ms() < ui.avisoHasta;
    const int32_t fin = cv_text (79, 4, &FONT_B, aviso ? ui.aviso : pocket_nombre_programa (ajustes.programa), C_BLANCO);
    if (ui.editado && ! aviso) cv_text (fin + 2, 4, &FONT_B, "*", C_BLANCO);
    char t[24], *d = t;
    d = poner_entero (d, (int32_t) (tempo_actual() + 0.5f));
    d = poner (d, " BPM   OCT ");
    if (ajustes.octava > 0) *d++ = '+';
    poner_entero (d, ajustes.octava);
    cv_text (79, 23, &FONT_XS, t, C_PALIDO);
    // Con reloj de afuera, un punto que parpadea en cada tiempo (blanco en el 1 del compás); después, el LED de MIDI.
    if (relojExterno)
    {
        const uint32_t p = pulsosSeq ? pulsosSeq - 1u : 0u;
        const int pulso = p % 24u < 6u, uno = p % 96u < 6u;
        cv_rect (164, 26, 7, 7, C_NEGRO);
        cv_rect (165, 27, 5, 5, pulso ? (uno ? C_BLANCO : C_SEG) : C_LEDOFF);
    }
    led_ui (176, 26, plat_ms() < ui.midiHasta, 7);
    // Estado del secuenciador, a la vista en todas las pantallas (el LED de PLAY no se ve en todos los aparatos).
    const int tocando = seqTocando && transporte;
    pastilla (213, 23, tocando ? "PLAY" : "STOP", tocando ? C_BLANCO : C_BANDA, tocando ? C_ROJO : C_BLANCO, 40);
}

// ---------- Gráficas: se calculan una vez y luego se dibujan franja por franja ----------
static void trazar_columna (int16_t* t, int w, int y, int h, int i, float v) { (void) w; t[i] = (int16_t) (y + h - 4 - (int32_t) (fm_clampf (v, 0.0f, 1.0f) * (float) (h - 7))); }

static float onda_osc (int o, float p, float pw)
{
    if (o == 0) return p;
    if (o == 1) return p >= 1.0f - pw ? 0.92f : 0.08f;
    if (o == 2) return p < 0.5f ? 2.0f * p : 2.0f - 2.0f * p;
    return 0.5f + 0.5f * fm_sinf (6.2831853f * p);
}

static float normal_de (int id) { return fm_clampf (pocket_a_normal (id, ui.par[id]), 0.0f, 1.0f); }

static void punto_en (int y, int w, int h, float u, float v)
{
    if (ui.nPuntos >= 3) return;
    ui.puntoX[ui.nPuntos] = (int16_t) (u * (float) w);
    ui.puntoY[ui.nPuntos] = (int16_t) (y + h - 4 - (int32_t) (fm_clampf (v, 0.0f, 1.0f) * (float) (h - 7)));
    ++ui.nPuntos;
}

static void calcular_grafica (int tipo, int y, int w, int h)
{
    const float* P = ui.par;
    ui.nTrazo = 0;
    ui.nPuntos = 0;
    switch (tipo)
    {
        case G_OSC1:
        case G_OSC2:
        {
            const int o = (int) (P[tipo == G_OSC1 ? P_OSC1_ONDA : P_OSC2_ONDA] + 0.5f), ruido = tipo == G_OSC2 && o == 3;
            uint32_t semilla = 7u;
            for (int i = 0; i < w; ++i)
            {
                float u = 3.0f * (float) i / (float) w;
                u -= (float) (int) u;
                semilla = semilla * 1664525u + 1013904223u;
                trazar_columna (ui.trazo, w, y, h, i, ruido ? (float) (semilla >> 24) / 255.0f : onda_osc (o, u, P[P_OSC_PW] * 0.01f));
            }
            ui.nTrazo = 1;
            break;
        }
        case G_FILTRO:
        {
            const int t = (int) (P[P_FILTRO_TIPO] + 0.5f);
            const float fc = fm_log2f (P[P_FILTRO_CORTE] / 20.0f) / 9.96578428f, q = P[P_FILTRO_RESO] * 0.01f;
            for (int i = 0; i < w; ++i)
            {
                const float u = (float) i / (float) w, d = (u - fc) * 9.0f, e = (u - fc) * 22.0f, pico = q * 0.42f * fm_expf (-e * e);
                const float lp1 = d < 0.0f ? 1.0f : fm_expf (-d * 0.45f), lp2 = d < 0.0f ? 1.0f : fm_expf (-d * 0.9f), hp = d > 0.0f ? 1.0f : fm_expf (d * 1.8f);
                float v;
                if (t == 0) v = 0.55f * lp1 + pico;
                else if (t == 1) v = 0.55f * lp2 + pico;
                else if (t == 2) v = 0.55f * hp + pico;
                else if (t == 3) v = 0.55f * (d < 0.0f ? 1.0f : fm_expf (-d * 0.675f)) * (d > 0.0f ? 1.0f : fm_expf (d * 1.5f)) + pico;
                else v = 0.55f * lp1 * (1.0f - fm_expf (-4.0f * d * d) * (1.0f - q)) + pico * 0.5f;
                trazar_columna (ui.trazo, w, y, h, i, v);
            }
            ui.nTrazo = 1;
            break;
        }
        case G_AENV:
        case G_FENV:
        {
            const int b = tipo == G_AENV ? P_AENV_A : P_FENV_A;
            const float a = normal_de (b) * 0.27f + 0.01f, d = normal_de (b + 1) * 0.27f + 0.01f, r = normal_de (b + 3) * 0.27f + 0.01f, s = P[b + 2] * 0.01f, sus = 1.0f - a - d - r;
            for (int i = 0; i < w; ++i)
            {
                const float u = (float) i / (float) w;
                trazar_columna (ui.trazo, w, y, h, i, u < a ? u / a : u < a + d ? s + (1.0f - s) * fm_expf (-4.0f * (u - a) / d) : u < a + d + sus ? s : s * fm_expf (-4.0f * (u - a - d - sus) / r));
            }
            punto_en (y, w, h, a, 1.0f);
            punto_en (y, w, h, a + d, s + (1.0f - s) * fm_expf (-4.0f));
            punto_en (y, w, h, a + d + sus, s);
            ui.nTrazo = 1;
            break;
        }
        case G_MENV:
        {
            const float a = normal_de (P_MENV_ATAQUE) * 0.4f + 0.01f, d = normal_de (P_MENV_CAIDA) * 0.55f + 0.01f, c = 0.1f + fm_fabsf (P[P_MENV_CANTIDAD]) * 0.009f;
            for (int i = 0; i < w; ++i)
            {
                const float u = (float) i / (float) w;
                trazar_columna (ui.trazo, w, y, h, i, c * (u < a ? u / a : fm_expf (-4.0f * (u - a) / d)));
            }
            punto_en (y, w, h, a, c);
            ui.nTrazo = 1;
            break;
        }
        case G_LFO1:
        case G_LFO2:
        {
            const int o = tipo == G_LFO1 ? (int) (P[P_LFO1_ONDA] + 0.5f) : 0;
            const float ciclos = 1.0f + normal_de (tipo == G_LFO1 ? P_LFO1_VEL : P_LFO2_VEL) * 7.0f, c = 0.15f + P[tipo == G_LFO1 ? P_LFO1_CANTIDAD : P_LFO2_CANTIDAD] * 0.0085f;
            for (int i = 0; i < w; ++i)
            {
                const float x = ciclos * (float) i / (float) w;
                const int n = (int) x;
                const float p = x - (float) n;
                const float v = o == 1 ? 1.0f - 2.0f * p : o == 2 ? (p < 0.5f ? 1.0f : -1.0f) : o == 3 ? (float) (n * 7919 % 13) / 6.0f - 1.0f
                              : o == 4 ? fm_sinf ((float) n * 2.1f + p) : p < 0.5f ? 4.0f * p - 1.0f : 3.0f - 4.0f * p;
                trazar_columna (ui.trazo, w, y, h, i, 0.5f + 0.48f * c * v);
            }
            ui.nTrazo = 1;
            break;
        }
        case G_DRIVE:
        {
            const float g = 1.0f + P[P_FX_DIST_DRIVE] * 0.09f, n = fm_tanhf (g), m = P[P_FX_DIST_MEZCLA] * 0.01f;
            for (int i = 0; i < w; ++i)
            {
                const float e = 2.0f * (float) i / (float) w - 1.0f;
                trazar_columna (ui.trazo, w, y, h, i, 0.5f + 0.48f * (e * (1.0f - m) + m * fm_tanhf (e * g) / n));
            }
            ui.nTrazo = 1;
            break;
        }
        case G_CHORUS:
        {
            const float c = 1.0f + normal_de (P_FX_CHORUS_VEL) * 5.0f, a = P[P_FX_CHORUS_PROF] * 0.0042f;
            for (int i = 0; i < w; ++i)
            {
                const float s = a * fm_sinf (6.2831853f * c * (float) i / (float) w);
                trazar_columna (ui.trazo, w, y, h, i, 0.5f + s);
                trazar_columna (ui.trazo2, w, y, h, i, 0.5f - s);
            }
            ui.nTrazo = 2;
            break;
        }
        case G_REVERB:
        {
            const float larga = 1.0f + P[P_FX_REV_TAM] * 0.07f, am = P[P_FX_REV_AMORT] * 0.01f, nivel = 0.25f + 0.7f * P[P_FX_REV_MEZCLA] * 0.01f;
            for (int i = 0; i < w; ++i)
            {
                const float u = (float) i / (float) w;
                trazar_columna (ui.trazo, w, y, h, i, nivel * fm_expf (-u * (9.0f - larga) * (1.0f + am)) * (0.75f + 0.25f * fm_sinf (u * 90.0f)));
            }
            ui.nTrazo = 1;
            break;
        }
        case G_VOZ:
        {
            const float g = normal_de (P_GLIDE), dur = 0.02f + g * 0.6f;
            for (int i = 0; i < w; ++i)
            {
                const float u = (float) i / (float) w;
                trazar_columna (ui.trazo, w, y, h, i, u < 0.2f ? 0.2f : u < 0.2f + dur ? 0.2f + 0.6f * (u - 0.2f) / dur : 0.8f);
            }
            ui.nTrazo = 1;
            break;
        }
        default:
            break;
    }
}

// Curva al estilo de las gráficas grandes: relleno degradado (3 tramos) hasta abajo o hasta la línea de cero, halo oscuro y
// línea de 2 px. Primero el relleno y el halo de todas las columnas, después la línea, para que el halo no la tape.
static void dibujar_curva (const int16_t* tr, int x, int w, int base, uint16_t k, int relleno)
{
    if (relleno)
    {
        for (int i = 0; i < w; ++i)
        {
            const int yy = tr[i], dir = base >= yy ? 1 : -1, largo = (base - yy) * dir;
            const int a = largo < 4 ? largo : 4, b = largo < 11 ? largo - a : 7;
            if (dir > 0) { cv_rect (x + i, yy, 1, a, C_RELL3); cv_rect (x + i, yy + a, 1, b, C_RELL2); cv_rect (x + i, yy + a + b, 1, largo - a - b + 1, C_RELL1); }
            else { cv_rect (x + i, yy - a + 1, 1, a, C_RELL3); cv_rect (x + i, yy - a - b + 1, 1, b, C_RELL2); cv_rect (x + i, base, 1, largo - a - b + 1, C_RELL1); }
        }
        for (int i = 1; i < w; ++i)
        {
            const int a = tr[i - 1], b = tr[i], lo = a < b ? a : b, hi = a < b ? b : a;
            cv_rect (x + i - 1, lo - 1, 3, hi - lo + 4, C_HALO);
        }
    }
    for (int i = 1; i < w; ++i)
    {
        const int a = tr[i - 1], b = tr[i], lo = a < b ? a : b, hi = a < b ? b : a;
        cv_rect (x + i, lo, 1, hi - lo + 2, k);
    }
}

static void dibujar_grafica (int tipo, int x, int y, int w, int h)
{
    if (tipo != G_MORPH)
    {
        for (int i = 1; i < 4; ++i) cv_rect (x + i * w / 4, y, 1, h, C_REJA);
        cv_rect (x, y + h - 1, w, 1, C_REJA);
    }
    const int aCero = tipo == G_OSC1 || tipo == G_OSC2 || tipo == G_LFO1 || tipo == G_LFO2 || tipo == G_CHORUS || tipo == G_DRIVE;
    const int base = aCero ? y + h - 4 - (h - 7) / 2 : y + h - 2;
    if (ui.nTrazo > 1) dibujar_curva (ui.trazo2, x, w, base, C_GRIS, 0);
    if (ui.nTrazo > 0) dibujar_curva (ui.trazo, x, w, base, C_SEG, 1);
    for (int i = 0; i < ui.nPuntos; ++i)
    {
        const int px = x + ui.puntoX[i], py = ui.puntoY[i];
        cv_rect (px - 2, py - 1, 5, 5, C_NEGRO);
        cv_rect (px - 1, py, 3, 3, C_BLANCO);
    }
    if (tipo == G_MIXER)
    {
        static const char* const N[4] = { "OSC1", "OSC2", "NOISE", "FM" };
        const float v[4] = { ui.par[P_MIX_OSC1], ui.par[P_MIX_OSC2], ui.par[P_MIX_RUIDO], ui.par[P_OSC_FM] };
        for (int i = 0; i < 4; ++i)
        {
            const int cx = x + (2 * i + 1) * w / 8, a = (int) ((float) (h - 16) * fm_clampf (v[i] * 0.01f, 0.0f, 1.0f));
            cv_rect (cx - 9, y + h - 15 - a, 18, a, C_RELL3);
            cv_rect (cx - 9, y + h - 15 - a, 18, a < 2 ? a : 2, C_SEG);
            centrado (&FONT_T, N[i], cx, y + h - 13, C_GRIS);
        }
    }
    else if (tipo == G_DELAY)
    {
        const float fb = ui.par[P_FX_DELAY_FB] * 0.01f, an = ui.par[P_FX_DELAY_SYNC] > 0.5f ? (ui.par[P_FX_DELAY_DIV] + 2.0f) * 0.125f : normal_de (P_FX_DELAY_MS);
        const float paso = fm_maxf (8.0f, an * (float) w / 3.0f);
        float v = 1.0f;
        for (int i = 0; 3.0f + (float) i * paso < (float) w - 4.0f && v > 0.03f; ++i, v *= fb)
        {
            const int b = (int) ((float) (h - 4) * v * (i ? ui.par[P_FX_DELAY_MEZCLA] * 0.01f + 0.2f : 1.0f));
            cv_rect (x + 3 + (int) ((float) i * paso), y + h - 2 - b, 5, b, i ? C_SEG : C_BLANCO);
        }
    }
    else if (tipo == G_ARP)
    {
        const int notas = 4 * ((int) (ui.par[P_ARP_RANGO] + 0.5f) + 1), modo = (int) (ui.par[P_ARP_MODO] + 0.5f), ciclo = 2 * notas - 2;
        const float an = (float) (w - 4) / 16.0f;
        for (int i = 0; i < 16; ++i)
        {
            const int c = i % ciclo, u = modo == 1 ? notas - 1 - i % notas : modo == 2 ? (c < notas ? c : ciclo - c) : modo == 3 ? i * 7919 % 13 % notas : i % notas;
            const int ancho = (int) fm_maxf (2.0f, (an - 1.0f) * ui.par[P_ARP_GATE] * 0.01f);
            cv_rect (x + 2 + (int) ((float) i * an), y + h - 7 - u * (h - 10) / (notas - 1), ancho, 4, C_SEG);
        }
    }
    else if (tipo == G_MORPH)
    {
        char t[24];
        int asignadas = 0;
        for (int i = 0; i < P_NUM; ++i) if (ui.mor[i] != 0.0f) ++asignadas;
        cv_text (x, y, &FONT_XS, "Wheel", C_GRIS);
        poner (poner_entero (t, (int32_t) (ui.rueda * 100.0f + 0.5f)), "%");
        a_derecha (&FONT_XS, t, x + w, y, C_SEG);
        cv_rect (x, y + 16, w, 6, C_REJA);
        cv_rect (x, y + 16, (int) ((float) w * ui.rueda), 6, C_ORO);
        poner (poner_entero (t, asignadas), " in morph");
        cv_text (x, y + 26, &FONT_XS, t, C_BLANCO);
        cv_text (x, y + 41, &FONT_T, "SEL + K1-K4", C_GRIS);
    }
}

// ---------- Pantalla negra ----------
static int foco_vigente (void) { return ui.foco != NINGUNO && plat_ms() < ui.focoHasta; }

static int param_destacado (const vista_t* p)
{
    if (foco_vigente()) return ui.foco;
    if (p->destacado != NINGUNO) return p->destacado;
    for (int i = 0; i < 4; ++i) if (p->k[i] != NINGUNO && UI_PARAMS[p->k[i]].tipo == UI_NUM) return p->k[i];
    return p->k[0];
}

static const char* const NOMBRE_NOTA[12] = { "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B" };
static void texto_nota (int n, char* d) { poner_entero (poner (d, NOMBRE_NOTA[n % 12]), n / 12 - 1); }

static void marco_pantalla (int h) { cv_rect (4, Y_PANTALLA - 2, 232, h + 4, C_MARCO); cv_rect (6, Y_PANTALLA, 228, h, C_DISPLAY); }

static void dibujar_pantalla_seq (void)
{
    char t[32];
    const paso_t* s = &ajustes.pasos[ui.cursor];
    const int tocando = seqTocando && transporte, paso = seqPaso, y = Y_PANTALLA, h = H_PANTALLA;
    marco_pantalla (h);
    if (relojExterno)
    {
        // Diagnóstico del reloj de afuera: S Start, P Stop, C Continue, H el hueco más largo entre pulsos (ms), X relojes perdidos.
        char *d = t;
        d = poner_entero (poner (d, "S"), (int) diagStart);   d = poner_entero (poner (d, " P"), (int) diagStop);
        d = poner_entero (poner (d, " C"), (int) diagCont);   d = poner_entero (poner (d, " H"), (int) diagHueco);
        poner_entero (poner (d, " X"), (int) diagPerdido);
        cv_text (12, y + 3, &FONT_B, t, C_PALIDO);
    }
    else
    {
        poner_entero (poner (t, "Step "), ui.cursor + 1);
        cv_text (12, y + 3, &FONT_B, t, C_PALIDO);
    }
    if (ui.grabando) cv_text (80, y + 3, &FONT_B, "REC", C_SEG);
    if (s->on) texto_nota (s->nota, t); else poner (t, "Rest");
    a_derecha (&FONT_M, t, 229, y + 1, C_SEG);
    int baja = 36, alta = 60;
    for (int i = 0; i < N_PASOS; ++i)
        if (ajustes.pasos[i].on)
        {
            if (ajustes.pasos[i].nota < baja) baja = ajustes.pasos[i].nota;
            if (ajustes.pasos[i].nota > alta) alta = ajustes.pasos[i].nota;
        }
    const int x0 = 10, y0 = y + 26, w = 220, hh = h - 29, an = w / N_PASOS;
    for (int i = 0; i < N_PASOS; ++i)
    {
        const int x = x0 + i * an;
        const paso_t* e = &ajustes.pasos[i];
        if (i % 4 == 0) cv_rect (x, y0, 1, hh, C_REJA);
        if (tocando && i == paso) cv_rect (x, y0, an, hh, C_REJA);
        if (e->on)
        {
            const int yy = y0 + hh - 6 - (e->nota - baja) * (hh - 8) / (alta - baja), ancho = (an - 2) * e->gate / 80;
            cv_rect (x + 1, yy, ancho < 3 ? 3 : (ancho > an - 2 ? an - 2 : ancho), 4, tocando && i == paso ? C_BLANCO : C_SEG);
        }
        if (i == ui.cursor) cv_rect (x + 1, y0 + hh - 2, an - 2, 2, C_BLANCO);
    }
}

// Las opciones de un selector, con su LED: si son más de cinco, una ventana de cinco alrededor de la elegida.
static void dibujar_opciones (int id, int y, int h)
{
    const ui_param_t* d = &UI_PARAMS[id];
    const int n = d->nOpciones, v = (int) (ui.par[id] + 0.5f), cuantas = n < 5 ? n : 5;
    int primera = n > 5 ? v - 2 : 0;
    if (primera < 0) primera = 0;
    if (primera > n - cuantas) primera = n - cuantas;
    const int paso = (h - 4) / cuantas < 12 ? (h - 4) / cuantas : 12, y0 = y + (h - paso * cuantas) / 2 - 2;
    cv_rect (146, y + 3, 1, h - 6, C_REJA);
    for (int i = 0; i < cuantas; ++i)
    {
        const int o = primera + i;
        led_ui (154, y0 + i * paso + 4, o == v, 7);
        cv_text (165, y0 + i * paso, &FONT_XS, d->opciones[o], o == v ? C_BLANCO : C_GRIS);
    }
    if (primera > 0) for (int i = 0; i < 3; ++i) cv_rect (226 - i, y + 4 + i, 1 + 2 * i, 1, C_GRIS);
    if (primera + cuantas < n) for (int i = 0; i < 3; ++i) cv_rect (226 - i, y + h - 4 - i, 1 + 2 * i, 1, C_GRIS);
}

// Osciloscopio de HOME: la onda que suena y sus tres capturas anteriores en cintas que se alejan hacia arriba a la derecha y
// se apagan, como una tabla de ondas en 3D. Se dibujan de atrás hacia adelante; cada cinta rellena hasta su línea de cero y
// tapa a las de atrás. La de adelante lleva relleno degradado, halo y línea de 2 px.
static void capturar_onda (void)
{
    int i0 = 0;
    for (int i = 1; i < (int) APP_BLOCK - 2 * OSC_MUESTRAS; ++i) if (ondaViva[i - 1] <= 0.0f && ondaViva[i] > 0.0f) { i0 = i; break; }
    float pico = 0.02f;
    for (int i = 0; i < 2 * OSC_MUESTRAS; ++i) { const float a = fm_fabsf (ondaViva[i0 + i]); if (a > pico) pico = a; }
    const float g = fm_minf (1.0f / pico, 24.0f) * 127.0f;
    ui.capturaUltima = (uint8_t) ((ui.capturaUltima + 1u) % OSC_CAPAS);
    int8_t* c = ui.captura[ui.capturaUltima];
    for (int i = 0; i < OSC_MUESTRAS; ++i) c[i] = (int8_t) fm_clampf (ondaViva[i0 + 2 * i] * g, -127.0f, 127.0f);
}

static int osc_valor (const int8_t* c, int i, int ww, int ym, float escala)
{
    const float pos = (float) i * (float) (OSC_MUESTRAS - 1) / (float) (ww - 1);
    const int j = (int) pos;
    const float f = pos - (float) j, v = (float) c[j] + (j + 1 < OSC_MUESTRAS ? ((float) c[j + 1] - (float) c[j]) * f : 0.0f);
    return ym - redondo (v * escala);
}

static void dibujar_osciloscopio (int x, int y, int w, int h)
{
    const int ww = w - (OSC_CAPAS - 1) * OSC_DX - 2, hh = h - (OSC_CAPAS - 1) * OSC_DY - 2, x0 = x + 1, yb = y + h - hh - 1;
    for (int k = OSC_CAPAS - 1; k >= 0; --k)
    {
        const int8_t* c = ui.captura[(ui.capturaUltima + OSC_CAPAS - (unsigned) k) % OSC_CAPAS];
        const int ox = x0 + k * OSC_DX, oy = yb - k * OSC_DY, ym = oy + hh / 2;
        const float escala = (float) (hh - 4) * (1.0f - 0.1f * (float) k) / 254.0f;
        // Relleno hasta la línea de cero: liso en las de atrás (tapa lo que queda detrás), degradado en la de adelante.
        for (int i = 0; i < ww; ++i)
        {
            const int yy = osc_valor (c, i, ww, ym, escala), lo = yy < ym ? yy : ym, hi = yy < ym ? ym : yy, largo = hi - lo + 1;
            if (k) { cv_rect (ox + i, lo, 1, largo, CINTA[k]); continue; }
            const int a = largo < 3 ? largo : 3, b = largo - a < 6 ? largo - a : 6;
            if (yy <= ym) { cv_rect (ox + i, yy, 1, a, C_RELL3); cv_rect (ox + i, yy + a, 1, b, C_RELL2); cv_rect (ox + i, yy + a + b, 1, largo - a - b, C_RELL1); }
            else { cv_rect (ox + i, yy - a + 1, 1, a, C_RELL3); cv_rect (ox + i, yy - a - b + 1, 1, b, C_RELL2); cv_rect (ox + i, ym, 1, largo - a - b, C_RELL1); }
        }
        for (int i = 0; i < ww; i += 4) cv_rect (ox + i, ym, 2, 1, k ? CAPA[k] : C_REJA);    // línea de cero punteada
        // La línea: en la de adelante, primero el halo de todas las columnas y después la línea de 2 px.
        for (int pasada = k ? 1 : 0; pasada < 2; ++pasada)
        {
            int prev = osc_valor (c, 0, ww, ym, escala);
            for (int i = 1; i < ww; ++i)
            {
                const int yy = osc_valor (c, i, ww, ym, escala), lo = prev < yy ? prev : yy, hi = prev < yy ? yy : prev;
                if (pasada == 0) cv_rect (ox + i - 1, lo - 1, 4, hi - lo + 4, C_HALO);
                else cv_rect (ox + i, lo, k ? 1 : 2, hi - lo + (k ? 1 : 2), CAPA[k]);
                prev = yy;
            }
        }
    }
}

static void dibujar_pantalla_inicio (void)
{
    const int y = Y_PANTALLA, h = H_INICIO;
    marco_pantalla (h);
    dibujar_osciloscopio (OSC_X, y + 1, OSC_W, OSC_H);
    cv_rect (6, y + h - 16, 228, 1, C_REJA);
    char t[16];
    const int yy = y + h - 14;
    int32_t x = cv_text (11, yy, &FONT_XS, "CPU", C_GRIS);
    poner (poner_entero (t, (int32_t) plat_cpu_pct()), "%");
    x = cv_text (x + 4, yy, &FONT_XS, t, C_BLANCO);
    x = cv_text (x + 12, yy, &FONT_XS, "VOICES", C_GRIS);
    poner_entero (poner (poner_entero (t, (int32_t) vocesVistas), "/"), POCKET_VOCES);
    x = cv_text (x + 4, yy, &FONT_XS, t, C_BLANCO);
    x = cv_text (x + 12, yy, &FONT_XS, "MIDI", C_GRIS);
    led_ui (x + 4, yy + 4, plat_ms() < ui.midiHasta, 7);
    poner_entero (poner (t, relojExterno ? "EXT " : "INT "), (int32_t) (tempo_actual() + 0.5f));
    a_derecha (&FONT_XS, t, 229, yy, C_BLANCO);
}

static void dibujar_pantalla (void)
{
    if (ui.panel == PANEL_SEQ) { dibujar_pantalla_seq(); return; }
    if (ui.panel == 0) { dibujar_pantalla_inicio(); return; }
    const vista_t* p = &PANELES[ui.panel];
    const int y = Y_PANTALLA, h = H_PANTALLA, id = param_destacado (p);
    char t[24];
    marco_pantalla (h);
    if (id != NINGUNO)
    {
        cv_text (12, y + 3, &FONT_B, UI_PARAMS[id].nombre, C_PALIDO);
        texto_param (id, t);
        cv_text (12, y + 20, &FONT_M, t, C_SEG);
    }
    // El título del bloque y la rueda de Morph.
    const int32_t fin = cv_text (12, y + 46, &FONT_XS, p->titulo, C_GRIS);
    cv_rect (fin + 8, y + 51, 30, 4, C_REJA);
    cv_rect (fin + 8, y + 51, (int) (30.0f * ui.rueda), 4, C_ORO);
    if (foco_vigente() && UI_PARAMS[ui.foco].tipo == UI_OPCION) dibujar_opciones (ui.foco, y, h);
    else dibujar_grafica (p->grafica, X_GRAFICA, y + 3, W_GRAFICA, h - 6);
}

// ---------- Placa gris lavanda ----------
static void placa_gris (int y0, int y1)
{
    cv_rect (3, y0 - 1, 234, y1 - y0 + 2, C_MARCO);
    cv_rect (4, y0, 232, y1 - y0, C_LAV);
    cv_rect (4, y1 - 1, 232, 1, C_LAV2);
}

// Franja de la placa: título en minúsculas, como el panel; con varias pestañas, la activa es del color de la placa y se une a ella.
static void dibujar_pestanas (int y)
{
    cv_rect (4, y, 232, 14, C_BANDA);
    cv_rect (4, y + 13, 232, 1, C_BANDA2);
    int primero = ui.panel, cuantos = 1;
    for (int f = 0; f < N_FAMILIAS; ++f)
        if (ui.panel >= FAMILIAS[f].primero && ui.panel < FAMILIAS[f].primero + FAMILIAS[f].cuantos) { primero = FAMILIAS[f].primero; cuantos = FAMILIAS[f].cuantos; }
    if (cuantos == 1) { cv_text (10, y, &FONT_XS, PANELES[ui.panel].tab, C_BLANCO); return; }
    for (int i = 0; i < cuantos; ++i)
    {
        const int x = 4 + i * 232 / cuantos, w = 232 / cuantos, activa = primero + i == ui.panel;
        if (activa) cv_rect (x + 2, y + 2, w - 4, 12, C_LAV);
        else if (i && primero + i - 1 != ui.panel) cv_rect (x, y + 4, 1, 6, C_BANDA2);
        centrado (&FONT_XS, PANELES[primero + i].tab, x + w / 2, y, activa ? C_SERIG : C_BLANCO);
    }
}

// Perilla del panel, dibujada suavizada: sombra en la placa, pista lavanda y arco rojo desde el cero hasta el valor (dorado en
// el tramo de Morph) con puntas redondas, tapa negra con filo, falda y cara en degradado iluminadas desde arriba, un brillo y
// la raya blanca. Mismo tamaño y lugar que la de antes.
static void dibujar_perilla (int cx, int cy, int r, float n, float cero, float m)
{
    const float x = (float) cx + 0.5f, y = (float) cy + 0.5f, R = (float) r, ra = R + 3.5f;
    arco_aa (x, y, ra, 3.0f, 0.0f, 1.0f, C_PISTA);
    const float a0 = fm_minf (n, cero), a1 = fm_maxf (n, cero);
    if (a1 - a0 > 0.003f) arco_aa (x, y, ra, 3.2f, a0, a1, C_ARCO);
    if (m != 0.0f) arco_aa (x, y, ra, 3.2f, fm_clampf (fm_minf (n, n + m), 0.0f, 1.0f), fm_clampf (fm_maxf (n, n + m), 0.0f, 1.0f), C_ORO);
    disco_aa (x + 0.4f, y + 1.6f, R + 0.6f, C_LAV3, 200);                       // sombra
    disco_aa (x, y, R, C_NEGRO, 256);                                             // filo
    disco_degradado (x, y, R - 1.4f, RGB (92, 91, 100), RGB (22, 21, 25));       // falda
    disco_degradado (x, y + 0.6f, R - 4.0f, RGB (40, 39, 45), RGB (58, 57, 64)); // cara, un poco hundida
    disco_aa (x - R * 0.28f, y - R * 0.42f, R * 0.32f, RGB (120, 119, 128), 70); // brillo
    const float t = (n - 0.5f) * 4.71238898f, sx = fm_sinf (t), sy = -fm_cosf (t);
    trazo_aa (x + sx * R * 0.28f, y + sy * R * 0.28f, x + sx * (R - 2.2f), y + sy * (R - 2.2f), 2.6f, C_BLANCO);
}

// Botón de goma negro con su LED encima, como los selectores del panel.
static void dibujar_boton (int cx, int y, int prendido)
{
    led_ui (cx - 4, y, prendido, 9);
    rrect (cx - 17, y + 17, 34, 22, 6, C_LAV3);                       // sombra
    rrect (cx - 17, y + 16, 34, 22, 6, C_NEGRO);                      // filo
    for (int j = 0; j < 18; ++j)                                        // goma en degradado, más clara arriba
    {
        const uint16_t c = mezcla565 (RGB (84, 83, 92), RGB (26, 25, 29), (float) j / 17.0f);
        const int e = j < 3 ? 3 - j : j > 14 ? j - 14 : 0;            // esquinas redondas de la goma
        cv_rect (cx - 15 + e, y + 18 + j, 30 - 2 * e, 1, c);
    }
    cv_rect (cx - 11, y + 19, 22, 1, RGB (128, 127, 136));
}

// ---------- Serigrafía: dibujos que explican cada control ----------
// Polilíneas en una caja de 25 × 10 px: { n, x0, y0, x1, y1, ... }. La etapa o el tramo que controla la perilla va en rojo.
static const int8_t L_ADSR[] = { 5, 0, 9, 6, 0, 11, 5, 19, 5, 25, 9 };
static const int8_t L_AD[] = { 3, 0, 9, 8, 0, 25, 9 };
static const int8_t L_SAW[] = { 5, 0, 9, 9, 0, 9, 9, 18, 0, 18, 9 };
static const int8_t L_PULSE[] = { 7, 0, 9, 0, 0, 6, 0, 6, 9, 16, 9, 16, 0, 22, 0 };
static const int8_t L_SQUARE[] = { 7, 0, 9, 0, 0, 9, 0, 9, 9, 18, 9, 18, 0, 24, 0 };
static const int8_t L_TRI[] = { 5, 0, 9, 6, 0, 12, 9, 18, 0, 24, 9 };
static const int8_t L_NOISE[] = { 13, 0, 5, 2, 1, 4, 8, 6, 2, 8, 7, 10, 0, 12, 9, 14, 3, 16, 6, 18, 1, 20, 8, 22, 4, 24, 6 };
static const int8_t L_RND[] = { 10, 0, 6, 5, 6, 5, 1, 10, 1, 10, 8, 15, 8, 15, 3, 20, 3, 20, 7, 24, 7 };
static const int8_t L_SRND[] = { 6, 0, 6, 5, 2, 10, 7, 15, 3, 20, 8, 24, 5 };
static const int8_t L_LP12[] = { 5, 0, 3, 12, 3, 16, 1, 21, 6, 25, 9 };
static const int8_t L_LP24[] = { 5, 0, 3, 12, 3, 16, 1, 18, 6, 20, 9 };
static const int8_t L_HP[] = { 5, 0, 9, 5, 6, 9, 1, 13, 3, 25, 3 };
static const int8_t L_BP[] = { 7, 0, 9, 7, 7, 10, 2, 12, 1, 14, 2, 17, 7, 25, 9 };
static const int8_t L_NOTCH[] = { 5, 0, 3, 9, 3, 12, 9, 15, 3, 25, 3 };
static const int8_t L_RESO[] = { 5, 0, 6, 10, 6, 14, 0, 17, 6, 22, 9 };
static const int8_t L_GLIDE[] = { 4, 0, 9, 6, 9, 18, 0, 25, 0 };
static const int8_t L_SAW2[] = { 4, 0, 9, 11, 0, 11, 9, 22, 0 };
static const int8_t L_DRIVE[] = { 7, 0, 5, 3, 0, 10, 0, 12, 5, 15, 9, 22, 9, 25, 5 };
static const int8_t L_PW[] = { 7, 0, 9, 0, 0, 7, 0, 7, 9, 19, 9, 19, 0, 25, 0 };
static const int8_t L_NOTA[] = { 6, 0, 9, 8, 9, 8, 5, 16, 5, 16, 1, 25, 1 };
static const int8_t L_GATE[] = { 5, 0, 9, 0, 1, 14, 1, 14, 9, 25, 9 };

static void polilinea (const int8_t* p, int x, int y, uint16_t k, uint32_t marca)
{
    for (int i = 1; i < p[0]; ++i)
        linea2 (x + p[2 * i - 1], y + p[2 * i], x + p[2 * i + 1], y + p[2 * i + 2], marca >> (i - 1) & 1u ? C_ARCO : k);
}

static void seno_icono (int x, int y, uint16_t k)
{
    for (int i = 0; i < 24; ++i)
        linea2 (x + i, y + redondo (4.5f - fm_sinf ((float) i * 0.2617994f) * 4.5f), x + i + 1, y + redondo (4.5f - fm_sinf ((float) (i + 1) * 0.2617994f) * 4.5f), k);
}

static int iguales (const char* a, const char* b) { while (*a && *a == *b) { ++a; ++b; } return *a == *b; }

static void forma_icono (const char* nombre, int x, int y, uint16_t k)
{
    const int8_t* p = iguales (nombre, "Saw") ? L_SAW : iguales (nombre, "Pulse") ? L_PULSE : iguales (nombre, "Square") ? L_SQUARE : iguales (nombre, "Triangle") ? L_TRI
                    : iguales (nombre, "Noise") ? L_NOISE : iguales (nombre, "Random") ? L_RND : iguales (nombre, "Soft Rnd") ? L_SRND : 0;
    if (p) polilinea (p, x, y, k, 0u); else seno_icono (x, y, k);
}

static void barras (int x, int y, const int* alto, int ancho, uint16_t k) { for (int i = 0; i < 4; ++i) cv_rect (x + i * 6, y + 10 - alto[i], ancho, alto[i], k); }

// Los extremos de la escala, cuando no hay dibujo: «dry → wet» en la misma fila.
static void extremos (const char* a, const char* b, int cx, int y)
{
    const int32_t x0 = cv_text (cx - 23, y - 2, &FONT_XS, a, C_SERIG), x1 = cx + 23 - text_w (&FONT_XS, b);
    cv_text (x1, y - 2, &FONT_XS, b, C_SERIG);
    if (x1 - x0 > 10) { cv_rect (x0 + 3, y + 5, x1 - x0 - 6, 2, C_SERIG); cv_rect (x1 - 5, y + 3, 2, 6, C_SERIG); }
}

static void serigrafia (int id, int cx, int y)
{
    const int x = cx - 12, k = C_SERIG;
    const char* op = UI_PARAMS[id].tipo == UI_OPCION ? UI_PARAMS[id].opciones[(int) (ui.par[id] + 0.5f)] : "";
    static const int VEL[4] = { 3, 5, 7, 10 }, FB[4] = { 10, 7, 5, 3 };
    switch (id)
    {
        case P_AENV_A: case P_FENV_A: polilinea (L_ADSR, x, y, k, 1u); break;
        case P_AENV_D: case P_FENV_D: polilinea (L_ADSR, x, y, k, 2u); break;
        case P_AENV_S: case P_FENV_S: polilinea (L_ADSR, x, y, k, 4u); break;
        case P_AENV_R: case P_FENV_R: polilinea (L_ADSR, x, y, k, 8u); break;
        case P_MENV_ATAQUE: polilinea (L_AD, x, y, k, 1u); break;
        case P_MENV_CAIDA: polilinea (L_AD, x, y, k, 2u); break;
        case P_OSC1_ONDA: case P_OSC2_ONDA: case P_LFO1_ONDA: forma_icono (op, x, y, k); break;
        case P_FILTRO_TIPO:
            polilinea (iguales (op, "LP 12") ? L_LP12 : iguales (op, "HP") ? L_HP : iguales (op, "BP") ? L_BP : iguales (op, "Notch") ? L_NOTCH : L_LP24, x, y, k, 0u);
            break;
        case P_FILTRO_CORTE: polilinea (L_LP12, x, y, k, 0u); cv_rect (x + 16, y - 1, 1, 11, k); break;
        case P_FILTRO_RESO: polilinea (L_RESO, x, y, k, 6u); break;
        case P_LFO1_VEL: case P_LFO2_VEL: case P_FX_CHORUS_VEL: case P_ARP_HZ: seno_icono (x, y, k); break;
        case P_GLIDE: polilinea (L_GLIDE, x, y, k, 0u); break;
        case P_UNISON: polilinea (L_SAW2, x - 1, y, k, 0u); polilinea (L_SAW2, x + 4, y, C_ARCO, 0u); break;   // dos sierras desafinadas
        case P_FX_DIST_DRIVE: case P_FILTRO_DIST: polilinea (L_DRIVE, x, y, k, 0u); break;
        case P_FX_DELAY_FB: barras (x + 2, y, FB, 2, k); break;
        case P_OSC_FM: seno_icono (x - 2, y, k); cv_rect (x + 22, y + 2, 5, 1, k); cv_rect (x + 24, y, 1, 5, k); break;
        case P_OSC_PW: polilinea (L_PW, x, y, k, 2u); break;
        case P_AMP_VEL: case P_FILTRO_VEL: barras (x + 3, y, VEL, 3, k); break;
        case P_MIX_RUIDO: polilinea (L_NOISE, x, y, k, 0u); break;
        case P_FX_CHORUS_PROF: seno_icono (x, y - 1, k); seno_icono (x + 2, y + 2, k); break;
        case P_OSC1_SEMI: extremos ("-12", "+12", cx, y); break;
        case P_OSC2_SEMI: extremos ("-60", "+60", cx, y); break;
        case P_OSC1_FINO: case P_OSC2_FINO: case P_FILTRO_ENV: case P_MENV_CANTIDAD: extremos ("-", "+", cx, y); break;
        case P_VOLUMEN: extremos ("-48", "+6", cx, y); break;
        case P_FX_DIST_MEZCLA: case P_FX_CHORUS_MEZCLA: case P_FX_DELAY_MEZCLA: case P_FX_REV_MEZCLA: extremos ("dry", "wet", cx, y); break;
        case P_FX_DIST_TONO: case P_FX_REV_AMORT: extremos ("lo", "hi", cx, y); break;
        case P_FILTRO_TECLADO: extremos ("off", "full", cx, y); break;
        case P_FX_REV_TAM: extremos ("S", "L", cx, y); break;
        case P_LFO1_CANTIDAD: case P_LFO2_CANTIDAD: case P_MIX_OSC1: case P_MIX_OSC2: case P_AMP_GAIN: extremos ("0", "max", cx, y); break;
        case P_ARP_GATE: polilinea (L_GATE, x, y, k, 2u); break;
        default: break;
    }
}

// ---------- Columnas: dibujo, perilla, pastilla con el nombre y el valor debajo ----------
static void dibujar_columna (int i, int y0, const char* nombre, const char* valor, float n, float cero, float m, int esBoton, int prendido, int enfoque)
{
    const int cx = COL_X (i);
    if (esBoton) dibujar_boton (cx, y0 + 16, prendido);
    else dibujar_perilla (cx, y0 + COL_CY, COL_R, n, cero, m);
    pastilla (cx, y0 + COL_PASTILLA, nombre, enfoque ? C_SERIG : C_BANDA, C_BLANCO, 0);
    const int tw = text_w (&FONT_B, valor);
    if (enfoque) cv_rect (cx - tw / 2 - 3, y0 + COL_VALOR - 1, tw + 6, 17, C_NEGRO);
    centrado (&FONT_B, valor, cx, y0 + COL_VALOR, enfoque ? C_SEG : C_SERIG);
}

static void dibujar_celda (int i, int y0, int id)
{
    const def_param_t* td = &TABLA_PARAMS[id];
    char t[24];
    texto_param (id, t);
    const float cero = td->min < 0.0f && td->max > 0.0f ? fm_clampf (pocket_a_normal (id, 0.0f), 0.0f, 1.0f) : 0.0f;
    const int boton = UI_PARAMS[id].tipo == UI_BOOL;
    if (! boton) serigrafia (id, COL_X (i), y0 + COL_DIBUJO);
    dibujar_columna (i, y0, UI_PARAMS[id].nombre, t, normal_de (id), cero, ui.mor[id], boton, ui.par[id] > 0.5f, foco_vigente() && ui.foco == id);
}

static void dibujar_celdas_seq (int y0)
{
    char t[16];
    const paso_t* s = &ajustes.pasos[ui.cursor];
    const int f = plat_ms() < ui.focoHasta ? ui.focoSeq : 0, y = y0 + COL_DIBUJO;
    static const int TEMPO[4] = { 10, 10, 10, 10 };
    for (int j = 0; j < 4; ++j) cv_rect (COL_X (0) - 12 + j * 7, y + 1 + (j % 2) * 3, 4, 4, C_SERIG);
    polilinea (L_NOTA, COL_X (1) - 12, y, C_SERIG, 0u);
    polilinea (L_GATE, COL_X (2) - 12, y, C_SERIG, 2u);
    barras (COL_X (3) - 12, y, TEMPO, 2, C_SERIG);
    poner_entero (t, ui.cursor + 1);
    dibujar_columna (0, y0, "Step", t, (float) ui.cursor / 15.0f, 0.0f, 0.0f, 0, 0, f == 1);
    if (s->on) texto_nota (s->nota, t); else poner (t, "Rest");
    dibujar_columna (1, y0, "Note", t, (float) (s->nota - 24) / 72.0f, 0.0f, 0.0f, 0, 0, f == 2);
    poner (poner_entero (t, s->gate), "%");
    dibujar_columna (2, y0, "Gate", t, (float) s->gate * 0.01f, 0.0f, 0.0f, 0, 0, f == 3);
    // Con reloj MIDI de afuera la perilla muestra el tempo que llega y la de Tempo se guarda para cuando se vaya. Con reloj, el
    // nombre de la celda es el compás y el tiempo contados desde el Start ("17.3"): si se atrasa contra el contador de la MPC,
    // se están perdiendo pulsos en el camino.
    const int bpm = (int) (tempo_actual() + 0.5f);
    char c[16];
    const uint32_t tiempos = (pulsosSeq ? pulsosSeq - 1u : 0u) / 24u;
    poner_entero (poner (poner_entero (c, (int) (tiempos / 4u + 1u)), "."), (int) (tiempos % 4u + 1u));
    poner_entero (t, bpm);
    dibujar_columna (3, y0, relojExterno ? c : "Tempo", t, (float) (bpm - 60) / 140.0f, 0.0f, 0.0f, 0, 0, f == 4);
}

static void dibujar_placa (void)
{
    if (ui.panel == 0)
    {
        // HOME: la franja lleva los efectos encendidos, cada uno con su LED.
        static const char* const N[5] = { "arp", "drive", "chorus", "delay", "reverb" };
        const int id5[5] = { P_ARP_ON, P_FX_DIST_ON, P_FX_CHORUS_ON, P_FX_DELAY_ON, P_FX_REV_ON };
        placa_gris (Y_FRANJA_INI, 237);
        cv_rect (4, Y_FRANJA_INI, 232, 14, C_BANDA);
        cv_rect (4, Y_FRANJA_INI + 13, 232, 1, C_BANDA2);
        // Repartidos según su ancho (LED + nombre), con el mismo espacio entre uno y otro.
        int w[5], total = 0;
        for (int i = 0; i < 5; ++i) total += w[i] = 10 + text_w (&FONT_XS, N[i]);
        const int hueco = (224 - total) / 4;
        for (int i = 0, x = 9; i < 5; x += w[i] + hueco, ++i)
        {
            led_ui (x, Y_FRANJA_INI + 3, ui.par[id5[i]] > 0.5f, 7);
            cv_text (x + 10, Y_FRANJA_INI - 1, &FONT_XS, N[i], C_BLANCO);
        }
        for (int i = 0; i < 4; ++i) dibujar_celda (i, Y_FRANJA_INI + 14, PANELES[0].k[i]);
        return;
    }
    placa_gris (Y_FRANJA, 237);
    dibujar_pestanas (Y_FRANJA);
    const int y0 = Y_FRANJA + 14;
    if (ui.panel == PANEL_SEQ) { dibujar_celdas_seq (y0); return; }
    const vista_t* p = &PANELES[ui.panel];
    for (int i = 0; i < 4; ++i) if (p->k[i] != NINGUNO) dibujar_celda (i, y0, p->k[i]);
}

// Dibuja una zona por franjas: cada función pinta en coordenadas de pantalla y el lienzo recorta.
static void franjas (int y0, int h, void (*fn) (void), uint16_t fondo)
{
    const int alto = (int) (APP_CANVAS_PX / 240u);
    for (int y = y0; y < y0 + h; y += alto)
    {
        const int hh = y + alto > y0 + h ? y0 + h - y : alto;
        cv_begin (240, (uint32_t) hh, fondo);
        cv_oy = -y;
        fn();
        cv_oy = 0;
        cv_blit (0, (uint32_t) y);
    }
}

// ---------- Portada ----------
// Al prender: el chasis rojo con la pantalla de 7 segmentos (la versión), NERD POCKET grande y un osciloscopio con una sierra
// que se va abriendo como un filtro. app_splash la dibuja quieta mientras arranca el aparato; en los primeros segundos de
// app_frame se anima (display y onda) y cualquier botón la salta.
#define PORTADA_MS 2400u

static void digito_grande (int i, int32_t x, int32_t y, int prendido_todo, int punto)
{
    const int32_t a = 22, h = 34, t = 5, m = (h - t) / 2;
    const int32_t s[7][4] = { { x + t, y, a - 2 * t, t }, { x + a - t, y + t, t, m - t }, { x + a - t, y + m + t, t, m - t }, { x + t, y + h - t, a - 2 * t, t },
                              { x, y + m + t, t, m - t }, { x, y + t, t, m - t }, { x + t, y + m, a - 2 * t, t } };
    const char* on = i >= 0 ? SEGMENTOS[i] : "";
    for (int k = 0; k < 7; ++k)
    {
        int prendido = prendido_todo;
        for (const char* c = on; *c; ++c) if (*c == 'a' + k) prendido = 1;
        cv_rect (s[k][0], s[k][1], s[k][2], s[k][3], prendido ? C_SEG : C_SEGOFF);
    }
    cv_rect (x + a + 3, y + h - t, t, t, punto ? C_SEG : C_SEGOFF);
}

static void dibujar_portada (void)
{
    const float f = ui.introFase;
    // Display de 7 segmentos con la versión ("0.3"); al principio prende todos los segmentos, como un aparato que se prueba.
    cv_rect (60, 12, 120, 50, C_NEGRO);
    cv_rect (63, 15, 114, 44, C_DISPLAY);
    int d[3] = { -1, -1, -1 }, nd = 0, punto = -1;
    for (const char* v = APP_VERSION; *v && nd < 3; ++v)
    {
        if (*v >= '0' && *v <= '9') d[nd++] = *v - '0';
        else if (*v == '.' && nd > 0 && punto < 0) punto = nd - 1;
    }
    if (nd == 0) { d[0] = d[1] = d[2] = 8; nd = 3; }
    const int prueba = f > 0.0f && f < 0.25f, x0 = 120 - (nd * 32) / 2 + 2;
    for (int i = 0; i < nd; ++i) digito_grande (prueba ? 8 : d[i], x0 + i * 32, 20, 0, prueba || i == punto);

    centrado (&FONT_L, "NERD", 120, 70, C_WHITE);
    centrado (&FONT_L, "POCKET", 120, 100, C_LAVANDA);

    // Osciloscopio: una sierra que se abre de 1 a 14 armónicos.
    const int ox = 14, oy = 142, ow = 212, oh = 52;
    cv_rect (ox - 3, oy - 3, ow + 6, oh + 6, C_NEGRO);
    cv_rect (ox, oy, ow, oh, C_DISPLAY);
    for (int g = 1; g < 4; ++g) cv_rect (ox + g * ow / 4, oy + 2, 1, oh - 4, C_REJA);
    cv_rect (ox + 2, oy + oh / 2, ow - 4, 1, C_REJA);
    const int armonicos = 1 + (int) (fm_minf (1.0f, f * 1.6f) * 13.0f);
    int py = 0;
    for (int x = 0; x < ow - 6; ++x)
    {
        const float ph = (float) x / (float) (ow - 6) * 3.0f + f * 2.0f;
        float v = 0.0f;
        for (int k = 1; k <= armonicos; ++k) v += fm_sinf (6.2831853f * (float) k * ph) / (float) k;
        const int y = oy + oh / 2 - (int) (v * 0.55f * (float) (oh / 2 - 5));
        if (x > 0) cv_line (ox + 2 + x, py, ox + 3 + x, y, C_SEG);
        py = y;
    }

    centrado (&FONT_XS, "the Nerd Lead synth on the FM-1", 120, 208, C_LAVANDA);
    for (int i = 0; i < 4; ++i)
    {
        const int encendido = f >= 0.6f + 0.08f * (float) i || f == 0.0f;
        cv_rect (96 + i * 14, 226, 8, 8, C_NEGRO);
        cv_rect (97 + i * 14, 227, 6, 6, encendido ? C_VERDE : C_LEDOFF);
    }
}

void app_splash (void)
{
    ui.introFase = 0.0f;
    lcd_fill (0, 0, 240, 240, C_ROJO);
    franjas (0, 240, dibujar_portada, C_ROJO);
}

static int portada_animar (uint32_t ahora)
{
    if (! ui.intro) return 0;
    const uint32_t t = ahora - ui.introDesde;
    if (t >= PORTADA_MS || ui.botones)
    {
        ui.intro = 0;
        lcd_fill (0, 0, 240, 240, C_ROJO);
        ui.sucioCab = ui.sucioPlaca = ui.sucioMod = 1;
        return 0;
    }
    if (ahora >= ui.proximoIntro)
    {
        const int primera = ui.proximoIntro == 0u;
        ui.proximoIntro = ahora + 33u;
        ui.introFase = (float) t / (float) PORTADA_MS;
        if (primera) { franjas (0, 240, dibujar_portada, C_ROJO); return 1; }   // (el simulador no llama a app_splash)
        franjas (12, 50, dibujar_portada, C_ROJO);
        franjas (139, 58, dibujar_portada, C_ROJO);
        franjas (224, 12, dibujar_portada, C_ROJO);
    }
    return 1;
}

// ---------- Controles ----------
static void marcar_todo (void) { ui.sucioCab = ui.sucioPlaca = ui.sucioMod = 1; }

static void recargar_parametros (void)
{
    for (int i = 0; i < P_NUM; ++i) { ui.par[i] = pocket_leer_param (i); ui.mor[i] = pocket_leer_morph (i); }
    marcar_todo();
}

static void ir_a (int p) { ui.panel = (p + N_PANELES) % N_PANELES; ui.foco = NINGUNO; marcar_todo(); }

static void girar_seq (int k, int32_t pasos)
{
    paso_t* p = &ajustes.pasos[ui.cursor];
    const int signo = pasos > 0 ? 1 : -1;
    if (k == 0) ui.cursor = (ui.cursor + signo + N_PASOS) % N_PASOS;
    else if (k == 1)
    {
        const int n = (int) p->nota + pasos;
        p->nota = (uint8_t) (n < 24 ? 24 : n > 96 ? 96 : n);
        p->on = 1;
    }
    else if (k == 2)
    {
        const int g = (int) p->gate + 5 * pasos;
        p->gate = (uint8_t) (g < 5 ? 5 : g > 100 ? 100 : g);
    }
    else
    {
        const int b = (int) ajustes.bpm + pasos;
        ajustes.bpm = (uint8_t) (b < 60 ? 60 : b > 200 ? 200 : b);
        pedir (CMD_BPM, 0, (float) ajustes.bpm);
    }
    ui.focoSeq = (uint8_t) (k + 1);
    ui.focoHasta = plat_ms() + 2000u;
    ui.sucio = 1;
    ui.sucioPlaca = ui.sucioMod = 1;
}

static void girar_perilla (int k, int32_t pasos)
{
    if (ui.panel == PANEL_SEQ) { girar_seq (k, pasos); return; }
    const int id = PANELES[ui.panel].k[k];
    if (id == NINGUNO) return;
    const def_param_t* d = &TABLA_PARAMS[id];
    ui.foco = (int16_t) id;
    ui.focoHasta = plat_ms() + 2000u;
    ui.sucioPlaca = ui.sucioMod = 1;
    if (! ui.editado) ui.sucioCab = 1;
    ui.editado = 1;
    ui.sucio = 1;
    if ((ui.botones >> B_SEL & 1u) && pocket_tiene_morph (id))
    {
        ui.mor[id] = fm_clampf (ui.mor[id] + (float) pasos / 64.0f, -1.0f, 1.0f);
        pedir (CMD_MORPH, (uint8_t) id, ui.mor[id]);
        return;
    }
    if (UI_PARAMS[id].tipo == UI_NUM)
        ui.par[id] = pocket_de_normal (id, pocket_a_normal (id, ui.par[id]) + (float) pasos / 127.0f);
    else
        ui.par[id] = fm_clampf ((float) ((int) (ui.par[id] + 0.5f) + pasos), d->min, d->max);
    pedir (CMD_PARAM, (uint8_t) id, ui.par[id]);
}

static void guardar (void)
{
    int fallo = ajustes_guardar() != 0;
    if (ui.editado)
    {
        static sonido_t s;
        s.magia = MAGIA_SONIDO;
        s.programa = ajustes.programa;
        for (int i = 0; i < P_NUM; ++i) s.par[i] = ui.par[i];
        for (int i = 0; i < NUM_MORPH; ++i) s.morph[i] = ui.mor[TABLA_MORPH[i]];
        fallo |= sonido_escribir (ajustes.programa, &s) != 0;
    }
    if (fallo) { app_say ("SAVE", "FAILED"); return; }
    ui.sucio = 0;
    ui.editado = 0;
    app_say ("SAVED", "");
}

// SEL + SAVE: el preset vuelve a como viene de fábrica.
static void restaurar_fabrica (void)
{
    if (sonido_guardado (ajustes.programa) && sonido_escribir (ajustes.programa, 0)) { app_say ("SAVE", "FAILED"); return; }
    pedir (CMD_PROGRAMA, ajustes.programa, 0.0f);
    ui.editado = 0;
    ui.recargar = 1;
    ui.foco = NINGUNO;
    app_say ("FACTORY", "");
}

static void entrada (void)
{
    touch_poll();
    const uint32_t teclas = touch_keys(), botones = plat_buttons();
    for (uint32_t k = 0; k < NKEYS; ++k)
    {
        const uint32_t bit = 1u << k;
        if ((teclas & bit) && ! (ui.teclas & bit))
        {
            // Se guarda la nota de cada tecla: si la octava cambia con la tecla abajo, el note off sigue siendo el suyo.
            const int nota = 53 + (int) k + 12 * ajustes.octava;
            ui.nota[k] = (uint8_t) nota;
            pedir (CMD_ON, ui.nota[k], (float) touch_vel (k) / 127.0f);
            if (ui.grabando)   // REC: la tecla escribe el paso y avanza
            {
                ajustes.pasos[ui.cursor].on = 1;
                ajustes.pasos[ui.cursor].nota = (uint8_t) (nota < 24 ? 24 : nota > 96 ? 96 : nota);
                ui.cursor = (ui.cursor + 1) % N_PASOS;
                ui.sucio = 1;
                ui.sucioPlaca = ui.sucioMod = 1;
            }
            plat_midi_send (0x09u | 0x90u << 8 | (uint32_t) nota << 16 | touch_vel (k) << 24, TO_USB);
        }
        else if (! (teclas & bit) && (ui.teclas & bit))
        {
            pedir (CMD_OFF, ui.nota[k], 0.0f);
            plat_midi_send (0x08u | 0x80u << 8 | (uint32_t) ui.nota[k] << 16, TO_USB);
        }
    }
    const uint32_t nuevos = botones & ~ui.botones;
    ui.botones = botones;
    ui.teclas = teclas;
    if ((nuevos >> B_OCTDN & 1u) && ajustes.octava > -2) { --ajustes.octava; ui.sucio = 1; ui.sucioCab = 1; }
    if ((nuevos >> B_OCTUP & 1u) && ajustes.octava < 2)  { ++ajustes.octava; ui.sucio = 1; ui.sucioCab = 1; }
    if (nuevos >> B_PLAY & 1u)
    {
        if (! seqTocando) seqPedirArranque = 1;
        seqTocando = ! seqTocando;
        ui.sucioPlaca = 1;
    }
    if (nuevos >> B_REC & 1u) { ui.grabando = ! ui.grabando; ui.sucioPlaca = 1; }
    if (ui.panel == PANEL_SEQ && (nuevos >> B_SEL & 1u))
    {
        ajustes.pasos[ui.cursor].on = ! ajustes.pasos[ui.cursor].on;
        ui.sucio = 1;
        ui.sucioPlaca = ui.sucioMod = 1;
    }
    if (nuevos >> B_SAVE & 1u)
    {
        if ((botones >> B_SEL & 1u) && ui.panel != PANEL_SEQ) restaurar_fabrica();
        else guardar();
    }
    for (int f = 0; f < N_FAMILIAS; ++f)
        if (nuevos >> FAMILIAS[f].boton & 1u)
        {
            const int enFamilia = ui.panel >= FAMILIAS[f].primero && ui.panel < FAMILIAS[f].primero + FAMILIAS[f].cuantos;
            ir_a (enFamilia ? FAMILIAS[f].primero + (ui.panel - FAMILIAS[f].primero + 1) % FAMILIAS[f].cuantos : FAMILIAS[f].primero);
        }
    const int32_t paginas = plat_enc (EN_SELECT);
    if (paginas) ir_a (ui.panel + (paginas > 0 ? 1 : -1));
    const int32_t programas = plat_enc (EN_PRESET);
    const uint32_t cambiosMidi = midiCambios;
    if (cambiosMidi != ui.cambiosMidi)
    {
        // Program Change por MIDI: el motor ya cambió; la interfaz lo sigue igual que con la perilla.
        ui.cambiosMidi = cambiosMidi;
        ajustes.programa = (uint8_t) midiPrograma;
        ui.sucio = 1;
        ui.editado = 0;
        ui.recargar = 1;
        ui.foco = NINGUNO;
        ui.sucioCab = 1;
    }
    if (programas)
    {
        const int total = pocket_num_programas();
        ajustes.programa = (uint8_t) (((int) ajustes.programa + programas % total + total) % total);
        pedir (CMD_PROGRAMA, ajustes.programa, 0.0f);
        ui.sucio = 1;
        ui.editado = 0;
        ui.recargar = 1;
        ui.foco = NINGUNO;
        ui.sucioCab = 1;
    }
    const int32_t rueda = plat_enc (EN_ALGO);
    if (rueda)
    {
        ui.rueda = fm_clampf (ui.rueda + (float) rueda / 127.0f, 0.0f, 1.0f);
        pedir (CMD_RUEDA, 0, ui.rueda);
        ui.sucioPlaca = 1;                 // la rueda de Morph está en la pantalla, junto al título del bloque
    }
    for (int k = 0; k < 4; ++k)
    {
        const int32_t p = plat_enc (EN_K1 + k);
        if (p) girar_perilla (k, p);
    }
    uint32_t leds = botones | (ui.sucio ? 1u << B_SAVE : 0u) | (ui.par[P_ARP_ON] > 0.5f ? 1u << B_ARP : 0u) | (seqTocando ? 1u << B_PLAY : 0u) | (ui.grabando ? 1u << B_REC : 0u);
    for (int f = 0; f < N_FAMILIAS; ++f)
        if (ui.panel >= FAMILIAS[f].primero && ui.panel < FAMILIAS[f].primero + FAMILIAS[f].cuantos) leds |= 1u << FAMILIAS[f].boton;
    plat_glow (1);
    plat_leds (leds, teclas);
}

void app_input_only (void) { entrada(); }

void app_say (const char* a, const char* b)
{
    uint32_t i = 0;
    for (; a && *a && i < 23u; ++a) ui.aviso[i++] = *a;
    if (b && *b && i < 22u) ui.aviso[i++] = ' ';
    for (; b && *b && i < 23u; ++b) ui.aviso[i++] = *b;
    ui.aviso[i] = 0;
    ui.avisoHasta = plat_ms() + 1300u;
    ui.sucioCab = 1;
    if (ann_on()) ann_say (ui.aviso, 0, ANN_NOW);
}

void app_ui_init (void)
{
    touch_on (1);
    for (int i = 0; i <= ARCO_PASOS; ++i)
    {
        const float a = (-135.0f + 270.0f * (float) i / (float) ARCO_PASOS) * 0.0174532925f;
        senoArco[i] = fm_sinf (a);
        cosenoArco[i] = fm_cosf (a);
    }
    ui.intro = 1;                    // la portada sigue en pantalla unos segundos, animada (portada_animar)
    ui.introDesde = plat_ms();
    ui.proximoIntro = 0;
    ui.foco = NINGUNO;
    ui.recargar = 1;
    ui.cursor = 0;
    ui.grabando = 0;
    ui.editado = 0;
}

static void dibujar_lo_sucio (void)
{
    const uint32_t ahora = plat_ms();
    const int inicio = ui.panel == 0, corte = inicio ? Y_CORTE_INI : Y_CORTE;
    if (inicio && ahora >= ui.proximoOnda)   // el osciloscopio en vivo, a 30 cuadros por segundo
    {
        ui.proximoOnda = ahora + 33u;
        capturar_onda();
        ui.sucioPlaca = 1;
    }
    if (ui.sucioCab) { ui.sucioCab = 0; franjas (0, H_CABECERA, dibujar_cabecera, C_ROJO); ++ui.cuadros; }
    if (ui.sucioPlaca)
    {
        ui.sucioPlaca = 0;
        const vista_t* p = &PANELES[ui.panel];
        if (! inicio && ui.panel != PANEL_SEQ) calcular_grafica (p->grafica, Y_PANTALLA + 3, W_GRAFICA, H_PANTALLA - 6);
        franjas (H_CABECERA, corte - H_CABECERA, dibujar_pantalla, C_ROJO);
        ++ui.cuadros;
    }
    if (ui.sucioMod) { ui.sucioMod = 0; franjas (corte, 240 - corte, dibujar_placa, C_ROJO); ++ui.cuadros; }
}

#if ! NP_MEDIDAS
// El lector de pantalla (fm1-reader) dice el programa y la pantalla abierta: «Sync Lead, ARPEGGIATOR».
static void decir_pantalla (void)
{
    char t[48];
    const char* a = pocket_nombre_programa (ajustes.programa);
    int n = 0;
    while (*a && n < 24) t[n++] = *a++;
    t[n++] = ','; t[n++] = ' ';
    for (const char* b = PANELES[ui.panel].titulo; *b && n < 46; ) t[n++] = *b++;
    t[n] = 0;
    ann_say (t, 0, ANN_NOW);
}
#endif

void app_frame (void)
{
    const uint32_t ahora = plat_ms();
    entrada();
#if NP_MEDIDAS
    if (ann_on() && ann_where()) decir_medidas();
#else
    if (ann_on() && ann_where()) decir_pantalla();
#endif
    ann_tick (ahora);
    if (portada_animar (ahora)) return;
    if (ui.recargar && colaLee == colaEscribe) { ui.recargar = 0; recargar_parametros(); }
    if (ui.avisoHasta && ahora >= ui.avisoHasta) { ui.avisoHasta = 0; ui.sucioCab = 1; }
    if (ui.foco != NINGUNO && ahora >= ui.focoHasta) { ui.foco = NINGUNO; ui.sucioPlaca = ui.sucioMod = 1; }
    if (ui.focoSeq && ahora >= ui.focoHasta) { ui.focoSeq = 0; ui.sucioMod = 1; }
    if (ui.panel == PANEL_SEQ && seqPaso != ui.pasoVisto) { ui.pasoVisto = seqPaso; ui.sucioPlaca = 1; }
    if (midiVisto != ui.midiVisto) { ui.midiVisto = midiVisto; if (ahora >= ui.midiHasta) ui.sucioCab = 1; ui.midiHasta = ahora + 150u; }
    else if (ui.midiHasta && ahora >= ui.midiHasta) { ui.midiHasta = 0; ui.sucioCab = 1; }
    {
        const int bpm = (int) (tempo_actual() + 0.5f);
        if (bpm != ui.bpmVisto) { ui.bpmVisto = bpm; ui.sucioCab = 1; if (ui.panel == PANEL_SEQ) ui.sucioMod = 1; }
    }
    {
        const uint32_t p = pulsosSeq ? pulsosSeq - 1u : 0u;
        const uint32_t estado = (uint32_t) (seqTocando && transporte) | (uint32_t) relojExterno << 1 | (uint32_t) (p % 24u < 6u) << 2 | (uint32_t) (p % 96u < 6u) << 3;
        if (estado != ui.estadoVisto) { ui.estadoVisto = estado; ui.sucioCab = 1; }
    }
    if (ui.panel == PANEL_SEQ && relojExterno && pulsosSeq / 24u != ui.tiempoVisto) { ui.tiempoVisto = pulsosSeq / 24u; ui.sucioMod = ui.sucioPlaca = 1; }
    if (ahora - ui.marcaFps >= 1000u) { ui.fps = ui.cuadros; ui.cuadros = 0; ui.marcaFps = ahora; }
    dibujar_lo_sucio();
}
