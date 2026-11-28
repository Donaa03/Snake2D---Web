#include "game.h"
#include "food.h"
#include "snake.h"

#define MOVE_INTERVAL_SECONDS 0.15
#define POINTS_PER_FOOD 1

void game_init(Game *game)
{
    *game = (Game){ .scene = SCENE_MENU };
}

void game_start(Game *game, GameMode mode, int best_score)
{
    *game = (Game){
        .mode = mode,
        .scene = SCENE_PLAYING,
        .best_score = best_score,
    };
    snake_reset(&game->snake);
    food_spawn(&game->food, &game->snake);
}

void game_toggle_pause(Game *game)
{
    if (game->scene == SCENE_PLAYING) {
        game->scene = SCENE_PAUSED;
    } else if (game->scene == SCENE_PAUSED) {
        game->scene = SCENE_PLAYING;
    }
}

static void game_step(Game *game)
{
    Cell next = snake_next_head(&game->snake);
    bool ate = food_is_eaten(&game->food, next);

    if (snake_hits_wall(next) || snake_hits_body(&game->snake, next, ate)) {
        game->scene = SCENE_OVER;
        return;
    }

    snake_move(&game->snake, next, ate);
    if (ate) {
        game->score += POINTS_PER_FOOD;
        if (game->score > game->best_score) game->best_score = game->score;

        if (!food_spawn(&game->food, &game->snake)) {
            game->scene = SCENE_OVER;
        }
    }
}

void game_update(Game *game, float dt)
{
    if (game->scene != SCENE_PLAYING || !(dt > 0.0f)) return;

    double frame = dt;
    if (game->mode == MODE_SPRINT) {
        double remaining = SPRINT_SECONDS - game->elapsed_seconds;
        if (frame > remaining) frame = remaining;
    }

    game->elapsed_seconds += frame;
    game->move_accumulator += frame;
    while (game->move_accumulator >= MOVE_INTERVAL_SECONDS &&
           game->scene == SCENE_PLAYING) {
        game->move_accumulator -= MOVE_INTERVAL_SECONDS;
        game_step(game);
    }

    if (game->mode == MODE_SPRINT && game->elapsed_seconds >= SPRINT_SECONDS) {
        game->scene = SCENE_OVER;
    }
}

float game_remaining_seconds(const Game *game)
{
    if (game->mode != MODE_SPRINT) return 0.0f;

    double remaining = SPRINT_SECONDS - game->elapsed_seconds;
    return remaining > 0.0 ? (float)remaining : 0.0f;
}
