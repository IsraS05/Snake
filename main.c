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

// --- Afficher "GAME OVER" ---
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

    // afficher seulement le texte, sans modifier le fond
    SDL_RenderCopy(renderer, texture, NULL, &rect);
    SDL_RenderPresent(renderer);

    SDL_FreeSurface(surface);
    SDL_DestroyTexture(texture);
}

// --- Lire et écrire le high score ---
int readHighScore() {
    FILE *f = fopen("highscore.txt", "r");
    int score = 0;
    if (f) {
        fscanf(f, "%d", &score);
        fclose(f);
    }
    return score;
}

void writeHighScore(int score) {
    FILE *f = fopen("highscore.txt", "w");
    if (f) {
        fprintf(f, "%d", score);
        fclose(f);
    }
}

// --- Afficher le menu de démarrage ---
int showStartMenu(SDL_Renderer *renderer, TTF_Font *font, int highScore) {
    SDL_Color white = {255, 255, 255, 255};
    SDL_Event event;
    int start = 0;

    while (!start) {
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        // Titre
        SDL_Surface *surface = TTF_RenderText_Solid(font, "SNAKE GAME", white);
        SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
        int w, h;
        SDL_QueryTexture(texture, NULL, NULL, &w, &h);
        SDL_Rect rect = {(GRID_WIDTH*CELL_SIZE - w)/2, 50, w, h};
        SDL_RenderCopy(renderer, texture, NULL, &rect);
        SDL_FreeSurface(surface);
        SDL_DestroyTexture(texture);

        // Press ENTER
        surface = TTF_RenderText_Solid(font, "Press ENTER to Start", white);
        texture = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_QueryTexture(texture, NULL, NULL, &w, &h);
        rect = (SDL_Rect){(GRID_WIDTH*CELL_SIZE - w)/2, 150, w, h};
        SDL_RenderCopy(renderer, texture, NULL, &rect);
        SDL_FreeSurface(surface);
        SDL_DestroyTexture(texture);

        // High score
        char buf[32];
        sprintf(buf, "High Score: %d", highScore);
        surface = TTF_RenderText_Solid(font, buf, white);
        texture = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_QueryTexture(texture, NULL, NULL, &w, &h);
        rect = (SDL_Rect){(GRID_WIDTH*CELL_SIZE - w)/2, 250, w, h};
        SDL_RenderCopy(renderer, texture, NULL, &rect);
        SDL_FreeSurface(surface);
        SDL_DestroyTexture(texture);

        SDL_RenderPresent(renderer);

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) return 0;
            if (event.type == SDL_KEYDOWN) {
                if (event.key.keysym.sym == SDLK_RETURN) start = 1;
                if (event.key.keysym.sym == SDLK_ESCAPE) return 0;
            }
        }
        SDL_Delay(50);
    }
    return 1;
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

    TTF_Font *font = TTF_OpenFont("C:/Windows/Fonts/arial.ttf", 24);
    if (!font) {
        printf("Erreur de chargement police: %s\n", TTF_GetError());
        return 1;
    }

    srand((unsigned int)time(NULL));

    // Lire high score
    int highScore = readHighScore();
    if (!showStartMenu(renderer, font, highScore)) {
        TTF_CloseFont(font);
        TTF_Quit();
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 0;
    }

    Snake snake;
    initSnake(&snake);

    Food food;
    placeFood(&food, &snake);

    int score = 0;
    int running = 1;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) running = 0;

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
            score += 10;
            placeFood(&food, &snake);
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        drawSnake(renderer, &snake);
        drawFood(renderer, &food);
        drawScore(renderer, font, score);

        SDL_RenderPresent(renderer);

        // Accélération selon le score
        int baseDelay = 150;
        int speed = baseDelay - (score / 50) * 10;
        if (speed < 50) speed = 50;
        SDL_Delay(speed);
    }

    // Mettre à jour le high score si nécessaire
    if (score > highScore) writeHighScore(score);

    TTF_CloseFont(font);
    TTF_Quit();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
