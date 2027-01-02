#pragma once

#include "framebuffer.hpp"

void Draw_pixel(Framebuffer& fb, int x, int y, std::uint32_t color);
void Draw_line(Framebuffer& fb, Point p1, Point p2, std::uint32_t color);
void Draw_Triangle(Framebuffer& fb,
                   Point p1,
                   Point p2,
                   Point p3,
                   std::uint32_t color);
