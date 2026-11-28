#ifndef SNAKE_H
#define SNAKE_H
#include "game_types.h"

void snake_reset(Snake *snake);
void snake_queue_direction(Snake *snake, Direction direction);
Cell snake_next_head(const Snake *snake);
bool snake_hits_wall(Cell position);
bool snake_hits_body(const Snake *snake, Cell next, bool will_grow);
void snake_move(Snake *snake, Cell next, bool grow);
bool snake_occupies(const Snake *snake, Cell cell);

#endif
