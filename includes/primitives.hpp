#pragma once

constexpr int SCRN_WIDTH = 1280;
constexpr int SCRN_HEIGHT = 720;
constexpr int WIDTH = 320;
constexpr int HEIGHT = 180;

// The struct of the SDL_App for using CALLBACKS.
struct App {
}
// The points drawn in pixels that are a whole number,
//  hence I am making x and y coordinates integers.
struct Point {
  int x{0};
  int y{0};
};

// This function is used to palce/draw a pixel on the coordinate
//  of our choice in within the frame buffer.
void Draw_pixel(App& app, int x, int y, std::uint32_t color);
