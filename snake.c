#include <C:/msys64/mingw64/include/SDL2/SDL.h>
#include "snake.h"

void initSnake(Snake *snake) {
    snake->length = 3;
    snake->segments[0].x = GRID_WIDTH / 2;
    snake->segments[0].y = GRID_HEIGHT / 2;
    snake->segments[1].x = snake->segments[0].x - 1;
    snake->segments[1].y = snake->segments[0].y;
    snake->segments[2].x = snake->segments[1].x - 1;
    snake->segments[2].y = snake->segments[1].y;
    snake->dir = RIGHT;
}

void drawSnake(SDL_Renderer *renderer, Snake *snake) {
    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
    for (int i = 0; i < snake->length; i++) {
        SDL_Rect rect = {
            snake->segments[i].x * CELL_SIZE,
            snake->segments[i].y * CELL_SIZE,
            CELL_SIZE,
            CELL_SIZE
        };
        SDL_RenderFillRect(renderer, &rect);
    }
}

void moveSnake(Snake *snake) {
    // Déplacer le corps du serpent (de la queue vers la tête)
    for (int i = snake->length - 1; i > 0; i--) {
        snake->segments[i] = snake->segments[i - 1];
    }

    // Déplacer la tête selon la direction
    switch (snake->dir) {
        case UP:
            snake->segments[0].y = (snake->segments[0].y - 1 + GRID_HEIGHT) % GRID_HEIGHT;
            break;
        case DOWN:
            snake->segments[0].y = (snake->segments[0].y + 1) % GRID_HEIGHT;
            break;
        case LEFT:
            snake->segments[0].x = (snake->segments[0].x - 1 + GRID_WIDTH) % GRID_WIDTH;
            break;
        case RIGHT:
            snake->segments[0].x = (snake->segments[0].x + 1) % GRID_WIDTH;
            break;
    }
}



// Retourne 1 si la tête touche le corps, sinon 0
int checkSelfCollision(Snake *snake) {
    for (int i = 1; i < snake->length; i++) {
        if (snake->segments[0].x == snake->segments[i].x &&
            snake->segments[0].y == snake->segments[i].y) {
            return 1;
        }
    }
    return 0;
}



