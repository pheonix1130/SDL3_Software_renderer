#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL_main.h>
#include "../includes/app.hpp"

SDL_AppResult SDL_AppInit(void** appstate, int, char**) {
  App* app = new App();  // Create the app in heap, and returns its adress.
  *appstate = app;       // Store the app address so later we can delete it.
  return app->Init() ? SDL_APP_CONTINUE : SDL_APP_FAILURE;
}

SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event) {
  return static_cast<App*>(appstate)->Event(*event);
}
SDL_AppResult SDL_AppIterate(void* appstate) {
  return static_cast<App*>(appstate)->Iterate();
}
void SDL_AppQuit(void* appstate, SDL_AppResult) {
  delete static_cast<App*>(appstate);
}
