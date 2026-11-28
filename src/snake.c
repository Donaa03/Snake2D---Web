#include "snake.h"

void snake_reset(Snake *snake)
{
    snake->length = 3;
    snake->direction = DIR_RIGHT;
    snake->queued_direction = DIR_RIGHT;
    snake->body[0] = (Cell){4, 5};
    snake->body[1] = (Cell){3, 5};
    snake->body[2] = (Cell){2, 5};
}

void snake_queue_direction(Snake *snake, Direction direction)
{
    Direction opposite = (Direction)((snake->direction + 2) % 4);
    if (snake->length > 1 && direction == opposite) return;

    snake->queued_direction = direction;
}

Cell snake_next_head(const Snake *snake)
{
    Cell next = snake->body[0];
    switch (snake->queued_direction) {
        case DIR_UP:    --next.y; break;
        case DIR_RIGHT: ++next.x; break;
        case DIR_DOWN:  ++next.y; break;
        case DIR_LEFT:  --next.x; break;
    }
    return next;
}

bool snake_hits_wall(Cell position)
{
    return position.x < 0 || position.x >= GRID_COLS || position.y < 0 || position.y >= GRID_ROWS;
}

static bool snake_contains(const Snake *snake, Cell cell, int segments)
{
    for (int i = 0; i < segments; ++i) {
        if (snake->body[i].x == cell.x && snake->body[i].y == cell.y) return true;
    }
    return false;
}

bool snake_hits_body(const Snake *snake, Cell next, bool will_grow)
{
    /* Khi khong lon, duoi roi khoi o hien tai trong cung buoc. */
    int segments = will_grow ? snake->length : snake->length - 1;
    return snake_contains(snake, next, segments);
}

void snake_move(Snake *snake, Cell next, bool grow)
{
    if (grow && snake->length < MAX_SEGMENTS) ++snake->length;
    for (int i = snake->length - 1; i > 0; --i) {
        snake->body[i] = snake->body[i - 1];
    }
    snake->body[0] = next;
    snake->direction = snake->queued_direction;
}

bool snake_occupies(const Snake *snake, Cell cell)
{
    return snake_contains(snake, cell, snake->length);
}
