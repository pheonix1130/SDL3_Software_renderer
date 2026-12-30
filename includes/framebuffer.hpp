#pragma once
#include <cstdint>
#include <vector>

struct Framebuffer {
  int width;
  int height;
  std::vector<uint32_t> pixels;

  Framebuffer(int w, int h) : width(w), height(h), pixels(w * h) {};
};

struct Point {
  int x{0};
  int y{0};
};
