/*
 * storage.c - Doc/ghi diem cao nhat (TV5).
 */
#include "storage.h"
#include <stddef.h>

#define HIGHSCORE_MAX_VALUE 9999999

#ifdef __EMSCRIPTEN__
#include <emscripten.h>

// Persist the two high scores in this browser profile (no server/database needed).
EM_JS(void, browser_load_scores, (int *classic, int *sprint), {
    let classicValue = 0;
    let sprintValue = 0;

    try {
        const raw = localStorage.getItem("snake2d_highscores_v1");
        if (raw) {
            const saved = JSON.parse(raw) || {};
            const c = Number(saved.classic);
            const s = Number(saved.sprint);
            if (Number.isInteger(c) && c >= 0 && c <= 9999999) classicValue = c;
            if (Number.isInteger(s) && s >= 0 && s <= 9999999) sprintValue = s;
        }
    } catch (error) {
        // If browser storage is disabled or contains invalid data, start at zero.
    }

    HEAP32[classic >> 2] = classicValue;
    HEAP32[sprint >> 2] = sprintValue;
});

EM_JS(int, browser_save_scores, (int classic, int sprint), {
    try {
        localStorage.setItem(
            "snake2d_highscores_v1",
            JSON.stringify({ classic: classic, sprint: sprint })
        );
        return 1;
    } catch (error) {
        return 0;
    }
});
#else
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

#define HEADER_LINE "SNAKE_HIGHSCORE v1"

/* Xoa ky tu xuong dong / khoang trang cuoi chuoi */
static void TrimRight(char *s)
{
    size_t n = strlen(s);
    while (n > 0 && (s[n - 1] == '\n' || s[n - 1] == '\r' ||
                     s[n - 1] == ' '  || s[n - 1] == '\t')) {
        s[--n] = '\0';
    }
}

/* Chuyen chuoi -> so nguyen, chi chap nhan so hop le trong [0, MAX] */
static bool ParseScore(const char *text, int *out)
{
    char *end = NULL;
    long v;

    if (text == NULL || *text == '\0') return false;

    errno = 0;
    v = strtol(text, &end, 10);
    if (errno != 0 || end == text || *end != '\0') return false;
    if (v < 0 || v > HIGHSCORE_MAX_VALUE) return false;

    *out = (int)v;
    return true;
}
#endif

void scores_load(ScoreTable *scores, const char *path)
{
#ifdef __EMSCRIPTEN__
    (void)path;
    if (scores == NULL) return;
    *scores = (ScoreTable){0};
    browser_load_scores(&scores->classic, &scores->sprint);
#else
    char line[128];
    *scores = (ScoreTable){0};
    if (path == NULL) return;

    FILE *file = fopen(path, "r");
    if (file == NULL) return;
    if (fgets(line, sizeof line, file) == NULL) {
        fclose(file);
        return;
    }

    TrimRight(line);
    if (strcmp(line, HEADER_LINE) == 0) {
        while (fgets(line, sizeof line, file) != NULL) {
            if (strchr(line, '\n') == NULL && !feof(file)) {
                int ch;
                do {
                    ch = fgetc(file);
                } while (ch != '\n' && ch != EOF);
                continue;
            }

            TrimRight(line);
            char *separator = strchr(line, '=');
            if (separator == NULL) continue;

            *separator = '\0';
            int value;
            if (!ParseScore(separator + 1, &value)) continue;

            if (strcmp(line, "classic") == 0) scores->classic = value;
            if (strcmp(line, "sprint") == 0) scores->sprint = value;
        }
    }
    fclose(file);
#endif
}

bool scores_record(ScoreTable *scores, GameMode mode, int score)
{
    if (mode != MODE_CLASSIC && mode != MODE_SPRINT) return false;

    int *best = mode == MODE_CLASSIC ? &scores->classic : &scores->sprint;
    if (score <= *best || score > HIGHSCORE_MAX_VALUE) return false;

    *best = score;
    return true;
}

bool scores_save(const ScoreTable *scores, const char *path)
{
#ifdef __EMSCRIPTEN__
    (void)path;
    if (scores == NULL) return false;
    return browser_save_scores(scores->classic, scores->sprint) != 0;
#else
    if (path == NULL) return false;

    char temporary[512];
    int length = snprintf(temporary, sizeof temporary, "%s.tmp", path);
    if (length < 0 || length >= (int)sizeof temporary) return false;

    FILE *file = fopen(temporary, "w");
    if (file == NULL) return false;

    bool written = fprintf(file, "%s\nclassic=%d\nsprint=%d\n",
                           HEADER_LINE, scores->classic, scores->sprint) >= 0;
    if (fclose(file) != 0) written = false;

    if (written) {
#ifdef _WIN32
        if (MoveFileExA(temporary, path, MOVEFILE_REPLACE_EXISTING)) return true;
#else
        if (rename(temporary, path) == 0) return true;
#endif
    }

    remove(temporary);
    return false;
#endif
}
