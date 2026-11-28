#include "raylib.h"
#include "game.h"
#include "snake.h"
#include "storage.h"
#include "ui.h"
#include <stdlib.h>
#include <time.h>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>

// Keep the arrow keys and Space from scrolling the browser page while playing.
EM_JS(void, configure_web_keyboard, (), {
    const canvas = document.querySelector("canvas");
    if (canvas) {
        canvas.setAttribute("tabindex", "0");
        canvas.addEventListener("pointerdown", () => canvas.focus());
        canvas.focus();
    }

    document.addEventListener("keydown", function (event) {
        if (["ArrowUp", "ArrowRight", "ArrowDown", "ArrowLeft", "Space"].includes(event.code)) {
            event.preventDefault();
        }
    }, { passive: false });
});
#endif

#define SCORE_FILE "snake_scores.txt"

// Shared game state: the desktop loop and browser loop call the same update function.
static Game game;
static ScoreTable scores;
static bool scores_dirty = false;

static void UpdateDrawFrame(void)
{
    Scene previous_scene = game.scene;

    if (game.scene == SCENE_MENU) {
        if (IsKeyPressed(KEY_ONE)) {
            game_start(&game, MODE_CLASSIC, scores.classic);
        }
        else if (IsKeyPressed(KEY_TWO)) {
            game_start(&game, MODE_SPRINT, scores.sprint);
        }
        else if (IsKeyPressed(KEY_H)) {
            game.scene = SCENE_HELP;
        }
    }
    else if (game.scene == SCENE_HELP) {
        if (IsKeyPressed(KEY_ENTER)) game.scene = SCENE_MENU;
    }
    else if (game.scene == SCENE_PLAYING || game.scene == SCENE_PAUSED) {
        if (IsKeyPressed(KEY_P) || IsKeyPressed(KEY_SPACE)) {
            game_toggle_pause(&game);
        }

        if (game.scene == SCENE_PLAYING) {
            if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W))
                snake_queue_direction(&game.snake, DIR_UP);
            if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D))
                snake_queue_direction(&game.snake, DIR_RIGHT);
            if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S))
                snake_queue_direction(&game.snake, DIR_DOWN);
            if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A))
                snake_queue_direction(&game.snake, DIR_LEFT);

            game_update(&game, GetFrameTime());
        }

        if (game.scene == SCENE_PAUSED && IsKeyPressed(KEY_ENTER)) {
            game.scene = SCENE_MENU;
        }
    }
    else if (game.scene == SCENE_OVER) {
        if (IsKeyPressed(KEY_R)) {
            int best = (game.mode == MODE_CLASSIC) ? scores.classic : scores.sprint;
            game_start(&game, game.mode, best);
        }
        else if (IsKeyPressed(KEY_ENTER)) {
            game.scene = SCENE_MENU;
        }
    }

    // Save a new record as soon as a round ends.
    if (previous_scene != SCENE_OVER && game.scene == SCENE_OVER) {
        if (scores_record(&scores, game.mode, game.score)) scores_dirty = true;
        if (scores_dirty) scores_dirty = !scores_save(&scores, SCORE_FILE);
    }

    BeginDrawing();
    ui_draw(&game, &scores);
    EndDrawing();
}

int main(void)
{
    srand((unsigned int)time(NULL));

#ifndef __EMSCRIPTEN__
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
#endif

    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Snake 2D - C + raylib");

#ifdef __EMSCRIPTEN__
    // The browser owns the window lifecycle; Escape must not be treated as an exit key.
    SetExitKey(KEY_NULL);
    configure_web_keyboard();
#else
    MaximizeWindow();
    SetTargetFPS(60);
#endif

    game_init(&game);
    scores_load(&scores, SCORE_FILE);

#ifdef __EMSCRIPTEN__
    // Let the browser schedule frames with requestAnimationFrame.
    emscripten_set_main_loop(UpdateDrawFrame, 0, 1);
#else
    while (!WindowShouldClose()) {
        UpdateDrawFrame();
    }

    if (scores_dirty && !scores_save(&scores, SCORE_FILE)) {
        TraceLog(LOG_WARNING, "Khong the luu diem: %s", SCORE_FILE);
    }

    CloseWindow();
#endif

    return 0;
}
