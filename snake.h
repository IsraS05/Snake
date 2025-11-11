#ifndef SNAKE_H
#define SNAKE_H

#include <C:/msys64/mingw64/include/SDL2/SDL.h>

#define CELL_SIZE 20
#define GRID_WIDTH 32
#define GRID_HEIGHT 24
#define MAX_LENGTH 100

typedef struct { int x, y; } Segment;

typedef enum { UP, DOWN, LEFT, RIGHT } Direction;

typedef struct {
    Segment segments[MAX_LENGTH];
    int length;
    Direction dir;
} Snake;

void initSnake(Snake *snake);
void drawSnake(SDL_Renderer *renderer, Snake *snake);
void moveSnake(Snake *snake); // ← déclaration ajoutée

#endif

typedef struct {
    int x, y;
} Food;

int checkSelfCollision(Snake *snake);


