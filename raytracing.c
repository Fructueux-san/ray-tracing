#include <SDL2/SDL_events.h>
#include <SDL2/SDL_rect.h>
#include <SDL2/SDL_stdinc.h>
#include <SDL2/SDL_surface.h>
#include <SDL2/SDL_timer.h>
#include <SDL2/SDL_video.h>
#include <math.h>
#include <stdio.h>
#include <SDL2/SDL.h>
#define WIDTH 1200
#define HEIGHT 600
#define COLOR_WHITE 0xffffffff
#define COLOR_BLACK 0x00000000
#define COLOR_RAY 0xffd43b
#define RAYS_NUMBER 500
#define RAY_THICKNESS 1
#define COLOR_RAY_BLUR 0xbd6800

struct Circle 
{
  double x; 
  double y; 
  double r; // radius
};

struct Ray 
{
  double x_s, y_s;
  double angle; 
};

void FillCircle(SDL_Surface *surface, struct Circle circle, Uint32 color) {

    double radius_squared = pow(circle.r, 2);
    for (double x=circle.x-circle.r; x<=circle.x+circle.r; x++) 
    {
      for (double y=circle.y-circle.r; y<=circle.y+circle.r; y++) 
      {
        double distance_squared = pow(x-circle.x, 2) + pow(y-circle.y, 2);
        if (distance_squared < radius_squared) 
        {
            // Fill the pixel
            SDL_Rect pixel = (SDL_Rect) {x, y, 1, 1};
            SDL_FillRect(surface, &pixel, color);
        }

      }
    }
}

/*Method that generate rays*/
void generate_rays(struct Circle circle, struct Ray rays[RAYS_NUMBER]) {

  for(int i=0; i<RAYS_NUMBER; i++) {
    // Generate a ray
    double angle = ((double) i / RAYS_NUMBER) * 2 * M_PI;
    struct Ray ray = { circle.x, circle.y, angle };
    rays[i] = ray; 
    // printf("angle %f\n", angle);
  }

}


void FillRays(SDL_Surface* surface, struct Ray rays[RAYS_NUMBER], Uint32 color, Uint32 blur_color, struct Circle object) {
  double radius_squared = pow(object.r, 2);
  for (int i=0; i<RAYS_NUMBER; i++) {
    struct Ray ray = rays[i];
    int end_of_screen = 0;
    int object_hit = 0;
    double step = 1; 
    double x_draw = ray.x_s;
    double y_draw = ray.y_s;
    while (!end_of_screen && !object_hit) {

      x_draw += step*cos(ray.angle);
      y_draw += step*sin(ray.angle);
      SDL_Rect ray_point = (SDL_Rect) {x_draw, y_draw, RAY_THICKNESS, RAY_THICKNESS};
      double blur_size = 1.5 * RAY_THICKNESS;
      SDL_Rect ray_blur = (SDL_Rect) {x_draw, y_draw, blur_size, blur_size};
      SDL_FillRect(surface, &ray_blur, blur_color);
      SDL_FillRect(surface, &ray_point, color);

      // check if ed of screen is reached 
      if (x_draw<0 || x_draw > WIDTH)
        end_of_screen = 1;
      
      if (y_draw < 0 || y_draw > HEIGHT)
        end_of_screen = 1;


      // Object hitted ? 
      double distance_squared = pow(x_draw-object.x, 2) + pow(y_draw-object.y, 2);
      if (distance_squared < radius_squared)
      {
        break;
      }
      

    }
  }
}

int main() {
  SDL_Init(SDL_INIT_VIDEO);
  SDL_Window* window = SDL_CreateWindow("Raytracing", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, 0);

  SDL_Surface *surface = SDL_GetWindowSurface(window);
  // SDL_Rect rect = (SDL_Rect) {200, 200, 200, 200};
  // SDL_FillRect(surface, &rect, COLOR_WHITE);

  struct Circle circle = {200, 200, 40};
  struct Circle shadow_circle = {550, 300, 140};
  SDL_Rect erase_rect = {0, 0, WIDTH, HEIGHT};
  
  struct Ray rays[RAYS_NUMBER];
  generate_rays(circle, rays);

  double obstacle_speed_y = 4;
  int simulation_running = 1;
  SDL_Event event;
  while (simulation_running) 
  {
    while (SDL_PollEvent(&event))
    {
      if (event.type == SDL_QUIT) 
      {
        simulation_running = 0;
      }

      if (event.type == SDL_MOUSEMOTION && event.motion.state != 0)
      {
        circle.x = event.motion.x;
        circle.y = event.motion.y;
        generate_rays(circle, rays);
      }

    }
    SDL_FillRect(surface, &erase_rect,COLOR_BLACK);

    FillRays(surface, rays, COLOR_RAY, COLOR_RAY_BLUR, shadow_circle);
    FillCircle(surface, circle, COLOR_WHITE);
    FillCircle(surface, shadow_circle, COLOR_WHITE);

    shadow_circle.y += obstacle_speed_y; 
    if (shadow_circle.y - shadow_circle.r < 0) { // Hit the border
      obstacle_speed_y = -obstacle_speed_y; 
    }

    if (shadow_circle.y + shadow_circle.r > HEIGHT)
      obstacle_speed_y = -obstacle_speed_y;

    SDL_UpdateWindowSurface(window);
    SDL_Delay(10);

  }

}
