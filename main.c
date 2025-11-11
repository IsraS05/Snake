#include <C:/msys64/mingw64/include/SDL2/SDL.h>
#include <C:/msys64/mingw64/include/SDL2/SDL_ttf.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "snake.h"

// --- Structures existantes ---
void placeFood(Food *food, Snake *snake) {
    int valid = 0;
    while (!valid) {
        food->x = rand() % GRID_WIDTH;
        food->y = rand() % GRID_HEIGHT;
        valid = 1;
        for (int i = 0; i < snake->length; i++) {
            if (snake->segments[i].x == food->x && snake->segments[i].y == food->y) {
                valid = 0;
                break;
            }
        }
    }
}

void drawFood(SDL_Renderer *renderer, Food *food) {
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_Rect rect = { food->x * CELL_SIZE, food->y * CELL_SIZE, CELL_SIZE, CELL_SIZE };
    SDL_RenderFillRect(renderer, &rect);
}

// --- Afficher le score ---
void drawScore(SDL_Renderer *renderer, TTF_Font *font, int score) {
    char text[32];
    sprintf(text, "Score: %d", score);

    SDL_Color white = {255, 255, 255, 255};
    SDL_Surface *surface = TTF_RenderText_Solid(font, text, white);
    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);

    SDL_Rect rect = {10, 10, surface->w, surface->h};
    SDL_RenderCopy(renderer, texture, NULL, &rect);

    SDL_FreeSurface(surface);
    SDL_DestroyTexture(texture);
}

// --- Nouvelle fonction pour afficher "GAME OVER" ---
// --- Nouvelle fonction pour afficher "GAME OVER" sans fond rouge ---
void showGameOver(SDL_Renderer *renderer, TTF_Font *font) {
    SDL_Color red = {255, 0, 0, 255}; // texte rouge

    SDL_Surface *surface = TTF_RenderText_Solid(font, "GAME OVER", red);
    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);

    int w, h;
    SDL_QueryTexture(texture, NULL, NULL, &w, &h);

    SDL_Rect rect = {
        (GRID_WIDTH * CELL_SIZE - w) / 2,
        (GRID_HEIGHT * CELL_SIZE - h) / 2,
        w, h
    };

    // Ne pas changer la couleur de fond, donc on garde l'écran tel quel
    SDL_RenderCopy(renderer, texture, NULL, &rect);
    SDL_RenderPresent(renderer);

    SDL_FreeSurface(surface);
    SDL_DestroyTexture(texture);
}

int main(int argc, char* argv[]) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        printf("Erreur SDL_Init: %s\n", SDL_GetError());
        return 1;
    }

    if (TTF_Init() == -1) {
        printf("Erreur TTF_Init: %s\n", TTF_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow(
        "Snake Game",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        GRID_WIDTH * CELL_SIZE,
        GRID_HEIGHT * CELL_SIZE,
        SDL_WINDOW_SHOWN
    );

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    TTF_Font *font = TTF_OpenFont("C:/Windows/Fonts/arial.ttf", 24); // Taille plus petite pour le score
    if (!font) {
        printf("Erreur de chargement police: %s\n", TTF_GetError());
        return 1;
    }

    srand((unsigned int)time(NULL));

    Snake snake;
    initSnake(&snake);

    Food food;
    placeFood(&food, &snake);

    int score = 0;  // initialiser le score
    int running = 1;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT)
                running = 0;

            if (event.type == SDL_KEYDOWN) {
                switch (event.key.keysym.sym) {
                    case SDLK_UP:    if (snake.dir != DOWN)  snake.dir = UP; break;
                    case SDLK_DOWN:  if (snake.dir != UP)    snake.dir = DOWN; break;
                    case SDLK_LEFT:  if (snake.dir != RIGHT) snake.dir = LEFT; break;
                    case SDLK_RIGHT: if (snake.dir != LEFT)  snake.dir = RIGHT; break;
                }
            }
        }

        moveSnake(&snake);

        // Collision avec soi-même
        if (checkSelfCollision(&snake)) {
            showGameOver(renderer, font);
            SDL_Delay(3000);
            running = 0;
            break;
        }

        // Manger la nourriture
        if (snake.segments[0].x == food.x && snake.segments[0].y == food.y) {
            if (snake.length < MAX_LENGTH) {
                snake.segments[snake.length] = snake.segments[snake.length - 1];
                snake.length++;
            }
            score += 10; // augmenter le score
            placeFood(&food, &snake);
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        drawSnake(renderer, &snake);
        drawFood(renderer, &food);
        drawScore(renderer, font, score); // afficher le score

        SDL_RenderPresent(renderer);

        int baseDelay = 150; // vitesse initiale
        int speed = baseDelay - (score / 50) * 10; // réduire le délai tous les 50 points
        if (speed < 50) speed = 50; // vitesse minimum
        SDL_Delay(speed);

    }

    // Nettoyage
    TTF_CloseFont(font);
    TTF_Quit();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
