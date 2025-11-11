#ifndef SNAKE_H
#define SNAKE_H

#include <C:/msys64/mingw64/include/SDL2/SDL.h>

// --- Grille et serpent ---
#define GRID_WIDTH 20
#define GRID_HEIGHT 20
#define CELL_SIZE 20
#define MAX_LENGTH 100

typedef enum { UP, DOWN, LEFT, RIGHT } Direction;

typedef struct {
    int x, y;
} Segment;

typedef struct {
    Segment segments[MAX_LENGTH];
    int length;
    Direction dir;
} Snake;

void initSnake(Snake *snake);
void moveSnake(Snake *snake);
void drawSnake(SDL_Renderer *renderer, Snake *snake);
int checkSelfCollision(Snake *snake);

// --- Food ---
typedef struct {
    int x, y;
} Food;

// --- Obstacles ---
#define MAX_OBSTACLES 20

typedef struct {
    int x, y;
} Obstacle;

typedef struct {
    Obstacle list[MAX_OBSTACLES];
    int count;
} Obstacles;

// --- Fonctions ---
void placeFood(Food *food, Snake *snake, Obstacles *obs); // utiliser Obstacles* ici
void drawFood(SDL_Renderer *renderer, Food *food);

void placeObstacles(Obstacles *obs, Snake *snake, Food *food);
void drawObstacles(SDL_Renderer *renderer, Obstacles *obs);
int checkObstacleCollision(Snake *snake, Obstacles *obs);

#endif
