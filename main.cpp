#include <cmath>
#include <raylib.h>


  
constexpr int screenwidth = 800;
constexpr int screenlength = 450;


namespace core{
  void drawpoint(Vector2 pt){
    pt.x *= screenwidth;
    pt.y *= screenlength;
    DrawPixel(pt.x, pt.y, RED);
  }

  void drawline(Vector2 point1, Vector2 point2){
    for(float t = 0; t < 1; t += 0.002){
      auto x = point1.x + t * (point2.x - point1.x);
      auto y = point1.y + t * (point2.y - point1.y);
      drawpoint({x,y});
    }
  }
}


int main(int argc, char **argv) { 

  InitWindow(screenwidth, screenlength, "fatboy-dynamics");

  while(!WindowShouldClose()){
    ClearBackground(BLACK);
    BeginDrawing();
    core::drawline({0.50,0.60}, {0.20,0.30}); 
    EndDrawing();
  }

  CloseWindow();
  return 0;


}
