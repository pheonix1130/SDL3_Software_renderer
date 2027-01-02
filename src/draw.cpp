#include <cmath>
#include "../includes/draw.hpp"

void Draw_pixel(Framebuffer& fb, int x, int y, std::uint32_t color) {
  if (x >= 0 && x < fb.width && y >= 0 && y < fb.height) {
    fb.pixels[y * fb.width + x] = color;  // checks for out of bound access.
  }
}

// The following function implements Breshenham's algorithm.
void Draw_line(Framebuffer& fb, Point p1, Point p2, std::uint32_t color) {
  int dx = std::abs(p2.x - p1.x);
  int dy = -std::abs(p2.y - p1.y);
  int sx = 1;
  if (p1.x > p2.x)
    sx = -1;  // reverse the direction we step in x coordinate.
  int sy = 1;
  if (p1.y > p2.y)
    sy = -1;  // reverse the direction we step in y coordinate.

  int error = dx + dy;
  while (true) {
    Draw_pixel(fb, p1.x, p1.y, color);
    if (p1.x == p2.x && p1.y == p2.y)
      break;
    int e2 = 2 * error;
    if (e2 >= dy) {
      error += dy;
      p1.x += sx;  // we step in x coordinate.
    }
    if (e2 <= dx) {
      error += dx;
      p1.y += sy;  // we step in y coordinate.
    }
  }
}

// The following function tries to draw a triangle from 3 points.
void Draw_Triangle(Framebuffer& fb,
                   Point p1,
                   Point p2,
                   Point p3,
                   std::uint32_t color) {
  Draw_line(fb, p1, p2, color);
  Draw_line(fb, p1, p3, color);
  Draw_line(fb, p2, p3, color);
}
