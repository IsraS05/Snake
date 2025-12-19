#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "snake.h"



/* Affichage du score */
void drawScore(SDL_Renderer *renderer, TTF_Font *font, int score) {
    char text[16];
    sprintf(text, "Score: %d", score);
    SDL_Color white = {255, 255, 255, 255};
    SDL_Surface *surface = TTF_RenderText_Solid(font, text, white);
    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_Rect rect = {10, 10, surface->w, surface->h};
    SDL_RenderCopy(renderer, texture, NULL, &rect);
    SDL_FreeSurface(surface);
    SDL_DestroyTexture(texture);
}

/* Afficher "GAME OVER" */
void showGameOver(SDL_Renderer *renderer, TTF_Font *font) {
    SDL_Color red = {255, 0, 0, 255};
    SDL_Surface *surface = TTF_RenderText_Solid(font, "GAME OVER", red);
    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);

    int w, h;
    SDL_QueryTexture(texture, NULL, NULL, &w, &h);

    SDL_Rect rect = {
        (GRID_WIDTH * CELL_SIZE - w) / 2,
        (GRID_HEIGHT * CELL_SIZE - h) / 2,
        w, h
    };

    SDL_RenderCopy(renderer, texture, NULL, &rect);
    SDL_RenderPresent(renderer);

    SDL_FreeSurface(surface);
    SDL_DestroyTexture(texture);
}

/* Lecture/écriture high score */
int readHighScore() {
    FILE *f = fopen("highscore.txt","r");
    int score = 0;
    if (f) {
        fscanf(f,"%d",&score);
        fclose(f);
    }
    return score;
}

void writeHighScore(int score){
    FILE *f = fopen("highscore.txt","w");
    if (f) {
        fprintf(f,"%d",score);
        fclose(f);
    }
}

/* Menu de démarrage */
int showStartMenu(SDL_Renderer *renderer, TTF_Font *font, int highScore){
    SDL_Color white = {255,255,255,255};
    SDL_Event event;
    int start = 0;

    while(!start){
        SDL_SetRenderDrawColor(renderer,0,0,0,255);
        SDL_RenderClear(renderer);

        SDL_Surface *surface = TTF_RenderText_Solid(font,"SNAKE GAME",white);
        SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer,surface);
        int w,h;
        SDL_QueryTexture(texture,NULL,NULL,&w,&h);
        SDL_Rect rect = {(GRID_WIDTH*CELL_SIZE - w)/2,50,w,h};
        SDL_RenderCopy(renderer,texture,NULL,&rect);
        SDL_FreeSurface(surface); SDL_DestroyTexture(texture);

        surface = TTF_RenderText_Solid(font,"Press ENTER to Start",white);
        texture = SDL_CreateTextureFromSurface(renderer,surface);
        SDL_QueryTexture(texture,NULL,NULL,&w,&h);
        rect = (SDL_Rect){(GRID_WIDTH*CELL_SIZE - w)/2,150,w,h};
        SDL_RenderCopy(renderer,texture,NULL,&rect);
        SDL_FreeSurface(surface); SDL_DestroyTexture(texture);

        char buf[32]; sprintf(buf,"High Score: %d",highScore);
        surface = TTF_RenderText_Solid(font,buf,white);
        texture = SDL_CreateTextureFromSurface(renderer,surface);
        SDL_QueryTexture(texture,NULL,NULL,&w,&h);
        rect = (SDL_Rect){(GRID_WIDTH*CELL_SIZE - w)/2,250,w,h};
        SDL_RenderCopy(renderer,texture,NULL,&rect);
        SDL_FreeSurface(surface); SDL_DestroyTexture(texture);

        SDL_RenderPresent(renderer);

        while(SDL_PollEvent(&event)){
            if(event.type==SDL_QUIT) return 0;
            if(event.type==SDL_KEYDOWN){
                if(event.key.keysym.sym==SDLK_RETURN) start=1;
                if(event.key.keysym.sym==SDLK_ESCAPE) return 0;
            }
        }
        SDL_Delay(50);
    }
    return 1;
}

void countdownOverlay(SDL_Renderer *renderer, TTF_Font *font, Snake *snake, Food *food, Obstacles *obs, Config *cfg, Bonus *speedBonus, Bonus *wallBonus) {
    SDL_Color white = {255, 255, 255, 255};

    for (int i = 3; i > 0; i--) {
        /* Dessin du fond du jeu */
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        drawObstacles(renderer, obs);
        drawSnake(renderer, snake, cfg);
        drawFood(renderer, food);
        drawBonusSpeed(renderer, speedBonus);
        drawBonusWall(renderer, wallBonus);

        /* Dessin du compte à rebours */
        char buf[2];
        sprintf(buf, "%d", i);

        SDL_Surface *surface = TTF_RenderText_Solid(font, buf, white);
        SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);

        int w, h;
        SDL_QueryTexture(texture, NULL, NULL, &w, &h);
        SDL_Rect rect = {(GRID_WIDTH * CELL_SIZE - w) / 2, (GRID_HEIGHT * CELL_SIZE - h) / 2, w, h};

        SDL_RenderCopy(renderer, texture, NULL, &rect);

        SDL_RenderPresent(renderer);

        SDL_FreeSurface(surface);
        SDL_DestroyTexture(texture);

        SDL_Delay(1000); 
    }

    /*  Affichage "GO !"  */
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0); // pas de fond, juste le texte
    char goText[] = "GO!";
    SDL_Surface *surface = TTF_RenderText_Solid(font, goText, white);
    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);

    int w, h;
    SDL_QueryTexture(texture, NULL, NULL, &w, &h);
    SDL_Rect rect = {(GRID_WIDTH * CELL_SIZE - w) / 2, (GRID_HEIGHT * CELL_SIZE - h) / 2, w, h};

    SDL_RenderCopy(renderer, texture, NULL, &rect);
    SDL_RenderPresent(renderer);

    SDL_FreeSurface(surface);
    SDL_DestroyTexture(texture);

    SDL_Delay(500);
}
