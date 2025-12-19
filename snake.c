#include "snake.h"
#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include <string.h>



/*  Snake  */
void initSnake(Snake *snake, Config *cfg) {
    snake->length = cfg->size;   
    if (snake->length < 3) snake->length = 3; 

    snake->dir = RIGHT;

    /* Positionner la tête au centre de la map (grille) */
    snake->segments[0].x = GRID_WIDTH / 2;
    snake->segments[0].y = GRID_HEIGHT / 2;

    /*  Placer le crops derière la tête    */
    for (int i = 1; i < snake->length; i++) {
        snake->segments[i].x = snake->segments[i - 1].x - 1;
        snake->segments[i].y = snake->segments[i - 1].y;
    }
}

void moveSnake(Snake *snake) {
    /* Déplacer le crops */
    for (int i = snake->length - 1; i > 0; i--) {
        snake->segments[i] = snake->segments[i - 1];
    }

    /*   Déplacer la tête  */
    switch (snake->dir) {
        case UP:    snake->segments[0].y--; break;
        case DOWN:  snake->segments[0].y++; break;
        case LEFT:  snake->segments[0].x--; break;
        case RIGHT: snake->segments[0].x++; break;
    }

    /*  Wrap-around */
    if (snake->segments[0].x < 0)              snake->segments[0].x = GRID_WIDTH - 1;
    if (snake->segments[0].x >= GRID_WIDTH)    snake->segments[0].x = 0;
    if (snake->segments[0].y < 0)              snake->segments[0].y = GRID_HEIGHT - 1;
    if (snake->segments[0].y >= GRID_HEIGHT)   snake->segments[0].y = 0;
}


/*  Dessiner le serpent */
void drawSnake(SDL_Renderer *renderer, Snake *snake, Config *cfg) {
    SDL_Rect rect;
    rect.w = CELL_SIZE;
    rect.h = CELL_SIZE;

    for(int i = 0; i < snake->length; i++){
        rect.x = snake->segments[i].x * CELL_SIZE;
        rect.y = snake->segments[i].y * CELL_SIZE;

        if(i == 0)
            SDL_SetRenderDrawColor(renderer, cfg->head_r, cfg->head_g, cfg->head_b, 255);
        else
            SDL_SetRenderDrawColor(renderer, cfg->body_r, cfg->body_g, cfg->body_b, 255);

        SDL_RenderFillRect(renderer, &rect);
    }
}


/* personnaliser le serpent */
int loadConfig(const char *filename, Config *cfg) {
    FILE *f = fopen(filename, "r");
    if (!f) return 0;

    char line[128];
    while (fgets(line, sizeof(line), f)) {
        if (strncmp(line, "body_color=", 11) == 0) {
            sscanf(line + 11, "%d,%d,%d", &cfg->body_r, &cfg->body_g, &cfg->body_b);
        } else if (strncmp(line, "head_color=", 11) == 0) {
            sscanf(line + 11, "%d,%d,%d", &cfg->head_r, &cfg->head_g, &cfg->head_b);
        } else if (strncmp(line, "size=", 5) == 0) {
            sscanf(line + 5, "%d", &cfg->size);
        } else if (strncmp(line, "speed=", 6) == 0) {
            sscanf(line + 6, "%d", &cfg->speed);
        }
    }
    fclose(f);
    return 1;
}


/*  Detecter les collisions avec le corps */
int checkSelfCollision(Snake *snake) {
    for (int i = 1; i < snake->length; i++) {
        if (snake->segments[0].x == snake->segments[i].x &&
            snake->segments[0].y == snake->segments[i].y) {
            return 1;
        }
    }
    return 0;
}

/*  Detecter les collisions avec les obstacles */
int checkObstacleCollision(Snake *snake, Obstacles *obs) {
    for (int i = 0; i < obs->count; i++) {
        if (snake->segments[0].x == obs->list[i].x &&
            snake->segments[0].y == obs->list[i].y) {
            return 1;
        }
    }
    return 0;
}

/*  Food */
void placeFood(Food *food, Snake *snake, Obstacles *obs) {
    int valid = 0;
    while (!valid) {
        food->x = rand() % GRID_WIDTH;
        food->y = rand() % GRID_HEIGHT;
        valid = 1;

            /*  Pas sur le serpent */
             for (int i = 0; i < snake->length; i++) {
            if (snake->segments[i].x == food->x &&
                snake->segments[i].y == food->y) {
                valid = 0;
            }
        }

        /*  Pas sur un obstacle */
        if (obs) {
            for (int i = 0; i < obs->count; i++) {
                if (obs->list[i].x == food->x &&
                    obs->list[i].y == food->y) {
                    valid = 0;
                }
            }
        }
    }
}


void drawFood(SDL_Renderer *renderer, Food *food) {
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_Rect rect = {
        food->x * CELL_SIZE,
        food->y * CELL_SIZE,
        CELL_SIZE, CELL_SIZE
    };
    SDL_RenderFillRect(renderer, &rect);
}

/* Obstacles */
void placeObstacles(Obstacles *obs, Snake *snake, Food *food) {
    obs->count = MAX_OBSTACLES;

    for (int i = 0; i < obs->count; i++) {
        int valid = 0;
        while (!valid) {
            obs->list[i].x = rand() % GRID_WIDTH;
            obs->list[i].y = rand() % GRID_HEIGHT;
            valid = 1;

            /* Pas sur le serpent */
            for (int j = 0; j < snake->length; j++) {
                if (obs->list[i].x == snake->segments[j].x &&
                    obs->list[i].y == snake->segments[j].y) {
                    valid = 0;
                }
            }

            // Pas sur la food
            if (food &&
                obs->list[i].x == food->x &&
                obs->list[i].y == food->y) {
                valid = 0;
            }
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


/* Bonus */
void placeBonus(Bonus *bonus, Snake *snake, Obstacles *obs, Food *food) {
    int valid = 0;
    while (!valid) {
        bonus->x = rand() % GRID_WIDTH;
        bonus->y = rand() % GRID_HEIGHT;
        valid = 1;

        /* Pas sur le serpent*/
        for (int i = 0; i < snake->length; i++) {
            if (snake->segments[i].x == bonus->x &&
                snake->segments[i].y == bonus->y) {
                valid = 0;
            }
        }

        /* Pas sur un obstacle*/
        if (obs) {
            for (int i = 0; i < obs->count; i++) {
                if (obs->list[i].x == bonus->x &&
                    obs->list[i].y == bonus->y) {
                    valid = 0;
                }
            }
        }

        /* Pas sur la food */
        if (food &&
            food->x == bonus->x &&
            food->y == bonus->y) {
            valid = 0;
        }
    }

    bonus->active = 1;
}

/* Bleu = bonus vitesse*/
void drawBonusSpeed(SDL_Renderer *renderer, Bonus *bonus) {
    if (!bonus->active) return;

    SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255); 
    SDL_Rect rect = {
        bonus->x * CELL_SIZE,
        bonus->y * CELL_SIZE,
        CELL_SIZE, CELL_SIZE
    };
    SDL_RenderFillRect(renderer, &rect);
}

/*Blanc = bonus ghost obstacles*/ 
void drawBonusWall(SDL_Renderer *renderer, Bonus *bonus) {
    if (!bonus->active) return;

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255); 
    SDL_Rect rect = {
        bonus->x * CELL_SIZE,
        bonus->y * CELL_SIZE,
        CELL_SIZE, CELL_SIZE
    };
    SDL_RenderFillRect(renderer, &rect);
}
