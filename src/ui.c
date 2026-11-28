#include "raylib.h"
#include "ui.h"
#include "game.h"
#include <math.h>
#include <stdbool.h>
#include <stdlib.h>

/* =========================================================================
 * Bang mau thong nhat cho toan bo giao dien (TV4 - Muc 4.1)
 * ========================================================================= */
static const Color COL_OUTER_BG = { 10,  14,  19, 255 };
static const Color COL_BG = { 15,  20,  27, 255 };
static const Color COL_HUD_BG = { 18,  25,  34, 255 };
static const Color COL_BORDER = { 58,  76,  96, 255 };
static const Color COL_BOARD_A = { 21,  30,  40, 255 };
static const Color COL_BOARD_B = { 25,  36,  48, 255 };
static const Color COL_GRID_LINE = { 34,  47,  61, 130 };
static const Color COL_CARD_BG = { 24,  33,  44, 255 };
static const Color COL_CARD_LINE = { 54,  72,  92, 255 };
static const Color COL_TEXT = { 238, 244, 250, 255 };
static const Color COL_MUTED = { 154, 170, 188, 255 };
static const Color COL_CLASSIC = { 56,  209, 122, 255 };
static const Color COL_SPRINT = { 245, 194, 66,  255 };
static const Color COL_HELP = { 78,  184, 245, 255 };
static const Color COL_DANGER = { 238, 86,  94,  255 };
static const Color COL_SNAKE_OUTLINE = { 16,  72,  40,  255 };
static const Color COL_SNAKE_HEAD = { 94,  228, 122, 255 };
static const Color COL_SNAKE_BODY = { 46,  184, 98,  255 };
static const Color COL_SNAKE_TAIL = { 30,  138, 76,  255 };
static const Color COL_SNAKE_SHINE = { 152, 246, 172, 95 };
static const Color COL_FOOD = { 236, 72,  82,  255 };
static const Color COL_FOOD_LEAF = { 92,  214, 118, 255 };

/* Trang thai font va hieu ung cuc bo chi phuc vu hien thi trong ui.c */
typedef struct {
    bool initialized;
    Font reg;
    Font bold;
    bool reg_ttf;
    bool bold_ttf;
} UiFonts;

typedef struct {
    int last_score;
    Scene last_scene;
    double eat_time;
    Cell eat_cell;
    bool has_eat_fx;
} UiFxState;

static UiFonts ui_fonts = { 0 };
static UiFxState ui_fx = { 0 };

/* =========================================================================
 * Nap font TrueType he thong de chu deu va sac net (co du phong font mac dinh)
 * ========================================================================= */
#ifndef __EMSCRIPTEN__
static Font try_load_ttf(const char* const* paths, int count, bool* out_is_ttf)
{
    for (int i = 0; i < count; ++i) {
        if (FileExists(paths[i])) {
            Font font = LoadFontEx(paths[i], 64, NULL, 0);
            if (font.texture.id > 0) {
                GenTextureMipmaps(&font.texture);
                SetTextureFilter(font.texture, TEXTURE_FILTER_TRILINEAR);
                *out_is_ttf = true;
                return font;
            }
        }
    }
    *out_is_ttf = false;
    return GetFontDefault();
}
#endif

static void ui_ensure_fonts(void)
{
    if (ui_fonts.initialized) return;

#ifdef __EMSCRIPTEN__
    // Use raylib's built-in bitmap font in the browser; Windows font paths do not exist there.
    ui_fonts.reg = GetFontDefault();
    ui_fonts.bold = GetFontDefault();
    ui_fonts.reg_ttf = false;
    ui_fonts.bold_ttf = false;
#else
    static const char* const reg_paths[] = {
        "C:/Windows/Fonts/segoeui.ttf",
        "C:/Windows/Fonts/arial.ttf",
        "C:/Windows/Fonts/consola.ttf"
    };
    static const char* const bold_paths[] = {
        "C:/Windows/Fonts/segoeuib.ttf",
        "C:/Windows/Fonts/arialbd.ttf",
        "C:/Windows/Fonts/consolab.ttf"
    };

    ui_fonts.reg = try_load_ttf(reg_paths, (int)(sizeof(reg_paths) / sizeof(reg_paths[0])), &ui_fonts.reg_ttf);
    ui_fonts.bold = try_load_ttf(bold_paths, (int)(sizeof(bold_paths) / sizeof(bold_paths[0])), &ui_fonts.bold_ttf);
#endif
    ui_fonts.initialized = true;
}

static Font get_ui_font(bool bold, bool* out_is_ttf)
{
    if (bold) {
        *out_is_ttf = ui_fonts.bold_ttf;
        return ui_fonts.bold;
    }
    *out_is_ttf = ui_fonts.reg_ttf;
    return ui_fonts.reg;
}

static Vector2 measure_ui_text(bool bold, const char* text, int font_size)
{
    bool is_ttf = false;
    Font font = get_ui_font(bold, &is_ttf);
    float spacing = is_ttf ? 0.5f : ((float)font_size * 0.1f);
    return MeasureTextEx(font, text, (float)font_size, spacing);
}

static void draw_ui_text(bool bold, const char* text, int x, int y, int font_size, Color color)
{
    bool is_ttf = false;
    Font font = get_ui_font(bold, &is_ttf);
    float spacing = is_ttf ? 0.5f : ((float)font_size * 0.1f);
    DrawTextEx(font, text, (Vector2) { (float)x, (float)y }, (float)font_size, spacing, color);
}

static void draw_text_centered(bool bold, const char* text, int center_x, int y, int font_size, Color color)
{
    Vector2 sz = measure_ui_text(bold, text, font_size);
    draw_ui_text(bold, text, center_x - (int)(sz.x * 0.5f), y, font_size, color);
}

static void draw_text_in_box(bool bold, const char* text, int x, int y, int w, int h, int font_size, Color color)
{
    Vector2 sz = measure_ui_text(bold, text, font_size);
    int tx = x + (w - (int)sz.x) / 2;
    int ty = y + (h - (int)sz.y) / 2;
    draw_ui_text(bold, text, tx, ty, font_size, color);
}

/* =========================================================================
 * Cac ham tien ich mau sac & hinh khoi
 * ========================================================================= */
static float clampf_01(float value)
{
    if (value < 0.0f) return 0.0f;
    if (value > 1.0f) return 1.0f;
    return value;
}

static Color lerp_color(Color a, Color b, float t)
{
    float k = clampf_01(t);
    Color out;
    out.r = (unsigned char)((float)a.r + ((float)b.r - (float)a.r) * k);
    out.g = (unsigned char)((float)a.g + ((float)b.g - (float)a.g) * k);
    out.b = (unsigned char)((float)a.b + ((float)b.b - (float)a.b) * k);
    out.a = (unsigned char)((float)a.a + ((float)b.a - (float)a.a) * k);
    return out;
}

static Color tint_opaque(Color base, Color accent, float amount)
{
    Color c = lerp_color(base, accent, amount);
    c.a = 255;
    return c;
}

static void draw_rounded_card(int x, int y, int w, int h, float roundness,
    Color fill, Color border, int border_px)
{
    Rectangle outer = { (float)x, (float)y, (float)w, (float)h };
    DrawRectangleRounded(outer, roundness, 10, border);

    if (w > border_px * 2 && h > border_px * 2) {
        Rectangle inner = {
            (float)(x + border_px),
            (float)(y + border_px),
            (float)(w - border_px * 2),
            (float)(h - border_px * 2)
        };
        DrawRectangleRounded(inner, roundness, 10, fill);
    }
}

static void draw_key_badge(int x, int y, int w, int h, const char* label, Color accent)
{
    Color fill = tint_opaque(COL_CARD_BG, accent, 0.16f);
    draw_rounded_card(x, y, w, h, 0.28f, fill, accent, 1);
    draw_text_in_box(true, label, x, y, w, h, 16, accent);
}

static void draw_bg_grid_pattern(void)
{
    for (int x = 0; x <= WINDOW_WIDTH; x += CELL_SIZE) {
        DrawLine(x, 0, x, WINDOW_HEIGHT, (Color) { 28, 38, 50, 90 });
    }
    for (int y = 0; y <= WINDOW_HEIGHT; y += CELL_SIZE) {
        DrawLine(0, y, WINDOW_WIDTH, y, (Color) { 28, 38, 50, 90 });
    }
}

/* Theo doi diem tang de kich hoat hieu ung +1 khi an thuc an */
static void update_ui_fx(const Game* game, double now)
{
    if (game->scene == SCENE_PLAYING) {
        if ((ui_fx.last_scene != SCENE_PLAYING && ui_fx.last_scene != SCENE_PAUSED) ||
            game->score < ui_fx.last_score) {
            ui_fx.last_score = game->score;
            ui_fx.has_eat_fx = false;
        }
        else if (game->score > ui_fx.last_score) {
            ui_fx.eat_time = now;
            ui_fx.eat_cell = game->snake.body[0];
            ui_fx.has_eat_fx = true;
            ui_fx.last_score = game->score;
        }
    }
    else if (game->scene != SCENE_PAUSED) {
        ui_fx.has_eat_fx = false;
        ui_fx.last_score = 0;
    }

    ui_fx.last_scene = game->scene;
}

/* =========================================================================
 * Ve qua dau (dung cho ca ban co va trang tri Main Menu)
 * ========================================================================= */
static void draw_strawberry(float cx, float cy, float scale, bool with_glow)
{
    float s = scale;
    Color berry_col = COL_FOOD;
    Color seed_col = { 255, 226, 122, 245 };
    Color shine_col = { 255, 212, 218, 135 };
    Color leaf_col = COL_FOOD_LEAF;
    Color stem_col = { 54, 168, 86, 255 };

    /* Quang sang nhe quanh qua dau khi dang choi */
    if (with_glow) {
        DrawCircleV((Vector2) { cx, cy + 1.0f * s }, 11.8f * s,
            (Color) {
            berry_col.r, berry_col.g, berry_col.b, 48
        });
    }

    /* Than qua dau: 2 bau tron phia tren noi muot xuong dau nhon bo tron */
    Vector2 tl = { cx - 8.7f * s, cy - 0.9f * s };
    Vector2 bl = { cx - 2.9f * s, cy + 7.5f * s };
    Vector2 br = { cx + 2.9f * s, cy + 7.5f * s };
    Vector2 tr = { cx + 8.7f * s, cy - 0.9f * s };

    DrawTriangle(tl, bl, br, berry_col);
    DrawTriangle(tl, br, tr, berry_col);
    DrawCircleV((Vector2) { cx - 3.4f * s, cy - 1.5f * s }, 5.4f * s, berry_col);
    DrawCircleV((Vector2) { cx + 3.4f * s, cy - 1.5f * s }, 5.4f * s, berry_col);
    DrawCircleV((Vector2) { cx, cy - 2.0f * s }, 4.6f * s, berry_col);
    DrawCircleV((Vector2) { cx, cy + 7.2f * s }, 3.0f * s, berry_col);

    /* Diem bat sang nhe ben vai trai */
    DrawCircleV((Vector2) { cx - 4.4f * s, cy - 3.2f * s }, 1.7f * s, shine_col);

    /* 6 hat dau mau vang nhat */
    DrawCircleV((Vector2) { cx - 4.2f * s, cy - 1.2f * s }, 1.0f * s, seed_col);
    DrawCircleV((Vector2) { cx, cy - 1.0f * s }, 1.0f * s, seed_col);
    DrawCircleV((Vector2) { cx + 4.2f * s, cy - 1.2f * s }, 1.0f * s, seed_col);
    DrawCircleV((Vector2) { cx - 2.4f * s, cy + 2.8f * s }, 1.0f * s, seed_col);
    DrawCircleV((Vector2) { cx + 2.4f * s, cy + 2.8f * s }, 1.0f * s, seed_col);
    DrawCircleV((Vector2) { cx, cy + 6.2f * s }, 1.0f * s, seed_col);

    /* Dai la 3 canh va cuong xanh o dinh qua */
    Vector2 crown = { cx, cy - 6.8f * s };
    Vector2 l_tip = { cx - 5.6f * s, cy - 5.2f * s };
    Vector2 r_tip = { cx + 5.6f * s, cy - 5.2f * s };
    Vector2 m_tip = { cx,            cy - 3.8f * s };

    DrawLineEx(crown, (Vector2) { cx + 0.9f * s, cy - 10.6f * s }, 2.0f * s, stem_col);
    DrawLineEx(crown, l_tip, 2.6f * s, leaf_col);
    DrawLineEx(crown, r_tip, 2.6f * s, leaf_col);
    DrawLineEx(crown, m_tip, 2.6f * s, leaf_col);
    DrawCircleV(crown, 2.0f * s, leaf_col);
    DrawCircleV(l_tip, 1.3f * s, leaf_col);
    DrawCircleV(r_tip, 1.3f * s, leaf_col);
    DrawCircleV(m_tip, 1.3f * s, leaf_col);
}

/* =========================================================================
 * Ve con ran lien mach, bo cong o goc cua, duoi thuon muot
 * ========================================================================= */
static Vector2 cell_center(Cell c)
{
    return (Vector2) {
        (float)(c.x * CELL_SIZE) + (float)CELL_SIZE * 0.5f,
            (float)(HUD_HEIGHT + c.y * CELL_SIZE) + (float)CELL_SIZE * 0.5f
    };
}

static float segment_radius(int idx, int len)
{
    if (idx == 0) return 11.6f;
    if (len >= 3 && idx == len - 1) return 6.8f;
    if (len >= 5 && idx == len - 2) return 9.0f;
    return 10.6f;
}

static Color segment_color(int idx, int len)
{
    if (idx == 0) return COL_SNAKE_HEAD;
    float t = (len > 2) ? (float)(idx - 1) / (float)(len - 2) : 0.0f;
    return lerp_color(COL_SNAKE_BODY, COL_SNAKE_TAIL, t);
}

static void draw_tapered_link(Vector2 a, Vector2 b, float ra, float rb, Color ca, Color cb)
{
    if (fabsf(ra - rb) < 0.05f) {
        Color mid = lerp_color(ca, cb, 0.5f);
        DrawLineEx(a, b, ra * 2.0f, mid);
        return;
    }

    const int steps = 8;
    for (int s = 0; s <= steps; ++s) {
        float t = (float)s / (float)steps;
        Vector2 p = { a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t };
        float r = ra + (rb - ra) * t;
        DrawCircleV(p, r, lerp_color(ca, cb, t));
    }
}

static void draw_snake_head_details(Vector2 head_pos, Direction dir, bool show_tongue, bool dead_eyes, double now)
{
    float dx = 1.0f;
    float dy = 0.0f;
    switch (dir) {
    case DIR_UP:    dx = 0.0f;  dy = -1.0f; break;
    case DIR_DOWN:  dx = 0.0f;  dy = 1.0f;  break;
    case DIR_LEFT:  dx = -1.0f; dy = 0.0f;  break;
    case DIR_RIGHT:
    default:        dx = 1.0f;  dy = 0.0f;  break;
    }

    /* Luoi nho the ra nhe khi dang choi */
    if (show_tongue && sinf((float)now * 5.0f) > 0.25f) {
        float ext = 4.5f + sinf((float)now * 16.0f) * 1.2f;
        Vector2 base = { head_pos.x + dx * 11.0f, head_pos.y + dy * 11.0f };
        Vector2 tip = { head_pos.x + dx * (11.0f + ext), head_pos.y + dy * (11.0f + ext) };
        Vector2 f1 = { tip.x + dx * 2.5f - dy * 2.5f, tip.y + dy * 2.5f + dx * 2.5f };
        Vector2 f2 = { tip.x + dx * 2.5f + dy * 2.5f, tip.y + dy * 2.5f - dx * 2.5f };
        DrawLineEx(base, tip, 2.0f, COL_DANGER);
        DrawLineEx(tip, f1, 1.5f, COL_DANGER);
        DrawLineEx(tip, f2, 1.5f, COL_DANGER);
    }

    /* Vi tri 2 mat doi xung theo huong di chuyen */
    Vector2 e1 = { head_pos.x + dx * 3.5f - dy * 4.8f, head_pos.y + dy * 3.5f + dx * 4.8f };
    Vector2 e2 = { head_pos.x + dx * 3.5f + dy * 4.8f, head_pos.y + dy * 3.5f - dx * 4.8f };

    if (dead_eyes) {
        float s = 2.6f;
        DrawLineEx((Vector2) { e1.x - s, e1.y - s }, (Vector2) { e1.x + s, e1.y + s }, 1.8f, COL_BG);
        DrawLineEx((Vector2) { e1.x + s, e1.y - s }, (Vector2) { e1.x - s, e1.y + s }, 1.8f, COL_BG);
        DrawLineEx((Vector2) { e2.x - s, e2.y - s }, (Vector2) { e2.x + s, e2.y + s }, 1.8f, COL_BG);
        DrawLineEx((Vector2) { e2.x + s, e2.y - s }, (Vector2) { e2.x - s, e2.y + s }, 1.8f, COL_BG);
    }
    else {
        DrawCircleV(e1, 3.4f, WHITE);
        DrawCircleV(e2, 3.4f, WHITE);
        DrawCircleV((Vector2) { e1.x + dx * 1.1f, e1.y + dy * 1.1f }, 1.8f, COL_BG);
        DrawCircleV((Vector2) { e2.x + dx * 1.1f, e2.y + dy * 1.1f }, 1.8f, COL_BG);
        DrawCircleV((Vector2) { e1.x + dx * 0.3f - 0.8f, e1.y + dy * 0.3f - 0.8f }, 0.75f, WHITE);
        DrawCircleV((Vector2) { e2.x + dx * 0.3f - 0.8f, e2.y + dy * 0.3f - 0.8f }, 0.75f, WHITE);
    }
}

static void draw_snake_smooth(const Game* game, double now)
{
    int len = game->snake.length;
    if (len <= 0) return;

    const float outline_pad = 1.7f;

    /* Lop 1: Vien toi lien mach om toan bo than ran */
    for (int i = len - 1; i >= 0; --i) {
        Vector2 p = cell_center(game->snake.body[i]);
        float r = segment_radius(i, len) + outline_pad;
        DrawCircleV(p, r, COL_SNAKE_OUTLINE);

        if (i > 0) {
            Cell a = game->snake.body[i];
            Cell b = game->snake.body[i - 1];
            if (abs(a.x - b.x) + abs(a.y - b.y) == 1) {
                Vector2 p_prev = cell_center(b);
                float r_prev = segment_radius(i - 1, len) + outline_pad;
                draw_tapered_link(p, p_prev, r, r_prev, COL_SNAKE_OUTLINE, COL_SNAKE_OUTLINE);
            }
        }
    }

    /* Lop 2: Than ran chuyen sac muot va noi khit tai moi goc cua */
    for (int i = len - 1; i >= 0; --i) {
        Vector2 p = cell_center(game->snake.body[i]);
        float r = segment_radius(i, len);
        Color col = segment_color(i, len);

        if (i > 0) {
            Cell a = game->snake.body[i];
            Cell b = game->snake.body[i - 1];
            if (abs(a.x - b.x) + abs(a.y - b.y) == 1) {
                Vector2 p_prev = cell_center(b);
                float r_prev = segment_radius(i - 1, len);
                Color col_prev = segment_color(i - 1, len);
                draw_tapered_link(p, p_prev, r, r_prev, col, col_prev);
            }
        }
        DrawCircleV(p, r, col);
    }

    /* Lop 3: Vach sang nhe doc song lung tao cam giac noi khoi */
    for (int i = len - 2; i >= 1; --i) {
        Vector2 p = cell_center(game->snake.body[i]);
        DrawCircleV((Vector2) { p.x - 1.5f, p.y - 2.0f }, 3.2f, COL_SNAKE_SHINE);
    }

    /* Lop 4: Chi tiet dau ran (mat & luoi) */
    bool is_win = (len == MAX_SEGMENTS);
    bool is_timeout = (game->mode == MODE_SPRINT && game_remaining_seconds(game) <= 0.0f);
    bool dead_eyes = (game->scene == SCENE_OVER && !is_win && !is_timeout);
    bool show_tongue = (game->scene == SCENE_PLAYING);

    draw_snake_head_details(cell_center(game->snake.body[0]), game->snake.direction,
        show_tongue, dead_eyes, now);
}

/* =========================================================================
 * 4.2. Man hinh Main Menu
 * ========================================================================= */
static void draw_menu_item(int x, int y, int w, int h, const char* key_label,
    const char* title, const char* desc, Color accent)
{
    draw_rounded_card(x, y, w, h, 0.22f, COL_CARD_BG, COL_CARD_LINE, 1);
    DrawRectangle(x + 1, y + 9, 4, h - 18, accent);
    draw_key_badge(x + 16, y + (h - 30) / 2, 54, 30, key_label, accent);

    Vector2 title_sz = measure_ui_text(true, title, 20);
    draw_ui_text(true, title, x + 84, y + (h - (int)title_sz.y) / 2, 20, COL_TEXT);

    Vector2 desc_sz = measure_ui_text(false, desc, 15);
    draw_ui_text(false, desc, x + w - 16 - (int)desc_sz.x, y + (h - (int)desc_sz.y) / 2, 15, COL_MUTED);
}

static void draw_menu_deco_snake(int cx, int cy)
{
    Vector2 start = { (float)(cx - 94), (float)cy };
    Vector2 end = { (float)(cx + 28), (float)cy };

    /* Vien + than ran trang tri lien mach */
    DrawCircleV(start, 7.5f, COL_SNAKE_OUTLINE);
    DrawCircleV(end, 11.5f, COL_SNAKE_OUTLINE);
    draw_tapered_link(start, end, 7.5f, 11.5f, COL_SNAKE_OUTLINE, COL_SNAKE_OUTLINE);

    DrawCircleV(start, 6.0f, COL_SNAKE_TAIL);
    draw_tapered_link(start, end, 6.0f, 10.0f, COL_SNAKE_TAIL, COL_SNAKE_HEAD);
    DrawCircleV(end, 10.2f, COL_SNAKE_HEAD);

    DrawCircleV((Vector2) { end.x + 3.0f, end.y - 3.8f }, 2.6f, WHITE);
    DrawCircleV((Vector2) { end.x + 3.0f, end.y + 3.8f }, 2.6f, WHITE);
    DrawCircleV((Vector2) { end.x + 3.8f, end.y - 3.8f }, 1.3f, COL_BG);
    DrawCircleV((Vector2) { end.x + 3.8f, end.y + 3.8f }, 1.3f, COL_BG);

    /* Qua dau trang tri phia truoc */
    draw_strawberry((float)(cx + 80), (float)cy, 0.95f, false);
}

static void draw_menu(const ScoreTable* scores)
{
    draw_bg_grid_pattern();

    int cx = WINDOW_WIDTH / 2;

    draw_text_centered(true, "SNAKE 2D", cx + 2, 40, 56, (Color) { 8, 12, 18, 220 });
    draw_text_centered(true, "SNAKE 2D", cx, 38, 56, COL_CLASSIC);
    draw_text_centered(false, "C11 + raylib  |  Classic & Sprint 60s", cx, 102, 16, COL_MUTED);

    draw_menu_deco_snake(cx, 144);

    int card_w = 436;
    int card_x = (WINDOW_WIDTH - card_w) / 2;
    draw_menu_item(card_x, 176, card_w, 52, "1", "CLASSIC MODE", "Khong gioi han", COL_CLASSIC);
    draw_menu_item(card_x, 238, card_w, 52, "2", "SPRINT 60 GIAY", "Dua diem 60s", COL_SPRINT);
    draw_menu_item(card_x, 300, card_w, 46, "H", "HOW TO PLAY", "Phim & luat choi", COL_HELP);

#ifdef __EMSCRIPTEN__
    // A browser tab cannot be closed by a web game, so do not show a fake EXIT option.
    const int scores_y = 368;
    const int hint_y = 480;
#else
    draw_menu_item(card_x, 356, card_w, 46, "ESC", "EXIT", "Thoat tro choi", COL_DANGER);
    const int scores_y = 422;
    const int hint_y = 534;
#endif

    draw_rounded_card(card_x, scores_y, card_w, 86, 0.18f, COL_CARD_BG, COL_BORDER, 1);
    draw_text_centered(true, "KY LUC CAO NHAT", cx, scores_y + 10, 14, COL_MUTED);
    DrawLine(cx, scores_y + 34, cx, scores_y + 74, COL_CARD_LINE);

    draw_text_centered(false, "CLASSIC", card_x + card_w / 4, scores_y + 32, 14, COL_MUTED);
    draw_text_centered(true, TextFormat("%d", scores->classic), card_x + card_w / 4, scores_y + 52, 24, COL_CLASSIC);

    draw_text_centered(false, "SPRINT", card_x + (card_w * 3) / 4, scores_y + 32, 14, COL_MUTED);
    draw_text_centered(true, TextFormat("%d", scores->sprint), card_x + (card_w * 3) / 4, scores_y + 52, 24, COL_SPRINT);

#ifdef __EMSCRIPTEN__
    draw_text_centered(false, "Nhan phim [1], [2], [H] de bat dau", cx, hint_y, 15, COL_MUTED);
#else
    draw_text_centered(false, "Nhan phim [1], [2], [H] hoac [ESC] de bat dau", cx, hint_y, 15, COL_MUTED);
#endif
}

/* =========================================================================
 * 4.4. Man hinh Huong dan (How to Play)
 * ========================================================================= */
static void draw_help(void)
{
    draw_bg_grid_pattern();

    int cx = WINDOW_WIDTH / 2;
    int box_x = 52;
    int box_w = WINDOW_WIDTH - box_x * 2;

    draw_text_centered(true, "HUONG DAN CHOI", cx, 24, 34, COL_TEXT);
    DrawRectangle(cx - 72, 66, 144, 3, COL_HELP);

    /* Khung 1: Phim dieu khien */
    draw_rounded_card(box_x, 84, box_w, 152, 0.12f, COL_CARD_BG, COL_CARD_LINE, 1);
    draw_ui_text(true, "PHIM DIEU KHIEN", box_x + 20, 96, 17, COL_HELP);

    draw_key_badge(box_x + 20, 126, 172, 28, "W A S D / Mui ten", COL_CLASSIC);
    draw_ui_text(false, "Di chuyen ran theo 4 huong", box_x + 208, 131, 17, COL_TEXT);

    draw_key_badge(box_x + 20, 160, 172, 28, "P  /  SPACE", COL_SPRINT);
    draw_ui_text(false, "Tam dung hoac tiep tuc van choi", box_x + 208, 165, 17, COL_TEXT);

    draw_key_badge(box_x + 20, 194, 172, 28, "R  /  ENTER", COL_HELP);
    draw_ui_text(false, "Choi lai khi thua / Quay ve Menu", box_x + 208, 199, 17, COL_TEXT);

    /* Khung 2: Luat choi & che do */
    draw_rounded_card(box_x, 250, box_w, 242, 0.10f, COL_CARD_BG, COL_CARD_LINE, 1);
    draw_ui_text(true, "LUAT CHOI & CHE DO", box_x + 20, 262, 17, COL_SPRINT);

    draw_ui_text(false, "- An qua dau de tang +1 diem va keo dai than ran.", box_x + 20, 292, 16, COL_TEXT);
    draw_ui_text(false, "- Tranh dam vao tuong hoac tu can vao than minh.", box_x + 20, 316, 16, COL_TEXT);

    draw_ui_text(true, "CLASSIC MODE:", box_x + 20, 352, 16, COL_CLASSIC);
    draw_ui_text(false, "Khong gioi han thoi gian. Chinh phuc diem cao nhat.", box_x + 34, 374, 16, COL_MUTED);

    draw_ui_text(true, "SPRINT MODE (60 GIAY):", box_x + 20, 410, 16, COL_SPRINT);
    draw_ui_text(false, "An cang nhieu qua dau cang tot trong 60 giay.", box_x + 34, 432, 16, COL_MUTED);
    draw_ui_text(false, "Tam dung (Pause) se khong bi tru thoi gian.", box_x + 34, 454, 16, COL_MUTED);

    Color back_fill = tint_opaque(COL_CARD_BG, COL_HELP, 0.15f);
    draw_rounded_card(cx - 140, 510, 280, 44, 0.28f, back_fill, COL_HELP, 2);
    draw_text_in_box(true, "[ENTER] Quay ve Menu", cx - 140, 510, 280, 44, 18, COL_TEXT);
}

/* =========================================================================
 * 4.3. Thanh thong tin HUD & Ban do khi choi
 * ========================================================================= */
static void draw_hud(const Game* game, double now)
{
    DrawRectangle(0, 0, WINDOW_WIDTH, HUD_HEIGHT, COL_HUD_BG);
    DrawRectangle(0, HUD_HEIGHT - 2, WINDOW_WIDTH, 2, COL_BORDER);

    /* Nhan che do dang choi (nen dac pha mau de chu luon ro net) */
    bool is_sprint = (game->mode == MODE_SPRINT);
    Color mode_col = is_sprint ? COL_SPRINT : COL_CLASSIC;
    Color mode_bg = tint_opaque(COL_HUD_BG, mode_col, 0.16f);
    draw_rounded_card(14, 12, 102, 34, 0.28f, mode_bg, mode_col, 1);
    draw_text_in_box(true, is_sprint ? "SPRINT" : "CLASSIC", 14, 12, 102, 34, 17, mode_col);

    /* Diem hien tai */
    bool score_flash = ui_fx.has_eat_fx && (now - ui_fx.eat_time) < 0.28;
    draw_ui_text(true, "DIEM", 136, 8, 13, COL_MUTED);
    draw_ui_text(true, TextFormat("%d", game->score), 136, 22, 26, score_flash ? COL_CLASSIC : COL_TEXT);

    /* Diem cao nhat */
    draw_ui_text(true, "KY LUC", 242, 8, 13, COL_MUTED);
    draw_ui_text(true, TextFormat("%d", game->best_score), 242, 22, 26, COL_SPRINT);

    /* Dong ho dem nguoc (Sprint) hoac Do dai ran (Classic) */
    if (is_sprint) {
        float remaining = game_remaining_seconds(game);
        int rem_sec = (int)ceilf(remaining);
        float ratio = clampf_01(remaining / SPRINT_SECONDS);

        Color time_col = COL_CLASSIC;
        if (remaining <= 10.0f) {
            time_col = COL_DANGER;
            if (remaining > 0.0f && remaining <= 5.0f && sinf((float)now * 10.0f) < 0.0f) {
                time_col = COL_SPRINT;
            }
        }
        else if (remaining <= 20.0f) {
            time_col = COL_SPRINT;
        }

        draw_ui_text(true, "THOI GIAN", 364, 8, 13, COL_MUTED);
        draw_ui_text(true, TextFormat("%02d s", rem_sec), 364, 22, 26, time_col);

        int bar_x = 466;
        int bar_y = 28;
        int bar_w = 190;
        int bar_h = 14;
        draw_rounded_card(bar_x, bar_y, bar_w, bar_h, 0.45f, COL_BG, COL_CARD_LINE, 1);
        int fill_w = (int)((float)(bar_w - 4) * ratio);
        if (fill_w > 2) {
            Rectangle fill_rect = { (float)(bar_x + 2), (float)(bar_y + 2), (float)fill_w, (float)(bar_h - 4) };
            DrawRectangleRounded(fill_rect, 0.45f, 6, time_col);
        }
    }
    else {
        draw_ui_text(true, "DO DAI RAN", 466, 8, 13, COL_MUTED);
        draw_ui_text(true, TextFormat("%d / %d", game->snake.length, MAX_SEGMENTS), 466, 23, 24, COL_HELP);
    }

    /* Thanh goi y phim o day HUD */
    draw_ui_text(false, "WASD / Mui ten: Di chuyen", 14, 56, 15, COL_MUTED);
    const char* right_hint = (game->scene == SCENE_PAUSED)
        ? "P / Space: Tiep tuc  |  Enter: Menu"
        : "P / Space: Tam dung";
    Vector2 hint_sz = measure_ui_text(false, right_hint, 15);
    draw_ui_text(false, right_hint, WINDOW_WIDTH - 14 - (int)hint_sz.x, 56, 15, COL_MUTED);
}

static void draw_board(const Game* game, double now)
{
    /* Nen luoi 2 tong o ban co */
    for (int y = 0; y < GRID_ROWS; ++y) {
        for (int x = 0; x < GRID_COLS; ++x) {
            Color tile = ((x + y) % 2 == 0) ? COL_BOARD_A : COL_BOARD_B;
            DrawRectangle(x * CELL_SIZE, HUD_HEIGHT + y * CELL_SIZE, CELL_SIZE, CELL_SIZE, tile);
        }
    }

    /* Duong ke luoi manh */
    for (int x = 1; x < GRID_COLS; ++x) {
        DrawLine(x * CELL_SIZE, HUD_HEIGHT, x * CELL_SIZE, WINDOW_HEIGHT, COL_GRID_LINE);
    }
    for (int y = 1; y < GRID_ROWS; ++y) {
        DrawLine(0, HUD_HEIGHT + y * CELL_SIZE, WINDOW_WIDTH, HUD_HEIGHT + y * CELL_SIZE, COL_GRID_LINE);
    }

    /* Ve thuc an dang qua dau co nhip dap nhe */
    if (game->food.active) {
        Cell fc = game->food.position;
        float cx = (float)(fc.x * CELL_SIZE) + (float)CELL_SIZE * 0.5f;
        float cy = (float)(HUD_HEIGHT + fc.y * CELL_SIZE) + (float)CELL_SIZE * 0.5f;
        float pulse_scale = 0.98f + sinf((float)now * 5.0f) * 0.06f;

        draw_strawberry(cx, cy, pulse_scale, true);
    }

    /* Ve con ran lien mach */
    draw_snake_smooth(game, now);

    /* Hieu ung +1 va vong sang lan nhe khi vua an thuc an */
    if (ui_fx.has_eat_fx) {
        float age = (float)(now - ui_fx.eat_time);
        const float duration = 0.55f;
        if (age >= 0.0f && age < duration) {
            float p = age / duration;
            unsigned char alpha = (unsigned char)((1.0f - p) * 255.0f);
            int cx = ui_fx.eat_cell.x * CELL_SIZE + CELL_SIZE / 2;
            int cy = HUD_HEIGHT + ui_fx.eat_cell.y * CELL_SIZE + CELL_SIZE / 2;
            int text_y = cy - 14 - (int)(p * 20.0f);
            if (text_y < HUD_HEIGHT + 4) text_y = HUD_HEIGHT + 4;

            DrawCircleLines(cx, cy, 10.0f + p * 14.0f, (Color) { COL_SPRINT.r, COL_SPRINT.g, COL_SPRINT.b, alpha });
            draw_text_centered(true, "+1", cx, text_y, 18,
                (Color) {
                COL_SPRINT.r, COL_SPRINT.g, COL_SPRINT.b, alpha
            });
        }
        else if (age >= duration) {
            ui_fx.has_eat_fx = false;
        }
    }

    /* Vien ngoai ban do (canh bao do khi Sprint con <= 5 giay) */
    Color border_col = COL_BORDER;
    if (game->mode == MODE_SPRINT && game->scene == SCENE_PLAYING) {
        float rem = game_remaining_seconds(game);
        if (rem > 0.0f && rem <= 5.0f) {
            border_col = COL_DANGER;
        }
    }
    Rectangle board_rect = { 0.0f, (float)HUD_HEIGHT, (float)WINDOW_WIDTH, (float)(GRID_ROWS * CELL_SIZE) };
    DrawRectangleLinesEx(board_rect, 2.0f, border_col);
}

/* =========================================================================
 * 4.4. Lop phu Pause va Game Over
 * ========================================================================= */
static void draw_pause_overlay(void)
{
    DrawRectangle(0, HUD_HEIGHT, WINDOW_WIDTH, GRID_ROWS * CELL_SIZE, (Color) { 8, 12, 18, 175 });

    int cx = WINDOW_WIDTH / 2;
    int w = 384;
    int h = 204;
    int x = cx - w / 2;
    int y = HUD_HEIGHT + (GRID_ROWS * CELL_SIZE - h) / 2;

    draw_rounded_card(x, y, w, h, 0.14f, COL_CARD_BG, COL_SPRINT, 2);
    draw_text_centered(true, "TAM DUNG", cx, y + 18, 32, COL_SPRINT);
    draw_text_centered(false, "Thoi gian va ran dang duoc giu nguyen", cx, y + 58, 15, COL_MUTED);

    Color resume_bg = tint_opaque(COL_CARD_BG, COL_CLASSIC, 0.18f);
    draw_rounded_card(x + 28, y + 92, w - 56, 40, 0.24f, resume_bg, COL_CLASSIC, 1);
    draw_text_in_box(true, "[P / SPACE]  Tiep tuc choi", x + 28, y + 92, w - 56, 40, 17, COL_TEXT);

    draw_rounded_card(x + 28, y + 142, w - 56, 40, 0.24f, COL_BG, COL_CARD_LINE, 1);
    draw_text_in_box(false, "[ENTER]  Quay ve Menu", x + 28, y + 142, w - 56, 40, 17, COL_MUTED);
}

static void draw_game_over_overlay(const Game* game, const ScoreTable* scores)
{
    DrawRectangle(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, (Color) { 8, 12, 18, 195 });

    int cx = WINDOW_WIDTH / 2;
    int w = 424;
    int h = 282;
    int x = cx - w / 2;
    int y = (WINDOW_HEIGHT - h) / 2;

    bool is_win = (game->snake.length == MAX_SEGMENTS);
    bool is_timeout = (!is_win && game->mode == MODE_SPRINT && game_remaining_seconds(game) <= 0.0f);

    const char* title = is_win ? "CHIEN THANG!" : (is_timeout ? "HET THOI GIAN!" : "GAME OVER");
    Color accent = is_win ? COL_CLASSIC : (is_timeout ? COL_SPRINT : COL_DANGER);

    draw_rounded_card(x, y, w, h, 0.12f, COL_CARD_BG, accent, 2);
    draw_text_centered(true, title, cx, y + 18, 34, accent);

    const char* mode_text = (game->mode == MODE_CLASSIC)
        ? "Che do: Classic Mode"
        : "Che do: Sprint 60 giay";
    draw_text_centered(false, mode_text, cx, y + 58, 16, COL_MUTED);

    int mode_best = (game->mode == MODE_CLASSIC) ? scores->classic : scores->sprint;
    int best_val = (game->best_score > mode_best) ? game->best_score : mode_best;

    draw_rounded_card(x + 26, y + 88, w - 52, 78, 0.18f, COL_BG, COL_CARD_LINE, 1);
    DrawLine(cx, y + 100, cx, y + 154, COL_CARD_LINE);

    draw_text_centered(true, "DIEM CUOI", x + 26 + (w - 52) / 4, y + 96, 13, COL_MUTED);
    draw_text_centered(true, TextFormat("%d", game->score), x + 26 + (w - 52) / 4, y + 116, 32, COL_TEXT);

    draw_text_centered(true, "KY LUC", x + 26 + ((w - 52) * 3) / 4, y + 96, 13, COL_MUTED);
    draw_text_centered(true, TextFormat("%d", best_val), x + 26 + ((w - 52) * 3) / 4, y + 116, 32, COL_SPRINT);

    if (game->score > 0 && game->score >= best_val) {
        draw_text_centered(true, "DAT KY LUC CAO NHAT!", cx, y + 176, 16, COL_SPRINT);
    }
    else {
        draw_text_centered(false, "Thu lai de pha ky luc nhe!", cx, y + 176, 16, COL_MUTED);
    }

    int btn_w = (w - 64) / 2;
    Color retry_bg = tint_opaque(COL_CARD_BG, COL_CLASSIC, 0.20f);
    draw_rounded_card(x + 26, y + 208, btn_w, 46, 0.24f, retry_bg, COL_CLASSIC, 2);
    draw_text_in_box(true, "[R] Choi lai", x + 26, y + 208, btn_w, 46, 18, COL_TEXT);

    draw_rounded_card(x + 38 + btn_w, y + 208, btn_w, 46, 0.24f, COL_BG, COL_CARD_LINE, 1);
    draw_text_in_box(false, "[ENTER] Menu", x + 38 + btn_w, y + 208, btn_w, 46, 18, COL_MUTED);
}

/* =========================================================================
 * Ham chinh duoc goi tu main.c moi khung hinh (ho tro tu scale khi phong to)
 * ========================================================================= */
void ui_draw(const Game* game, const ScoreTable* scores)
{
    if (!game || !scores) return;

    ui_ensure_fonts();

    double now = GetTime();
    update_ui_fx(game, now);

    int sw = GetScreenWidth();
    int sh = GetScreenHeight();
    float sx = (float)sw / (float)WINDOW_WIDTH;
    float sy = (float)sh / (float)WINDOW_HEIGHT;
    float scale = (sx < sy) ? sx : sy;
    if (scale <= 0.0f) scale = 1.0f;

    Camera2D cam = { 0 };
    cam.offset.x = ((float)sw - (float)WINDOW_WIDTH * scale) * 0.5f;
    cam.offset.y = ((float)sh - (float)WINDOW_HEIGHT * scale) * 0.5f;
    cam.zoom = scale;

    ClearBackground(COL_OUTER_BG);
    BeginMode2D(cam);

    DrawRectangle(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, COL_BG);

    if (game->scene == SCENE_MENU) {
        draw_menu(scores);
    }
    else if (game->scene == SCENE_HELP) {
        draw_help();
    }
    else {
        draw_hud(game, now);
        draw_board(game, now);

        if (game->scene == SCENE_PAUSED) {
            draw_pause_overlay();
        }
        else if (game->scene == SCENE_OVER) {
            draw_game_over_overlay(game, scores);
        }
    }

    if (sw != WINDOW_WIDTH || sh != WINDOW_HEIGHT) {
        DrawRectangleLinesEx((Rectangle) { 0.0f, 0.0f, (float)WINDOW_WIDTH, (float)WINDOW_HEIGHT },
            1.5f, COL_BORDER);
    }

    EndMode2D();
}