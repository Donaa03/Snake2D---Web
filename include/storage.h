#ifndef STORAGE_H
#define STORAGE_H
#include "game_types.h"

void scores_load(ScoreTable *scores, const char *path);
bool scores_record(ScoreTable *scores, GameMode mode, int score);
bool scores_save(const ScoreTable *scores, const char *path);

#endif
