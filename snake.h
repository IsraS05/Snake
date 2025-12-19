#ifndef SNAKE_H
#define SNAKE_H

#include <SDL2/SDL.h>

// --- Grille et serpent ---
#define GRID_WIDTH  25
#define GRID_HEIGHT 25
#define CELL_SIZE   20
#define MAX_LENGTH  100

typedef enum { UP, DOWN, LEFT, RIGHT } Direction;

// --- Segments et serpent ---
typedef struct {
    int x, y;
} Segment;

typedef struct {
    Segment  segments[MAX_LENGTH];
    int      length;
    Direction dir;
} Snake;

typedef struct {
    int body_r, body_g, body_b;
    int head_r, head_g, head_b;
    int size;
    int speed;
} Config;

int loadConfig(const char *filename, Config *cfg);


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
    int      count;
} Obstacles;

// --- Bonus générique (utilisé pour les deux bonus) ---
typedef struct {
    int x, y;
    int active;   // 0 = pas présent, 1 = visible sur la map
} Bonus;

// --- Fonctions serpent ---
void initSnake(Snake *snake, Config *cfg);
void moveSnake(Snake *snake);
void drawSnake(SDL_Renderer *renderer, Snake *snake, Config *cfg);
int  checkSelfCollision(Snake *snake);

// --- Food ---
void placeFood(Food *food, Snake *snake, Obstacles *obs);
void drawFood(SDL_Renderer *renderer, Food *food);

// --- Obstacles ---
void placeObstacles(Obstacles *obs, Snake *snake, Food *food);
void drawObstacles(SDL_Renderer *renderer, Obstacles *obs);
int  checkObstacleCollision(Snake *snake, Obstacles *obs);

// --- Bonus (communs) ---
void placeBonus(Bonus *bonus, Snake *snake, Obstacles *obs, Food *food);
void drawBonusSpeed(SDL_Renderer *renderer, Bonus *bonus);  // bleu = speed
void drawBonusWall(SDL_Renderer *renderer, Bonus *bonus);   // blanc = ghost obstacles

#endif
