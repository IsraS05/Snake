#include "snake.h"
#include <C:/msys64/mingw64/include/SDL2/SDL.h>
#include <stdlib.h>
#include <time.h>

// --- Snake ---
void initSnake(Snake *snake) {
    snake->length = 3;
    snake->dir = RIGHT;
    snake->segments[0].x = GRID_WIDTH / 2;
    snake->segments[0].y = GRID_HEIGHT / 2;
    for (int i = 1; i < snake->length; i++) {
        snake->segments[i].x = snake->segments[i - 1].x - 1;
        snake->segments[i].y = snake->segments[i - 1].y;
    }
}

void moveSnake(Snake *snake) {
    // Déplacer les segments
    for (int i = snake->length - 1; i > 0; i--) {
        snake->segments[i] = snake->segments[i - 1];
    }

    // Déplacer la tête
    switch (snake->dir) {
        case UP:    snake->segments[0].y--; break;
        case DOWN:  snake->segments[0].y++; break;
        case LEFT:  snake->segments[0].x--; break;
        case RIGHT: snake->segments[0].x++; break;
    }

    // Wrap-around
    if (snake->segments[0].x < 0) snake->segments[0].x = GRID_WIDTH - 1;
    if (snake->segments[0].x >= GRID_WIDTH) snake->segments[0].x = 0;
    if (snake->segments[0].y < 0) snake->segments[0].y = GRID_HEIGHT - 1;
    if (snake->segments[0].y >= GRID_HEIGHT) snake->segments[0].y = 0;
}

void drawSnake(SDL_Renderer *renderer, Snake *snake) {
    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
    for (int i = 0; i < snake->length; i++) {
        SDL_Rect rect = {
            snake->segments[i].x * CELL_SIZE,
            snake->segments[i].y * CELL_SIZE,
            CELL_SIZE, CELL_SIZE
        };
        SDL_RenderFillRect(renderer, &rect);
    }
}

int checkSelfCollision(Snake *snake) {
    for (int i = 1; i < snake->length; i++) {
        if (snake->segments[0].x == snake->segments[i].x &&
            snake->segments[0].y == snake->segments[i].y) {
            return 1;
        }
    }
    return 0;
}

// --- Food ---
void placeFood(Food *food, Snake *snake, Obstacles *obs) {
    int valid = 0;
    while (!valid) {
        food->x = rand() % GRID_WIDTH;
        food->y = rand() % GRID_HEIGHT;
        valid = 1;
        for (int i = 0; i < snake->length; i++)
            if (snake->segments[i].x == food->x &&
                snake->segments[i].y == food->y)
                valid = 0;
        if (obs) {
            for (int i = 0; i < obs->count; i++)
                if (food->x == obs->list[i].x && food->y == obs->list[i].y)
                    valid = 0;
        }
    }
}

void drawFood(SDL_Renderer *renderer, Food *food) {
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_Rect rect = { food->x * CELL_SIZE, food->y * CELL_SIZE, CELL_SIZE, CELL_SIZE };
    SDL_RenderFillRect(renderer, &rect);
}

// --- Obstacles ---
void placeObstacles(Obstacles *obs, Snake *snake, Food *food) {
    obs->count = MAX_OBSTACLES;
    for (int i = 0; i < obs->count; i++) {
        int valid = 0;
        while (!valid) {
            obs->list[i].x = rand() % GRID_WIDTH;
            obs->list[i].y = rand() % GRID_HEIGHT;
            valid = 1;
            for (int j = 0; j < snake->length; j++)
                if (obs->list[i].x == snake->segments[j].x &&
                    obs->list[i].y == snake->segments[j].y)
                    valid = 0;
            if (food && obs->list[i].x == food->x && obs->list[i].y == food->y)
                valid = 0;
        }
    }
}

void drawObstacles(SDL_Renderer *renderer, Obstacles *obs) {
    SDL_SetRenderDrawColor(renderer, 128, 128, 128, 255);
    for (int i = 0; i < obs->count; i++) {
        SDL_Rect rect = {
            obs->list[i].x * CELL_SIZE,
            obs->list[i].y * CELL_SIZE,
            CELL_SIZE, CELL_SIZE
        };
        SDL_RenderFillRect(renderer, &rect);
    }
}

int checkObstacleCollision(Snake *snake, Obstacles *obs) {
    for (int i = 0; i < obs->count; i++) {
        if (snake->segments[0].x == obs->list[i].x &&
            snake->segments[0].y == obs->list[i].y)
            return 1;
    }
    return 0;
}
