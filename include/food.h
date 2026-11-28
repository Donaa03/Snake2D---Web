#ifndef FOOD_H
#define FOOD_H
#include "game_types.h"


bool food_spawn(Food *food, const Snake *snake);


bool food_is_eaten(const Food *food, Cell snake_head);

#define FOOD_LIFETIME_SECONDS 4.0f

#define FOOD_BONUS_TIER1_SECONDS 1.0f 
#define FOOD_BONUS_TIER2_SECONDS 2.0f 
#define FOOD_BONUS_TIER3_SECONDS 3.0f 

bool food_update(Food *food, const Snake *snake, float dt);

int food_bonus(const Food *food);


int food_free_cells(const Snake *snake);

#endif
