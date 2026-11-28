#ifndef GAME_TYPES_H
#define GAME_TYPES_H

#include <stdbool.h>

/* Quy uoc chung: toa do Cell tinh theo o, khong phai pixel. */
#define GRID_COLS 24
#define GRID_ROWS 18
#define CELL_SIZE 28
#define HUD_HEIGHT 80
#define MAX_SEGMENTS (GRID_COLS * GRID_ROWS)
#define SPRINT_SECONDS 60.0f
#define WINDOW_WIDTH (GRID_COLS * CELL_SIZE)
#define WINDOW_HEIGHT (GRID_ROWS * CELL_SIZE + HUD_HEIGHT)

typedef struct { int x; int y; } Cell;
typedef enum { DIR_UP, DIR_RIGHT, DIR_DOWN, DIR_LEFT } Direction;
typedef enum { MODE_CLASSIC, MODE_SPRINT } GameMode;
typedef enum { SCENE_MENU, SCENE_HELP, SCENE_PLAYING, SCENE_PAUSED, SCENE_OVER } Scene;

typedef struct {
    Cell body[MAX_SEGMENTS]; /* body[0] la dau ran */
    int length;
    Direction direction;
    Direction queued_direction;
} Snake;

typedef struct {
    Cell position;
    bool active;
    float age_seconds; /* de mo rong thuc an tu doi vi tri sau 3-5 giay */
} Food;

typedef struct {
    Snake snake;
    Food food;
    GameMode mode;
    Scene scene;
    int score;
    int best_score;
    double elapsed_seconds;
    double move_accumulator;
} Game;

typedef struct {
    int classic;
    int sprint;
} ScoreTable;

#endif
