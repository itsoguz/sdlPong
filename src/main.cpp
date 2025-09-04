#include <iostream>
#include <SDL3/SDL.h>

const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 600;
const int PADDLE_WIDTH = 20;
const int PADDLE_HEIGHT = 100;
const int BALL_SIZE = 15;
int SCORE=0;

SDL_Event event;

bool quit = false;

struct Paddle{
    float x,y;
    float speed;
};

struct Ball{
    float x,y;
    float velX, velY;
};

void EventHandler(Paddle &leftPaddle, Paddle &rightPaddle){
	while(SDL_PollEvent(&event)){
        if(event.type == SDL_EVENT_QUIT){
			quit = true;
		}
	}
	
    const bool* keyState = SDL_GetKeyboardState(NULL);
	
	//Left Paddle Control (W/S)
    if(keyState[SDL_SCANCODE_W]) {
		leftPaddle.y-=leftPaddle.speed;
		if(leftPaddle.y<0){
			leftPaddle.y=0;
		}
	}
    if(keyState[SDL_SCANCODE_S]) {
		leftPaddle.y+=leftPaddle.speed;
		if(leftPaddle.y>WINDOW_HEIGHT-PADDLE_HEIGHT){
			leftPaddle.y=WINDOW_HEIGHT-PADDLE_HEIGHT;
		}
	}
	
	//Right Paddle Control (up/down keys)
    if(keyState[SDL_SCANCODE_UP]) {
		rightPaddle.y-=rightPaddle.speed;
		if(rightPaddle.y<0){
			rightPaddle.y=0;
		}
	}
    if(keyState[SDL_SCANCODE_DOWN]) {
		rightPaddle.y+=rightPaddle.speed;
		if(rightPaddle.y>WINDOW_HEIGHT-PADDLE_HEIGHT){
			rightPaddle.y=WINDOW_HEIGHT-PADDLE_HEIGHT;
		}
    }
}

bool checkCollision(const SDL_FRect &leftRect,const SDL_FRect &rightRect,const SDL_FRect &ballRect) {
    if(SDL_HasRectIntersectionFloat(&leftRect,&ballRect) || SDL_HasRectIntersectionFloat(&rightRect,&ballRect)) {
		SCORE++;
        std::cout << "SCORE: " << SCORE << std::endl;
		return true;
	}

    return false;
}


void updateBall(Ball &ball){
	ball.x+=ball.velX;
	ball.y+=ball.velY;
	
	//Bounce off top and bottom walls
	if(ball.y<0 || ball.y>WINDOW_HEIGHT-BALL_SIZE){
		ball.velY=-ball.velY;
	}

	//Goes off the screen from the left or right side of screen
	if(ball.x<0 || ball.x>WINDOW_WIDTH){
		ball.x = WINDOW_WIDTH/2-BALL_SIZE/2;
		ball.y = WINDOW_HEIGHT/2-BALL_SIZE/2;
		ball.velX = -ball.velX;
		ball.velY = (rand()%2==0) ? -4 : 4; 
		SCORE=0;
	}
}

void render(SDL_Renderer *renderer, Paddle &leftPaddle, Paddle &rightPaddle, Ball &ball){
	//Clear the screen
	SDL_SetRenderDrawColor(renderer,0,0,0,255);
	SDL_RenderClear(renderer);
	
	
	//Draw Paddles
	SDL_SetRenderDrawColor(renderer,255,255,255,255);
    SDL_FRect leftRect = {leftPaddle.x,leftPaddle.y,PADDLE_WIDTH,PADDLE_HEIGHT};
    SDL_FRect rightRect = {rightPaddle.x,rightPaddle.y,PADDLE_WIDTH,PADDLE_HEIGHT};
	
	SDL_RenderFillRect(renderer,&leftRect);
	SDL_RenderFillRect(renderer,&rightRect);
	
	//Draw Ball
    SDL_FRect ballRect = {ball.x,ball.y,BALL_SIZE,BALL_SIZE};
	SDL_RenderFillRect(renderer,&ballRect);
	
	if(checkCollision(leftRect,rightRect,ballRect)){
		ball.velX= -ball.velX;
	}
	
	//Present the renderer or shapes on the screen
	SDL_RenderPresent(renderer);
}

int main(int argc, char *argv[]){
	
    if(!SDL_Init(SDL_INIT_VIDEO)) {
        std::cout << "Problem Initializing SDL..";
		return -1;
	}
	
    SDL_Window *window = SDL_CreateWindow("sdlPong: Pong Game", WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_VULKAN);    // ...
	
	if(!window){
        std::cout << "Window Creation Failed...";
		SDL_Quit();
		return -1;
	}
	
    SDL_Renderer *renderer = SDL_CreateRenderer(window, NULL);
	
	if(!renderer){
        std::cout << "Problem Creating The Renderer";
		SDL_DestroyWindow(window);
		SDL_Quit();
		return -1;
	}
	
    Paddle leftPaddle = {20 ,WINDOW_HEIGHT/2-PADDLE_HEIGHT/2, 10};
    Paddle rightPaddle = {WINDOW_WIDTH-20-PADDLE_WIDTH, WINDOW_HEIGHT/2-PADDLE_HEIGHT/2, 10};
	
    Ball ball = {WINDOW_WIDTH/2-BALL_SIZE/2, WINDOW_HEIGHT/2-BALL_SIZE/2, -4, 4};
	
	//Game Loop
	while(!quit){
		EventHandler(leftPaddle,rightPaddle);
		updateBall(ball);
		render(renderer,leftPaddle,rightPaddle,ball);
		
		SDL_Delay(16); //approx 60 FPS
	}

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
	SDL_Quit();
    return 0;
}
