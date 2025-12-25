#include "raylib.h"
#include <string>
#include <cmath>

const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;
const char* WINDOW_TITLE = "Raylib задачи 3-6";

void DrawTask3();
void DrawTask4();
void DrawTask5();
void DrawTask6();

std::string GetMousePositionText();

float rotationAngle = 0.0f;
float circleAngle = 0.0f;
int currentTask = 3;

int main() 
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, WINDOW_TITLE);
    SetTargetFPS(60);

    while (!WindowShouldClose()) 
    {
        if (IsKeyPressed(KEY_THREE)) currentTask = 3;
        if (IsKeyPressed(KEY_FOUR)) currentTask = 4;
        if (IsKeyPressed(KEY_FIVE)) currentTask = 5;
        if (IsKeyPressed(KEY_SIX)) currentTask = 6;

        rotationAngle += 2.0f;
        circleAngle += 0.02f;

        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText(TextFormat("Задача %d", currentTask), 10, 10, 20, DARKGRAY);
        DrawText("Нажмите 3,4,5,6 для переключения", 10, 40, 20, DARKGRAY);
        DrawLine(0, 70, SCREEN_WIDTH, 70, LIGHTGRAY);

        switch (currentTask) 
        {
            case 3: DrawTask3(); break;
            case 4: DrawTask4(); break;
            case 5: DrawTask5(); break;
            case 6: DrawTask6(); break;
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}

// Задача 3
void DrawTask3() 
{
    float squareSize = 150.0f;
    
    float centerX = SCREEN_WIDTH / 2.0f;
    float centerY = SCREEN_HEIGHT / 2.0f;
    
    float pivotX = centerX;
    float pivotY = centerY;
    
    Rectangle squareRect = { pivotX, pivotY, squareSize, squareSize };
    
    DrawRectanglePro(
        squareRect, 
        Vector2{0, 0},  
        rotationAngle, 
        BLUE
    );
    
    DrawCircle(pivotX, pivotY, 5, RED);
    
    DrawText("Квадрат вращается вокруг красной точки", 10, 100, 20, DARKGRAY);
    DrawText("(левая верхняя вершина)", 10, 130, 20, DARKGRAY);
}

// Задача 4
void DrawTask4() 
{
    float centerX = SCREEN_WIDTH / 2.0f;
    float centerY = SCREEN_HEIGHT / 2.0f;
    float orbitRadius = 200.0f;
    float movingCircleRadius = 20.0f;
    
    float movingX = centerX + orbitRadius * cos(circleAngle);
    float movingY = centerY + orbitRadius * sin(circleAngle);
    
    DrawCircle(centerX, centerY, 5, GRAY);
    
    DrawCircleLines(centerX, centerY, orbitRadius, LIGHTGRAY);
    
    DrawCircle(movingX, movingY, movingCircleRadius, RED);
    DrawCircleLines(movingX, movingY, movingCircleRadius, DARKRED);
    
    DrawText("Круг движется по окружности", 10, 100, 20, DARKGRAY);
}

// Задача 5
void DrawTask5() 
{
    Vector2 mousePos = GetMousePosition();
    
    std::string mouseText = "Координаты мыши: X = " + 
                            std::to_string((int)mousePos.x) + 
                            ", Y = " + 
                            std::to_string((int)mousePos.y);
    
    DrawText(mouseText.c_str(), 
             SCREEN_WIDTH/2 - 200, 
             SCREEN_HEIGHT/2 - 20, 
             30, 
             DARKBLUE);
    
    DrawCircle(mousePos.x, mousePos.y, 10, RED);
    
    DrawText("Координаты обновляются при движении мыши", 10, 100, 20, DARKGRAY);
}

// Задача 6
void DrawTask6() 
{
    float rectWidth = 300.0f;
    float rectHeight = 200.0f;
    float rectX = SCREEN_WIDTH/2 - rectWidth/2;
    float rectY = SCREEN_HEIGHT/2 - rectHeight/2;
    
    Rectangle rect = { rectX, rectY, rectWidth, rectHeight };
    
    Vector2 mousePos = GetMousePosition();
    bool isMouseInside = CheckCollisionPointRec(mousePos, rect);
    
    Color rectColor = isMouseInside ? RED : GREEN;
    Color textColor = isMouseInside ? DARKRED : DARKGREEN;
    
    DrawRectangleRec(rect, rectColor);
    DrawRectangleLinesEx(rect, 3, textColor);
    
    const char* statusText = isMouseInside ? "Курсор внутри" : "Курсор снаружи";
    DrawText(statusText, 
             SCREEN_WIDTH/2 - 100, 
             SCREEN_HEIGHT/2 - 50, 
             30, 
             textColor);
    
    DrawText("Цвет меняется при наведении мыши", 10, 100, 20, DARKGRAY);
}
