#include <stdio.h>
#include <SDL.h>
#include <math.h>
#define WIDTH 900
#define HEIGHT 600
#define COLOR_WHITE 0xffffffff
#define COLOR_BLACK 0x00000000
#define RAYS_NUMBER 1000
#define COLOR_GRAY 0Xffd43b


struct Circle{
	double x;
	double y;
	double radius;
};

void FillCircle(SDL_Surface* surface,  struct Circle circ, Uint32 color){
	double radius_square = pow(circ.radius,2);
	for(double x = circ.x-circ.radius;x<=circ.x+circ.radius;x++){
		for(double y=circ.y-circ.radius;y<=circ.y+circ.radius;y++){
			
			double distance = pow(x-circ.x,2)+pow(y-circ.y,2);
			if(distance<radius_square){
				SDL_Rect pixel = (SDL_Rect){x,y,1,1};
				SDL_FillRect(surface, &pixel, COLOR_WHITE);
			}

		}
		
	}
	

}

struct Ray
{
	double x_start, y_start;
	double angle;

};


void generate_rays(struct Circle circle, struct Ray rays[RAYS_NUMBER]){
	for(int i = 0;i<RAYS_NUMBER;i++){
		double angle = ((double)i/RAYS_NUMBER)*2*M_PI;
		struct Ray ray = {circle.x, circle.y, angle};
		rays[i] = ray;
	}

}

void FillRays(SDL_Surface *surface, struct Ray rays[RAYS_NUMBER], Uint32 color, struct Circle object){
	double radius_squared = pow(object.radius, 2);
	for(int i = 0;i<RAYS_NUMBER;i++){
		struct Ray ray = rays[i];
		int end_of_screen = 0;
		int object_hit = 0;
		double step = 1;
		double x_draw = ray.x_start;
		double y_draw = ray.y_start;
		while( !end_of_screen && !object_hit){
			x_draw += step*cos(ray.angle);
			y_draw += step*sin(ray.angle);

			SDL_Rect pixel = (SDL_Rect){x_draw, y_draw, 3,3};
			SDL_FillRect(surface, &pixel,color);

			if(x_draw<0||x_draw>WIDTH){
				end_of_screen = 1;
			}
			if(y_draw<0||y_draw>HEIGHT){
				end_of_screen = 1;
			}
			double distance = pow(x_draw-object.x,2)+pow(y_draw-object.y,2);
            if(distance<pow(object.radius, 2)){
   				break;         	
		 	}
		}
			
	

	}

}

int main(void) {
	SDL_Init(SDL_INIT_VIDEO);	
	SDL_Window *window = SDL_CreateWindow("Game Engine", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, SDL_WINDOW_RESIZABLE);
	SDL_Surface *surface = SDL_GetWindowSurface(window);
	struct Circle circle = {200,200,80};
	struct Circle shadow_circle = {650,300,140};
	SDL_Rect erase_rect = {0,0,WIDTH, HEIGHT};
	struct Ray rays[RAYS_NUMBER];
	generate_rays(circle, rays);
	int simulation_running = 1;
	SDL_Event event;
	while(simulation_running){
		while(SDL_PollEvent(&event)){
			if(event.type == SDL_QUIT){
				simulation_running = 0;

			}	
			if(event.type == SDL_MOUSEMOTION && event.motion.state!=0){
				circle.x = event.motion.x;
				circle.y = event.motion.y;
				generate_rays(circle, rays);

			}
		}
		SDL_FillRect(surface, &erase_rect, COLOR_BLACK);
		FillRays(surface, rays,COLOR_GRAY, shadow_circle);
		FillCircle(surface, circle, COLOR_WHITE);
		FillCircle(surface, shadow_circle, COLOR_WHITE);
		SDL_UpdateWindowSurface(window);
		SDL_Delay(10);

	}
	Uint32 end = SDL_GetTicks() + 3000;
	SDL_Event e;
    int quit = 0;

    while (SDL_GetTicks()<end) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT)
                quit = 1;
        }
		SDL_Delay(5);
    }

}	
