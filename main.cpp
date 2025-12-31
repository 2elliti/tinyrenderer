#include "objreader.h"
#include "tgaimage.h"
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <vector>

constexpr TGAColor white = {255, 255, 255, 255}; // attention, BGRA order
constexpr TGAColor green = {0, 255, 0, 255};
constexpr TGAColor red = {0, 0, 255, 255};
constexpr TGAColor blue = {255, 128, 64, 255};
constexpr TGAColor yellow = {0, 200, 255, 255};

#define DIMENSIONS 900.0

float nox = 600.0;
float noy = 600.0;
float bmag = 0.3;

/*TODO:
 * 1. Implement the first approach [DONE]
 * 2. Try to make this approach better with each iteration.
 * */

// void DrawLine(int ax, int ay, int bx, int by, TGAImage &framebuffer,
//               TGAColor color) {
//   // bx = gap + ax;
//   // gap = bx - ax;
//   //
//   // res = gap * factor + ax
//   // if factor == 1, res = bx
//   // if factor == 0, res = ax
//   for (float factor = 0.0; factor < 1.0; factor += 0.02) {
//     int x = std::round((bx - ax) * factor + ax);
//     int y = std::round((by - ay) * factor + ay);
//     framebuffer.set(x, y, color);
//   }
// }
//
// void DrawLine2(int ax, int ay, int bx, int by, TGAImage &framebuffer,
//                TGAColor color) {
//   // In first attempt we were taking sampling at some step.
//   // Here we will move from ax to bx and calculate t for each ax + dx.
//   for (int i = ax; i < bx; i++) {
//     float factor = (i - ax) / static_cast<float>(bx - ax);
//     int y = std::round(by - ay) * factor + ay;
//     framebuffer.set(i, y, color);
//   }
// }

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

void transformVector(std::vector<Vec3> &verts){
  for(auto &vert : verts){
    vert.x = static_cast<float>(nox + (bmag * vert.x));
    vert.y = static_cast<float>(noy + (bmag * vert.y));
  }
}

void drawObj(Model &obj, TGAImage &framebuffer) {

  for (auto &vertice : obj.verts) {
    vertice.x += 1;
    vertice.y += 1;
    vertice.z += 1;
    
    vertice.x *= DIMENSIONS/2;
    vertice.y *= DIMENSIONS/2;
    vertice.z *= DIMENSIONS/2;
  }
  //transformVector(obj.verts);

  for (auto &face : obj.faces) {
    auto vert0 = obj.verts[face[0]];
    auto vert1 = obj.verts[face[1]];
    auto vert2 = obj.verts[face[2]];
  
    DrawLine3(vert0.x, vert0.y, vert1.x, vert1.y, framebuffer, red);
    DrawLine3(vert1.x, vert1.y, vert2.x, vert2.y, framebuffer, red);
    DrawLine3(vert2.x, vert2.y, vert0.x, vert0.y, framebuffer, red);

  }
}

int main(int argc, char **argv) {
  constexpr int width = DIMENSIONS;
  constexpr int height = DIMENSIONS;
  TGAImage framebuffer(width, height, TGAImage::RGB);

  Model obj(argv[1]);

  drawObj(obj, framebuffer);

  framebuffer.write_tga_file("framebuffer.tga");
  return 0;
}
