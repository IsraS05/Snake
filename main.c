#include <C:/msys64/mingw64/include/SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "snake.h"



// Place la nourriture à une position aléatoire, sans tomber sur le serpent
void placeFood(Food *food, Snake *snake) {
    int valid = 0;
    while (!valid) {
        food->x = rand() % GRID_WIDTH;
        food->y = rand() % GRID_HEIGHT;
        valid = 1;

        // Vérifier que la nourriture ne tombe pas sur le serpent
        for (int i = 0; i < snake->length; i++) {
            if (snake->segments[i].x == food->x && snake->segments[i].y == food->y) {
                valid = 0;
                break;
            }
        }
    }
}

// Dessine la nourriture en rouge
void drawFood(SDL_Renderer *renderer, Food *food) {
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_Rect rect = { food->x * CELL_SIZE, food->y * CELL_SIZE, CELL_SIZE, CELL_SIZE };
    SDL_RenderFillRect(renderer, &rect);
}

int main(int argc, char* argv[]) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        printf("Erreur SDL_Init: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow(
        "Snake Test",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        GRID_WIDTH * CELL_SIZE,
        GRID_HEIGHT * CELL_SIZE,
        SDL_WINDOW_SHOWN
    );

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    srand((unsigned int)time(NULL)); // initialiser le générateur aléatoire

    Snake snake;
    initSnake(&snake);

    Food food;
    placeFood(&food, &snake); // placer la première nourriture

    int running = 1;
    SDL_Event event;

    while (running) {
        // Gestion des événements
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

        // Déplacement du serpent
        moveSnake(&snake);

        // Vérifier si le serpent mange la nourriture
        if (snake.segments[0].x == food.x && snake.segments[0].y == food.y) {
            // Ajouter un segment à la fin du serpent
            if (snake.length < MAX_LENGTH) {
                snake.segments[snake.length] = snake.segments[snake.length - 1];
                snake.length++;
            }
            placeFood(&food, &snake); // repositionner la nourriture
        }

        // Vérifier collision avec soi-même
        if (checkSelfCollision(&snake)) {
            printf("Game Over ! Le serpent s'est mordu.\n");
            running = 0;
        }

        // Dessin
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        drawSnake(renderer, &snake);
        drawFood(renderer, &food);

        SDL_RenderPresent(renderer);

        // Contrôle de la vitesse
        SDL_Delay(150);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
