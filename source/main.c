// Bloxy 3DS - menú principal (primera prueba)
// Pantalla superior: título y decoración. Pantalla táctil: botones del menú.
// Controles: cruceta arriba/abajo + A, o tocar un botón. START sale. B vuelve.

#include <3ds.h>
#include <citro2d.h>
#include <math.h>
#include <string.h>
#include <stdbool.h>

#define TOP_W 400.0f
#define BOT_W 320.0f
#define SCR_H 240.0f

#define MENU_COUNT 4
#define BTN_X 50.0f
#define BTN_W 220.0f
#define BTN_H 38.0f
#define BTN_Y0 26.0f
#define BTN_STEP 50.0f

#define BACK_X 100.0f
#define BACK_Y 190.0f
#define BACK_W 120.0f
#define BACK_H 36.0f

typedef enum { ST_SPLASH, ST_MENU, ST_PLAY, ST_BUILD, ST_OPTIONS } State;

#define SPLASH_FRAMES 150  // unos 2,5 segundos a 60 fps

static const char *kLabels[MENU_COUNT] = { "Jugar", "Construir", "Opciones", "Salir" };
static C2D_TextBuf g_buf;

static bool inRect(int px, int py, float x, float y, float w, float h)
{
    return px >= x && px < x + w && py >= y && py < y + h;
}

// Dibuja texto centrado horizontalmente alrededor de cx.
static void drawText(const char *str, float cx, float y, float scale, u32 color)
{
    C2D_Text t;
    C2D_TextParse(&t, g_buf, str);
    C2D_TextOptimize(&t);
    float w, h;
    C2D_TextGetDimensions(&t, scale, scale, &w, &h);
    C2D_DrawText(&t, C2D_WithColor, cx - w / 2.0f, y, 0.5f, scale, scale, color);
}

static const char *stateTitle(State st)
{
    switch (st) {
    case ST_PLAY:    return "Jugar";
    case ST_BUILD:   return "Construir";
    case ST_OPTIONS: return "Opciones";
    default:         return "BLOXY 3DS";
    }
}

static const char *stateHint(State st)
{
    switch (st) {
    case ST_PLAY:    return "Aqui ira el mundo de bloques";
    case ST_BUILD:   return "Aqui ira el editor tactil";
    case ST_OPTIONS: return "Aqui iran los ajustes";
    default:         return "";
    }
}

static void drawTop(State st, u32 frame)
{
    u32 sky   = C2D_Color32(0x6C, 0xB4, 0xEE, 0xFF);
    u32 grass = C2D_Color32(0x4C, 0xAF, 0x50, 0xFF);
    u32 dirt  = C2D_Color32(0x79, 0x55, 0x48, 0xFF);
    u32 white = C2D_Color32(0xFF, 0xFF, 0xFF, 0xFF);
    u32 shade = C2D_Color32(0x20, 0x20, 0x30, 0xA0);

    C2D_DrawRectSolid(0, 0, 0.0f, TOP_W, SCR_H, sky);
    C2D_DrawRectSolid(0, 190, 0.1f, TOP_W, 12, grass);
    C2D_DrawRectSolid(0, 202, 0.1f, TOP_W, 38, dirt);

    u32 cols[4] = {
        C2D_Color32(0xE5, 0x39, 0x35, 0xFF),
        C2D_Color32(0xFD, 0xD8, 0x35, 0xFF),
        C2D_Color32(0x1E, 0x88, 0xE5, 0xFF),
        C2D_Color32(0x43, 0xA0, 0x47, 0xFF),
    };
    for (int i = 0; i < 4; i++) {
        float bx = 62.0f + i * 70.0f;
        float by = 150.0f - 4.0f * sinf(frame * 0.06f + i * 1.2f);
        C2D_DrawRectSolid(bx, by, 0.2f, 44, 40, cols[i]);
        C2D_DrawCircleSolid(bx + 12, by - 2, 0.3f, 5, cols[i]);
        C2D_DrawCircleSolid(bx + 32, by - 2, 0.3f, 5, cols[i]);
    }

    drawText(stateTitle(st), TOP_W / 2 + 2, 42, 1.4f, shade);
    drawText(stateTitle(st), TOP_W / 2, 40, 1.4f, white);
    if (st == ST_MENU)
        drawText("Version de prueba", TOP_W / 2, 92, 0.6f, white);
    else
        drawText("Proximamente", TOP_W / 2, 92, 0.6f, white);
}

static void drawBottom(State st, int sel)
{
    u32 bg    = C2D_Color32(0x2B, 0x2B, 0x3A, 0xFF);
    u32 btn   = C2D_Color32(0x45, 0x4A, 0x66, 0xFF);
    u32 btnOn = C2D_Color32(0xFD, 0xB8, 0x2E, 0xFF);
    u32 white = C2D_Color32(0xFF, 0xFF, 0xFF, 0xFF);
    u32 dark  = C2D_Color32(0x20, 0x20, 0x30, 0xFF);

    C2D_DrawRectSolid(0, 0, 0.0f, BOT_W, SCR_H, bg);

    if (st == ST_MENU) {
        for (int i = 0; i < MENU_COUNT; i++) {
            float y = BTN_Y0 + i * BTN_STEP;
            bool on = (i == sel);
            C2D_DrawRectSolid(BTN_X, y, 0.2f, BTN_W, BTN_H, on ? btnOn : btn);
            drawText(kLabels[i], BOT_W / 2, y + 7, 0.8f, on ? dark : white);
        }
    } else {
        drawText(stateHint(st), BOT_W / 2, 90, 0.7f, white);
        C2D_DrawRectSolid(BACK_X, BACK_Y, 0.2f, BACK_W, BACK_H, btnOn);
        drawText("Volver (B)", BOT_W / 2, BACK_Y + 6, 0.7f, dark);
    }
}

// Letras de bloques propias (rejilla de 5x7 celdas), para el título de la pantalla de inicio.
typedef struct { char ch; unsigned char rows[7]; } Glyph;
static const Glyph kGlyphs[] = {
    { 'B', { 0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E } },
    { 'L', { 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1F } },
    { 'O', { 0x0E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E } },
    { 'X', { 0x11, 0x11, 0x0A, 0x04, 0x0A, 0x11, 0x11 } },
    { 'Y', { 0x11, 0x11, 0x0A, 0x04, 0x04, 0x04, 0x04 } },
    { '3', { 0x1E, 0x01, 0x01, 0x0E, 0x01, 0x01, 0x1E } },
    { 'D', { 0x1E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x1E } },
    { 'S', { 0x0F, 0x10, 0x10, 0x0E, 0x01, 0x01, 0x1E } },
};

static float blockTextWidth(const char *s, float cell)
{
    int n = (int)strlen(s);
    return n * 5 * cell + (n - 1) * cell;  // 5 celdas por letra + 1 de separación
}

static void drawBlockText(const char *s, float x, float y, float cell, u32 color, float z)
{
    for (; *s; s++) {
        for (size_t g = 0; g < sizeof(kGlyphs) / sizeof(kGlyphs[0]); g++) {
            if (kGlyphs[g].ch != *s)
                continue;
            for (int r = 0; r < 7; r++)
                for (int c = 0; c < 5; c++)
                    if (kGlyphs[g].rows[r] & (1 << (4 - c)))
                        C2D_DrawRectSolid(x + c * cell, y + r * cell, z, cell, cell, color);
        }
        x += 6 * cell;
    }
}

// Pantalla de inicio: fondo gris claro con triángulos y el título centrado en rojo.
static void drawSplashTop(void)
{
    u32 bg  = C2D_Color32(0xEC, 0xEC, 0xEC, 0xFF);
    u32 tri = C2D_Color32(0xFF, 0xFF, 0xFF, 0x80);
    u32 red = C2D_Color32(0xD3, 0x1F, 0x2B, 0xFF);

    C2D_DrawRectSolid(0, 0, 0.0f, TOP_W, SCR_H, bg);
    for (int i = 0; i < 5; i++) {
        float x = i * 100.0f - 40.0f;
        C2D_DrawTriangle(x, 0, tri, x + 140, 0, tri, x + 40, SCR_H, tri, 0.1f);
    }

    u32 shadow = C2D_Color32(0x8E, 0x12, 0x1B, 0xFF);

    float c1 = 10.0f;  // tamaño de celda de "BLOXY"
    float c2 = 5.0f;   // tamaño de celda de "3DS"
    float gap = 10.0f;

    float w1   = blockTextWidth("BLOXY", c1);
    float wBlo = blockTextWidth("BLO", c1);
    float w2   = blockTextWidth("3DS", c2);
    float h1 = 7 * c1, h2 = 7 * c2;

    // "BLOXY" centrado en la pantalla y "3DS" debajo de "BLO".
    float x1 = (TOP_W - w1) / 2.0f;
    float y1 = (SCR_H - (h1 + gap + h2)) / 2.0f;
    float x2 = x1 + (wBlo - w2) / 2.0f;
    float y2 = y1 + h1 + gap;

    drawBlockText("BLOXY", x1 + 3, y1 + 3, c1, shadow, 0.4f);
    drawBlockText("3DS",   x2 + 2, y2 + 2, c2, shadow, 0.4f);
    drawBlockText("BLOXY", x1, y1, c1, red, 0.5f);
    drawBlockText("3DS",   x2, y2, c2, red, 0.5f);
}

static void drawSplashBottom(void)
{
    C2D_DrawRectSolid(0, 0, 0.0f, BOT_W, SCR_H, C2D_Color32(0x2B, 0x2B, 0x3A, 0xFF));
    drawText("Toca para continuar", BOT_W / 2, 105, 0.6f, C2D_Color32(0xFF, 0xFF, 0xFF, 0xFF));
}

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    gfxInitDefault();
    C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
    C2D_Init(C2D_DEFAULT_MAX_OBJECTS);
    C2D_Prepare();

    C3D_RenderTarget *top = C2D_CreateScreenTarget(GFX_TOP, GFX_LEFT);
    C3D_RenderTarget *bot = C2D_CreateScreenTarget(GFX_BOTTOM, GFX_LEFT);
    g_buf = C2D_TextBufNew(2048);

    State state = ST_SPLASH;
    u32 splashTimer = 0;
    int sel = 0;
    bool quit = false;
    u32 frame = 0;

    while (aptMainLoop() && !quit) {
        hidScanInput();
        u32 kDown = hidKeysDown();
        touchPosition touch;
        hidTouchRead(&touch);

        if (kDown & KEY_START)
            break;

        if (state == ST_SPLASH) {
            splashTimer++;
            if (splashTimer >= SPLASH_FRAMES || (kDown & (KEY_A | KEY_TOUCH)))
                state = ST_MENU;
        } else if (state == ST_MENU) {
            if (kDown & KEY_DOWN) sel = (sel + 1) % MENU_COUNT;
            if (kDown & KEY_UP)   sel = (sel + MENU_COUNT - 1) % MENU_COUNT;

            int activate = -1;
            if (kDown & KEY_A)
                activate = sel;
            if (kDown & KEY_TOUCH) {
                for (int i = 0; i < MENU_COUNT; i++) {
                    if (inRect(touch.px, touch.py, BTN_X, BTN_Y0 + i * BTN_STEP, BTN_W, BTN_H)) {
                        sel = i;
                        activate = i;
                    }
                }
            }

            switch (activate) {
            case 0: state = ST_PLAY;    break;
            case 1: state = ST_BUILD;   break;
            case 2: state = ST_OPTIONS; break;
            case 3: quit = true;        break;
            default: break;
            }
        } else {
            bool back = (kDown & KEY_B) != 0;
            if ((kDown & KEY_TOUCH) && inRect(touch.px, touch.py, BACK_X, BACK_Y, BACK_W, BACK_H))
                back = true;
            if (back)
                state = ST_MENU;
        }

        C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
        C2D_TextBufClear(g_buf);

        C2D_TargetClear(top, C2D_Color32(0x00, 0x00, 0x00, 0xFF));
        C2D_SceneBegin(top);
        if (state == ST_SPLASH) drawSplashTop();
        else                    drawTop(state, frame);

        C2D_TargetClear(bot, C2D_Color32(0x00, 0x00, 0x00, 0xFF));
        C2D_SceneBegin(bot);
        if (state == ST_SPLASH) drawSplashBottom();
        else                    drawBottom(state, sel);

        C3D_FrameEnd(0);
        frame++;
    }

    C2D_TextBufDelete(g_buf);
    C2D_Fini();
    C3D_Fini();
    gfxExit();
    return 0;
}
