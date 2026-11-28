#include "food.h"
#include <stdlib.h>

typedef bool Occupancy[GRID_ROWS][GRID_COLS];

static void mark_snake(Occupancy occupied, const Snake* snake)
{
    for (int y = 0; y < GRID_ROWS; ++y) {
        for (int x = 0; x < GRID_COLS; ++x) occupied[y][x] = false;
    }

    int length = snake->length;
    if (length > MAX_SEGMENTS) length = MAX_SEGMENTS;
    for (int i = 0; i < length; ++i) {
        Cell c = snake->body[i];

        if (c.x >= 0 && c.x < GRID_COLS && c.y >= 0 && c.y < GRID_ROWS) {
            occupied[c.y][c.x] = true;
        }
    }
}

static int rand_below(int n)
{
    const unsigned int range = (unsigned int)RAND_MAX + 1u;
    const unsigned int limit = range - (range % (unsigned int)n);
    unsigned int r;
    do {
        r = (unsigned int)rand();
    } while (r >= limit);
    return (int)(r % (unsigned int)n);
}


static bool is_free(Occupancy occupied, int x, int y, const Cell* avoid)
{
    if (occupied[y][x]) return false;
    return avoid == NULL || avoid->x != x || avoid->y != y;
}

static int count_free(Occupancy occupied, const Cell* avoid)
{
    int total = 0;
    for (int y = 0; y < GRID_ROWS; ++y) {
        for (int x = 0; x < GRID_COLS; ++x) {
            if (is_free(occupied, x, y, avoid)) ++total;
        }
    }
    return total;
}

static bool pick_free_cell(Occupancy occupied, const Cell* avoid, Cell* out)
{
    int total = count_free(occupied, avoid);
    if (total == 0) return false;

    int k = rand_below(total);
    for (int y = 0; y < GRID_ROWS; ++y) {
        for (int x = 0; x < GRID_COLS; ++x) {
            if (!is_free(occupied, x, y, avoid)) continue;
            if (k == 0) {
                *out = (Cell){ x, y };
                return true;
            }
            --k;
        }
    }
    return false;
}

bool food_spawn(Food* food, const Snake* snake)
{
    if (food == NULL || snake == NULL) return false;

    Occupancy occupied;
    mark_snake(occupied, snake);

    Cell cell = { 0, 0 };
    food->age_seconds = 0.0f;
    food->active = pick_free_cell(occupied, NULL, &cell);
    if (food->active) food->position = cell;
    return food->active;
}

bool food_is_eaten(const Food* food, Cell snake_head)
{
    return food != NULL && food->active &&
        food->position.x == snake_head.x && food->position.y == snake_head.y;
}

bool food_update(Food* food, const Snake* snake, float dt)
{
    if (food == NULL || snake == NULL || !food->active) return false;
    if (!(dt > 0.0f)) return true;

    food->age_seconds += dt;
    if (food->age_seconds < FOOD_LIFETIME_SECONDS) return true;

    Occupancy occupied;
    mark_snake(occupied, snake);

    Cell current = food->position;
    Cell next;
    if (!pick_free_cell(occupied, &current, &next) &&
        !pick_free_cell(occupied, NULL, &next)) {
        food->active = false;
        return false;
    }

    food->position = next;
    food->age_seconds = 0.0f;
    return true;
}

int food_bonus(const Food* food)
{
    if (food == NULL || !food->active) return 0;
    if (food->age_seconds < FOOD_BONUS_TIER1_SECONDS) return 3;
    if (food->age_seconds < FOOD_BONUS_TIER2_SECONDS) return 2;
    if (food->age_seconds < FOOD_BONUS_TIER3_SECONDS) return 1;
    return 0;
}

int food_free_cells(const Snake* snake)
{
    if (snake == NULL) return 0;

    Occupancy occupied;
    mark_snake(occupied, snake);
    return count_free(occupied, NULL);
}
