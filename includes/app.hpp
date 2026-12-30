#pragma once
#include <SDL3/SDL.h>
#include "config.hpp"
#include "framebuffer.hpp"
struct App {
  SDL_Window* m_window = nullptr;
  SDL_Renderer* m_renderer = nullptr;
  SDL_Texture* m_texture = nullptr;
  Framebuffer fb{WIDTH, HEIGHT};

  ~App();
  bool Init();
  SDL_AppResult Event(const SDL_Event& event);
  SDL_AppResult Iterate();
};
