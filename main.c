#include <SDL2/SDL_events.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_video.h>
#include <stdio.h>
#include <SDL2/SDL.h>
#include <stdbool.h>


static SDL_Window *sdl_window;
static SDL_Renderer *sdl_renderer;
static SDL_Event sdl_event;
static SDL_bool sdl_quit;

int player[4] = {0,0,50, 200};
int p_movement[2] = {0,0};

int enemy[4] = {950,0,50, 200};
int e_movement[2] = {0,0};

int ball[3] = {70,0,50};
int b_movement[2] = {2,2};

static void sdl_process_event(SDL_Event *event){
    switch(event->type){

        case SDL_KEYDOWN:
            SDL_Keycode key = event->key.keysym.sym;

            if(key==SDLK_s)
                // player[1]+= 10;
                p_movement[1] = +10;

            if(key==SDLK_w)
                // player[1]-= 10;
                p_movement[1] = -10;

            if(key==SDLK_i)
                // player[1]+= 10;
                e_movement[1] = +10;

            if(key==SDLK_j)
                // player[1]-= 10;
                e_movement[1] = -10;
                
            break;

        case SDL_KEYUP:
            key = event->key.keysym.sym;

            if(key==SDLK_s)
                // player[1]+= 10;
                p_movement[1] = 0;

            if(key==SDLK_w)
                // player[1]-= 10;
                p_movement[1]  = 0;

            if(key==SDLK_i)
                // player[1]+= 10;
                e_movement[1] = 0;

            if(key==SDLK_j)
                // player[1]-= 10;
                e_movement[1] = 0;

            break;

        case SDL_QUIT:{
            sdl_quit = true;
        }
    }
}

int collision(int x1, int y1, int l1, int b1, int x2, int y2, int l2, int b2){
    if(abs(x1-x2)<=l1 && abs(y2-y1)<=50+b1)
        return 1;
    return 0;
}

int update(){

    if(collision(ball[0], ball[1], 50, 50, enemy[0], enemy[1], enemy[2], enemy[3])|| collision(ball[0], ball[1], 50, 50, player[0], player[1], player[2], player[3])){
        b_movement[0] *= -1;
        ball[0]+= b_movement[0]*2;
    }

    if(ball[1]>950){
        // b_movement[0] *= -1;
        b_movement[1] *= -1;
    }

    if(ball[1]<0){
        // b_movement[0] *= -1;
        b_movement[1] *= -1;
    }

    ball[0] += b_movement[0];
    ball[1] += b_movement[1];

    // use switch case for movement
    if(player[1]<=0 && p_movement[1]<0)
        return 0;
    if(player[1]>=800&& p_movement[1]>0)
        return 0;
    player[1]+=p_movement[1];

    if(enemy[1]<=0 && e_movement[1]<0)
        return 0;
    if(enemy[1]>=800&& e_movement[1]>0)
        return 0;
    enemy[1]+=e_movement[1];

    return 0;
}

int render(SDL_Renderer* renderer){
    SDL_SetRenderDrawColor(renderer, 20, 20, 40, 255);
        SDL_RenderClear(renderer);

        SDL_Rect player_rect;
        player_rect.x = player[0]; 
        player_rect.y = player[1];  
        player_rect.w = player[2];  
        player_rect.h = player[3]; 

        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255); 
        SDL_RenderFillRect(renderer, &player_rect);

        SDL_Rect ball_rect;
        ball_rect.x = ball[0]; 
        ball_rect.y = ball[1];  
        ball_rect.w = ball[2];  
        ball_rect.h = ball[2]; 

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255); 
        SDL_RenderFillRect(renderer, &ball_rect);

        SDL_Rect enemy_rect;
        enemy_rect.x = enemy[0]; 
        enemy_rect.y = enemy[1];  
        enemy_rect.w = enemy[2];  
        enemy_rect.h = enemy[3]; 

        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255); 
        SDL_RenderFillRect(renderer, &enemy_rect);

        SDL_RenderPresent(renderer);
    return 0;
}

int main(){
    SDL_Init(SDL_INIT_VIDEO);

    sdl_window = SDL_CreateWindow("pong", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, 1000,1000, SDL_WINDOW_RESIZABLE);

    // just to check if window creation failed
    if(sdl_window == NULL)
{
    printf("Window error: %s\n", SDL_GetError());
    return 1;
}





// for me it doesnt show window until something is drawn on it
    SDL_Renderer* renderer =
    SDL_CreateRenderer(sdl_window, -1, 0);
    SDL_RenderPresent(renderer);

    SDL_Event event;
    while(!sdl_quit){

        // input
        while( SDL_PollEvent(&sdl_event)){
            sdl_process_event(&sdl_event);

        }

        update();

        render(renderer);

        SDL_Delay(16);

    }

    return 0;
}