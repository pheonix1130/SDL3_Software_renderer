#include "../includes/app.hpp"
#include "../includes/draw.hpp"

bool App::Init() {
  // Initialise the SDL_VIDEO
  if (!SDL_Init(SDL_INIT_VIDEO)) {
    SDL_Log("SDL_Init failed : %s", SDL_GetError());
    return false;
  }
  m_window = SDL_CreateWindow("Software Renderer", SCRN_WIDTH, SCRN_HEIGHT, 0);
  if (!m_window) {
    SDL_Log("Window creation failed : %s", SDL_GetError());
    return false;
  }
  m_renderer = SDL_CreateRenderer(m_window, "software");
  if (!m_renderer) {
    SDL_Log("Renderer creation failed : %s", SDL_GetError());
    return false;
  }
  m_texture = SDL_CreateTexture(m_renderer, SDL_PIXELFORMAT_ARGB8888,
                                SDL_TEXTUREACCESS_STREAMING, WIDTH, HEIGHT);
  if (!m_texture) {
    SDL_Log("Texture creation failed : %s", SDL_GetError());
    return false;
  }
  // set the texture scale mode to the nearest, for pixelated effect.
  SDL_SetTextureScaleMode(m_texture, SDL_SCALEMODE_NEAREST);
  SDL_SetHint(SDL_HINT_MAIN_CALLBACK_RATE, "60");
  return true;
}
Point p1 = {47, 140};
Point p2 = {108, 130};
Point p3 = {150, 89};
// This will listen for Events.
SDL_AppResult App::Event(const SDL_Event& event) {
  if (event.type == SDL_EVENT_QUIT) {
    return SDL_APP_SUCCESS;
  }
  return SDL_APP_CONTINUE;
}

// The below code is the loop that iterates updates constantly.
SDL_AppResult App::Iterate() {
  // Fill the frame buffer with a clear colour.
  std::fill(fb.pixels.begin(), fb.pixels.end(), 0xFF202020);
  // Draw lines with white color.
  Draw_Triangle(fb, p1, p2, p3, 0xFFFF0000);

  SDL_UpdateTexture(m_texture, nullptr, fb.pixels.data(),
                    WIDTH * sizeof(std::uint32_t));
  SDL_RenderClear(m_renderer);
  SDL_RenderTexture(m_renderer, m_texture, nullptr, nullptr);
  SDL_RenderPresent(m_renderer);
  return SDL_APP_CONTINUE;
}

// The destructor destroys the created struct objects when delete is called.
App::~App() {
  if (m_texture)
    SDL_DestroyTexture(m_texture);
  if (m_renderer)
    SDL_DestroyRenderer(m_renderer);
  if (m_window)
    SDL_DestroyWindow(m_window);
  SDL_Quit();
}
