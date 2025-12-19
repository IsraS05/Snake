#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "snake.h"
#include "fonction.h"



int main(int argc, char* argv[]){

    Config cfg;

    /* Lecture du fichier config.txt */
    if (!loadConfig("config.txt", &cfg)) {
        printf("Config par défaut chargée.\n");
        cfg.body_r = 0;   cfg.body_g = 255; cfg.body_b = 0;
        cfg.head_r = 51;  cfg.head_g = 0;   cfg.head_b = 0;
        cfg.size   = 10;
        cfg.speed  = 10;
    }

    
    if(SDL_Init(SDL_INIT_VIDEO)!=0){
        printf("Erreur SDL_Init: %s\n",SDL_GetError());
        return 1;
    }
    if(TTF_Init()==-1){
        printf("Erreur TTF_Init: %s\n",TTF_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow(
        "Snake Game",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        GRID_WIDTH*CELL_SIZE, GRID_HEIGHT*CELL_SIZE,
        SDL_WINDOW_SHOWN
    );
    if (!window) {
        printf("Erreur SDL_CreateWindow: %s\n", SDL_GetError());
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window,-1,SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        printf("Erreur SDL_CreateRenderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    TTF_Font *font = TTF_OpenFont("C:/Windows/Fonts/arial.ttf",24);
    if(!font){
        printf("Erreur chargement police: %s\n",TTF_GetError());
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    srand((unsigned int)time(NULL));

    int highScore = readHighScore();
    if(!showStartMenu(renderer,font,highScore)){
        TTF_CloseFont(font); TTF_Quit();
        SDL_DestroyRenderer(renderer); SDL_DestroyWindow(window); SDL_Quit();
        return 0;
    }

    Snake snake;
    initSnake(&snake, &cfg);

    Food food;
    Obstacles obstacles;

    
    Bonus speedBonus;  speedBonus.active = 0;  
    Bonus wallBonus;   wallBonus.active  = 0;  

    
    Uint32 speedEndTime = 0;   
    Uint32 wallEndTime  = 0;

    /* placement initia l*/
    placeObstacles(&obstacles, &snake, NULL);
    placeFood(&food, &snake, &obstacles);

    /* Compte à rebours avant le début du jeu */
    countdownOverlay(renderer, font, &snake, &food, &obstacles, &cfg, &speedBonus, &wallBonus);

    int score = 0;
    int running = 1;
    SDL_Event event;

    while(running){
        /*  gestion des événements */
        while(SDL_PollEvent(&event)){
            if(event.type==SDL_QUIT) running=0;
            if(event.type==SDL_KEYDOWN){
                switch(event.key.keysym.sym){
                    case SDLK_UP:    if(snake.dir!=DOWN)  snake.dir=UP; break;
                    case SDLK_DOWN:  if(snake.dir!=UP)    snake.dir=DOWN; break;
                    case SDLK_LEFT:  if(snake.dir!=RIGHT) snake.dir=LEFT; break;
                    case SDLK_RIGHT: if(snake.dir!=LEFT)  snake.dir=RIGHT; break;
                }
            }
        }

        
        moveSnake(&snake);

        /* état des bonus  */ 
        Uint32 now = SDL_GetTicks();
        int speedActive = (speedEndTime != 0 && now < speedEndTime);
        int wallActive  = (wallEndTime  != 0 && now < wallEndTime);

        if (!speedActive) speedEndTime = 0;
        if (!wallActive)  wallEndTime  = 0;

        /* collisions mortelles */
        int hitObstacle = 0;
        if (!wallActive && checkObstacleCollision(&snake,&obstacles)) {
            hitObstacle = 1;
        }

        if (hitObstacle || checkSelfCollision(&snake)) {
            showGameOver(renderer, font);
            running = 0;
            break;
        }

        /*  collision avec la nourriture */
        if(snake.segments[0].x==food.x && snake.segments[0].y==food.y){
            if(snake.length<MAX_LENGTH){
                snake.segments[snake.length]=snake.segments[snake.length-1];
                snake.length++;
            }
            score+=10;
            placeFood(&food,&snake,&obstacles);
        }

        /* collision avec le bonus vitesse  */ 
        if (speedBonus.active &&
            snake.segments[0].x == speedBonus.x &&
            snake.segments[0].y == speedBonus.y) {

            speedBonus.active = 0;
            speedEndTime = SDL_GetTicks() + 5000;   
        }

        /* collision avec le bonus ghost obstacles */
        if (wallBonus.active &&
            snake.segments[0].x == wallBonus.x &&
            snake.segments[0].y == wallBonus.y) {

            wallBonus.active = 0;
            wallEndTime = SDL_GetTicks() + 5000;    
        }

        /* apparition aléatoire du bonus vitesse */
        if (!speedBonus.active) {
            int r = rand() % 300;    
            if (r < 10) {
                placeBonus(&speedBonus, &snake, &obstacles, &food);
            }
        }

        /* apparition aléatoire du bonus ghost obstacles */
        if (!wallBonus.active) {
            int r = rand() % 300;
            if (r < 10) {
                placeBonus(&wallBonus, &snake, &obstacles, &food);
            }
        }

        /*  rendu */
        SDL_SetRenderDrawColor(renderer,0,0,0,255);
        SDL_RenderClear(renderer);

        drawObstacles(renderer,&obstacles);
        drawSnake(renderer, &snake, &cfg);
        drawFood(renderer,&food);
        drawBonusSpeed(renderer,&speedBonus);  
        drawBonusWall(renderer,&wallBonus);    
        drawScore(renderer,font,score);

        SDL_RenderPresent(renderer);

        /* gestion de la vitesse */
       int delay = 1000 / cfg.speed;   
        /*  accélération liée au score  */
        delay -= score / 5;
        if (delay < 50) delay = 50;

        /*  bonus vitesse  */
        if (speedActive) {
            delay /= 1.5;
            if (delay < 20) delay = 20;
        }

        SDL_Delay(delay);
    }

    if(score>highScore) writeHighScore(score);

    TTF_CloseFont(font);
    TTF_Quit();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
