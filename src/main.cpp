#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <algorithm>
#include <cmath>
#include <cstdint>

constexpr int SCRN_WIDTH = 1280;
constexpr int SCRN_HEIGHT = 720;
constexpr int WIDTH = 320;
constexpr int HEIGHT = 180;

// static SDL_Window* window = nullptr;
// static SDL_Renderer* renderer = nullptr;
struct App {
  SDL_Window* window = nullptr;
  SDL_Renderer* renderer = nullptr;
  SDL_Texture* texture = nullptr;
  std::uint32_t Framebuffer[WIDTH * HEIGHT];
};

struct Point {
  float x = 0.0f;
  float y = 0.0f;
};

// Declare and define the Draw_pixel function.
void Draw_pixel(App& app, int x, int y, std::uint32_t color) {
  if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
    app.Framebuffer[y * WIDTH + x] = color;
  }
}

void Draw_line(App& app, Point p1, Point p2, std::uint32_t color) {
  float dx = p2.x - p1.x;
  float dy = p2.y - p1.y;
  int steps = static_cast<int>(std::ceil(std::max(std::abs(dx), std::abs(dy))));

  for (int i = 0; i <= steps; i++) {
    float t = steps == 0 ? 0.0f : static_cast<float>(i) / steps;
    int x = static_cast<int>(std::lround(p1.x + t * dx));
    int y = static_cast<int>(std::lround(p1.y + t * dy));
    Draw_pixel(app, x, y, color);
  }
}

// Function to draw a triangle.
void Draw_triangle(App& app,
                   Point p1,
                   Point p2,
                   Point p3,
                   std::uint32_t color) {
  // todo.
}
// Create the points p1 and p2.
Point p1 = {50.0f, 70.0f};
Point p2 = {120.0f, 160.0f};
// SDL_init funtion is called only once at the start.

SDL_AppResult SDL_AppInit(void** appstate, int, char**) {
  // create the app and get its address and assigns it to the appstate of SDL.
  App* app = new App{};
  *appstate = app;
  // Initailize the SDL_VIDEO
  if (!SDL_Init(SDL_INIT_VIDEO)) {
    SDL_Log("SDL init Failed : %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }
  app->window = SDL_CreateWindow("Soft_renderer", SCRN_WIDTH, SCRN_HEIGHT, 0);
  if (!app->window) {
    SDL_Log("Window creation Failed : %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }
  app->renderer = SDL_CreateRenderer(app->window, "software");
  if (!app->renderer) {
    SDL_Log("Rerendere creation Failed : %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }
  app->texture = SDL_CreateTexture(app->renderer, SDL_PIXELFORMAT_ARGB8888,
                                   SDL_TEXTUREACCESS_STREAMING, WIDTH, HEIGHT);
  if (!app->texture) {
    SDL_Log("Streaming texture creation Failed :%s", SDL_GetError());
    return SDL_APP_FAILURE;
  }
  // Set the texture scale mode to nearest for pixelated effect.
  SDL_SetTextureScaleMode(app->texture, SDL_SCALEMODE_NEAREST);
  SDL_SetHint(SDL_HINT_MAIN_CALLBACK_RATE, "60");
  return SDL_APP_CONTINUE;
}

// Get the events before starting the loop.

SDL_AppResult SDL_AppEvent(void*, SDL_Event* event) {
  if (event->type == SDL_EVENT_QUIT) {
    return SDL_APP_SUCCESS;
  }
  return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void* appstate) {
  App* app = static_cast<App*>(appstate);

  // Fill the framebuffer with a colour.
  for (int i = 0; i < WIDTH * HEIGHT; i++) {
    app->Framebuffer[i] = 0xFF202020;
  }
  // Draw_pixel(*app, WIDTH / 2, HEIGHT / 2, 0xFFFF0000);
  Draw_line(*app, p1, p2, 0xFFFFFFFF);
  SDL_UpdateTexture(app->texture, nullptr, app->Framebuffer,
                    WIDTH * sizeof(std::uint32_t));
  SDL_RenderClear(app->renderer);
  SDL_RenderTexture(app->renderer, app->texture, nullptr, nullptr);
  SDL_RenderPresent(app->renderer);

  return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void* appstate, SDL_AppResult) {
  App* app = static_cast<App*>(appstate);
  if (app) {
    SDL_DestroyTexture(app->texture);
    SDL_DestroyRenderer(app->renderer);
    SDL_DestroyWindow(app->window);
    delete app;
  }
}
