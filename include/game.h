#ifndef GAME_H
#define GAME_H
#include "game_types.h"

void game_init(Game *game);
void game_start(Game *game, GameMode mode, int best_score);
void game_toggle_pause(Game *game);
void game_update(Game *game, float dt);
float game_remaining_seconds(const Game *game);

#endif
