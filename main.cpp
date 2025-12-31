#include "tgaimage.h"
#include <cmath>
#include <cstdint>
#include <cstdlib>

constexpr TGAColor white = {255, 255, 255, 255}; // attention, BGRA order
constexpr TGAColor green = {0, 255, 0, 255};
constexpr TGAColor red = {0, 0, 255, 255};
constexpr TGAColor blue = {255, 128, 64, 255};
constexpr TGAColor yellow = {0, 200, 255, 255};

/*TODO:
 * 1. Implement the first approach [DONE]
 * 2. Try to make this approach better with each iteration.
 * */

void DrawLine(int ax, int ay, int bx, int by, TGAImage &framebuffer,
              TGAColor color) {
  // bx = gap + ax;
  // gap = bx - ax;
  //
  // res = gap * factor + ax
  // if factor == 1, res = bx
  // if factor == 0, res = ax
  for (float factor = 0.0; factor < 1.0; factor += 0.02) {
    int x = std::round((bx - ax) * factor + ax);
    int y = std::round((by - ay) * factor + ay);
    framebuffer.set(x, y, color);
  }
}

void DrawLine2(int ax, int ay, int bx, int by, TGAImage &framebuffer,
               TGAColor color) {
  // In first attempt we were taking sampling at some step.
  // Here we will move from ax to bx and calculate t for each ax + dx.
  for (int i = ax; i < bx; i++) {
    float factor = (i - ax) / static_cast<float>(bx - ax);
    int y = std::round(by - ay) * factor + ay;
    framebuffer.set(i, y, color);
  }
}

void DrawLine3(int ax, int ay, int bx, int by, TGAImage &framebuffer,
               TGAColor color) {
  // This function aims to be bulletproof.

  // Lets check the steep first.
  bool steep = std::abs(ax - bx) < std::abs(ay - by);

  // We will start taking sample on y - axis.
  if (steep) {
    // If line is steep you would want to take sample on y-axis rather then
    // x-axis.
    std::swap(ax, ay);
    std::swap(bx, by);
  }

  // next thing we have to check are we going left to right or right to left.

  if (ax > bx) {
    std::swap(ax, bx);
    std::swap(ay, by);
  }

  for (int x = ax; x <= bx; x++) {
    float t = (x - ax) / static_cast<float>(bx - ax);
    int y = std::round(ay + (by - ay) * t);
    if (steep) // if transposed, de−transpose
      framebuffer.set(y, x, color);
    else
      framebuffer.set(x, y, color);
  }
}

int main(int argc, char **argv) {
  constexpr int width = 64;
  constexpr int height = 64;
  TGAImage framebuffer(width, height, TGAImage::RGB);

  int ax = 7, ay = 3;
  int bx = 12, by = 37;
  int cx = 62, cy = 53;

  framebuffer.set(ax, ay, white);
  framebuffer.set(bx, by, white);
  framebuffer.set(cx, cy, white);

  DrawLine3(7, 3, 12, 37, framebuffer, green);
  DrawLine3(12, 37, 62, 53, framebuffer, blue);
  DrawLine3(62, 53, 7, 3, framebuffer, red);

  for (int i = 0; i < (1 << 24); i++) {
    int ax = rand() % width, ay = rand() % height;
    int bx = rand() % width, by = rand() % height;
    DrawLine3(ax, ay, bx, by, framebuffer,
         {static_cast<uint8_t>(rand() % 255), static_cast<uint8_t>(rand() % 255), static_cast<uint8_t>(rand() % 255), static_cast<uint8_t>(rand() % 255)});
  }

  framebuffer.write_tga_file("framebuffer.tga");
  return 0;
}
