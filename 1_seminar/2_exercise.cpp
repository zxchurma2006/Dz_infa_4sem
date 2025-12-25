#include "raylib.h"

int main() 
{
    const int screenWidth = 800;
    const int screenHeight = 450;
    
    float circleRadius = 30.0f;
    float circleX = circleRadius; 
    float circleY = screenHeight / 2.0f; 
    float speed = 200.0f; 
    
    InitWindow(screenWidth, screenHeight, "Moving Circle");
    SetTargetFPS(60); 
    
    while (!WindowShouldClose()) 
    {
        circleX += speed * GetFrameTime(); 
        
        if (circleX - circleRadius > screenWidth) 
        {
            circleX = -circleRadius; 
        }
        
        BeginDrawing();
        ClearBackground(BLACK);
        
        DrawCircleV({circleX, circleY}, circleRadius, RED);
        
        DrawCircleLinesV({circleX, circleY}, circleRadius, WHITE);
        
        EndDrawing();
    }
    
    CloseWindow();
    return 0;
}