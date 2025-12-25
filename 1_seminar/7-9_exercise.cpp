#include "raylib.h"
#include <cmath>
#include <vector>
#include <cstdlib>
#include <ctime>

const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;
const char* WINDOW_TITLE = "Raylib задачи 7-9";

struct Circle 
{
    Vector2 position;
    float radius;
    Color color;
    Vector2 velocity; 
};

void DrawTask7();
void DrawTask8();
void DrawTask9();

Color GetRandomColor();

int currentTask = 7;
bool spacePressedLast = false;  

// Задача 7
Vector2 circle7Pos = { SCREEN_WIDTH/2, SCREEN_HEIGHT/2 };
float circle7Radius = 30.0f;
Color circle7Color = BLUE;
float circle7Speed = 5.0f;

// Задача 8
Vector2 circle8Pos = { SCREEN_WIDTH/2, SCREEN_HEIGHT/2 };
float circle8Radius = 25.0f;
Color circle8Color = RED;
Vector2 circle8Velocity = { 0, 0 };
float circle8Speed = 3.0f;
float circle8Acceleration = 0.5f;
bool task8Mode = true;  

// Задача 9
std::vector<Circle> circles;
Color task9DefaultColor = WHITE;

int main() 
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, WINDOW_TITLE);
    SetTargetFPS(60);
    srand(time(0));  

    while (!WindowShouldClose()) 
    {
        if (IsKeyPressed(KEY_SEVEN)) currentTask = 7;
        if (IsKeyPressed(KEY_EIGHT)) currentTask = 8;
        if (IsKeyPressed(KEY_NINE)) currentTask = 9;
        if (currentTask == 8 && IsKeyPressed(KEY_R)) 
        {
            task8Mode = !task8Mode;
            circle8Pos = { SCREEN_WIDTH/2, SCREEN_HEIGHT/2 };
            circle8Velocity = { 0, 0 };
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText(TextFormat("Задача %d", currentTask), 10, 10, 20, DARKGRAY);
        DrawText("Нажмите 7,8,9 для переключения", 10, 40, 20, DARKGRAY);
        DrawLine(0, 70, SCREEN_WIDTH, 70, LIGHTGRAY);

        switch (currentTask) 
        {
            case 7: DrawTask7(); break;
            case 8: DrawTask8(); break;
            case 9: DrawTask9(); break;
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}

Color GetRandomColor() 
{
    return Color{
        (unsigned char)(rand() % 256),
        (unsigned char)(rand() % 256),
        (unsigned char)(rand() % 256),
        255
    };
}

// Задача 7
void DrawTask7() 
{
    if (IsKeyDown(KEY_RIGHT)) circle7Pos.x += circle7Speed;
    if (IsKeyDown(KEY_LEFT)) circle7Pos.x -= circle7Speed;
    if (IsKeyDown(KEY_DOWN)) circle7Pos.y += circle7Speed;
    if (IsKeyDown(KEY_UP)) circle7Pos.y -= circle7Speed;
    if (circle7Pos.x - circle7Radius < 0) circle7Pos.x = circle7Radius;
    if (circle7Pos.x + circle7Radius > SCREEN_WIDTH) circle7Pos.x = SCREEN_WIDTH - circle7Radius;
    if (circle7Pos.y - circle7Radius < 0) circle7Pos.y = circle7Radius;
    if (circle7Pos.y + circle7Radius > SCREEN_HEIGHT) circle7Pos.y = SCREEN_HEIGHT - circle7Radius;
    bool spaceCurrentlyPressed = IsKeyPressed(KEY_SPACE);
    if (spaceCurrentlyPressed && !spacePressedLast) 
    {
        circle7Color = GetRandomColor();
    }
    spacePressedLast = spaceCurrentlyPressed;
    
    DrawCircleV(circle7Pos, circle7Radius, circle7Color);
    DrawCircleLinesV(circle7Pos, circle7Radius, BLACK);
    DrawText("Управление: стрелочки", 10, 100, 20, DARKGRAY);
    DrawText("Пробел - случайный цвет", 10, 130, 20, DARKGRAY);
    DrawText(TextFormat("Цвет меняется ТОЛЬКО в момент нажатия", 10, 160, 20, DARKGRAY));
}


// Задача 8
void DrawTask8() 
{
    Vector2 mousePos = GetMousePosition();
    
    if (task8Mode) 
    {
        DrawText("Режим A: Постоянная скорость (движение при ЛКМ)", 10, 100, 20, DARKGRAY);
        
        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) 
        {
            Vector2 direction = 
            {
                mousePos.x - circle8Pos.x,
                mousePos.y - circle8Pos.y
            };
            
            float length = sqrt(direction.x * direction.x + direction.y * direction.y);
            if (length > 0) 
            {
                direction.x /= length;
                direction.y /= length;
                circle8Pos.x += direction.x * circle8Speed;
                circle8Pos.y += direction.y * circle8Speed;
            }
        }
        
        circle8Velocity = { 0, 0 };
    } 
    else 
    {
        DrawText("Режим B: Ускорение (движение продолжается)", 10, 100, 20, DARKGRAY);
        
        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) 
        {]
            Vector2 acceleration = 
            {
                (mousePos.x - circle8Pos.x) * circle8Acceleration / 100,
                (mousePos.y - circle8Pos.y) * circle8Acceleration / 100
            };
            
            circle8Velocity.x += acceleration.x;
            circle8Velocity.y += acceleration.y;
            
            float speed = sqrt(circle8Velocity.x * circle8Velocity.x + 
                              circle8Velocity.y * circle8Velocity.y);
            float maxSpeed = 10.0f;
            if (speed > maxSpeed) 
            {
                circle8Velocity.x = (circle8Velocity.x / speed) * maxSpeed;
                circle8Velocity.y = (circle8Velocity.y / speed) * maxSpeed;
            }
        }
        
        circle8Pos.x += circle8Velocity.x;
        circle8Pos.y += circle8Velocity.y;
    }

    if (circle8Pos.x - circle8Radius < 0) 
    {
        circle8Pos.x = circle8Radius;
        circle8Velocity.x *= -0.8; 
    }
    if (circle8Pos.x + circle8Radius > SCREEN_WIDTH) 
    {
        circle8Pos.x = SCREEN_WIDTH - circle8Radius;
        circle8Velocity.x *= -0.8;
    }
    if (circle8Pos.y - circle8Radius < 0) 
    {
        circle8Pos.y = circle8Radius;
        circle8Velocity.y *= -0.8;
    }
    if (circle8Pos.y + circle8Radius > SCREEN_HEIGHT) 
    {
        circle8Pos.y = SCREEN_HEIGHT - circle8Radius;
        circle8Velocity.y *= -0.8;
    }

    DrawCircleV(circle8Pos, circle8Radius, circle8Color);
    DrawCircleLinesV(circle8Pos, circle8Radius, BLACK);

    DrawText("Зажмите ЛКМ для притяжения", 10, 130, 20, DARKGRAY);
    DrawText("Нажмите R для переключения режима", 10, 160, 20, DARKGRAY);
    
}


// Задача 9
void DrawTask9() 
{
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) 
    {
        Vector2 mousePos = GetMousePosition();
        Circle newCircle = 
        {
            mousePos,
            25.0f,  // радиус
            task9DefaultColor,
            {0, 0}
        };
        circles.push_back(newCircle);
    }
    
    if (IsKeyPressed(KEY_SPACE)) 
    {
        for (auto& circle : circles) 
        {
            circle.color = GetRandomColor();
        }
    }
    
    for (const auto& circle : circles) 
    {
        DrawCircleV(circle.position, circle.radius, circle.color);
        DrawCircleLinesV(circle.position, circle.radius, BLACK);
    }
    
    DrawText(TextFormat("Кругов создано: %zu", circles.size()), 10, 100, 20, DARKGRAY);
    DrawText("ЛКМ - создать круг", 10, 130, 20, DARKGRAY);
    DrawText("Пробел - случайный цвет для всех", 10, 160, 20, DARKGRAY);
    
}
