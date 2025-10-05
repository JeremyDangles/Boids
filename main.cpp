#include "raylib.h"
#include <cmath>

const int screenWidth = 800;
const int screenHeight = 800;

const int numberOfBoids = 100;
const float spawnRadius = 100.0f;
const double mathPI = 3.14159265358979323846;

// BOID VARIABLES
Color colour = LIGHTGRAY;
float sizeRadius = 5.0f;
float awarenessRadius = 50.0f;
float speed = 100.0f;
int bounceCount = 0;

struct Boid
{
    Vector2 position;
    Vector2 moveDirection;
    Color colour;
    int bounceCount;
};

Vector2 CircleSpawnPosition(Vector2 center, int index, int count, float radius);
Vector2 GenerateRandomDirection();
Vector2 UpdatePosition(Vector2 position, Vector2 moveDirection, float speed, float deltaTime);
Vector2 BounceOnEdges(Vector2 position, Vector2 moveDirection, Boid& boid);
Color ColourChanger(int index);
Vector2 Align(const Boid* boids, int selfIndex);
float DistanceBetween(Vector2 a, Vector2 b);

int main (void)
{
    InitWindow(screenWidth, screenHeight, "BOIDS");
    SetTargetFPS(60);

    Vector2 centralPoint = { screenWidth / 2, screenHeight / 2 };

    Boid boids[numberOfBoids];
    for (int i = 0; i < numberOfBoids; i++)
    {
        boids[i].position = CircleSpawnPosition(centralPoint, i, numberOfBoids, spawnRadius);
        boids[i].moveDirection = GenerateRandomDirection();
        boids[i].bounceCount = 0;
        boids[i].colour = ColourChanger(0);
        
    }

    while (!WindowShouldClose())
    {
        const float deltaTime = GetFrameTime();

        for (int i = 0; i < numberOfBoids; i++)
        {
            boids[i].moveDirection = Align(boids, i);
            boids[i].position = UpdatePosition(boids[i].position, boids[i].moveDirection, speed, deltaTime);
            //boids[i].moveDirection = BounceOnEdges(boids[i].position, boids[i].moveDirection, boids[i]);
        }
        
        BeginDrawing();
        ClearBackground(DARKGRAY);
        for (int i = 0; i < numberOfBoids; i++)
        {    
            DrawCircleV(boids[i].position, sizeRadius, boids[i].colour);
        }

        DrawFPS(100,100);
                    
        EndDrawing();
    }
    CloseWindow();
    return 0;
}

Vector2 Align(const Boid* boids, int selfIndex)
{
    float totalX = 0;
    float totalY = 0;
    int neighbours = 0;

    for (int i = 0; i < numberOfBoids; i++)
    {
        if (i == selfIndex)
        {
            continue;
        }

        if (DistanceBetween(boids[selfIndex].position, boids[i].position) < awarenessRadius)
        {
            totalX += boids[i].moveDirection.x;
            totalY += boids[i].moveDirection.y;
            ++neighbours;
        }
    }   

    if (neighbours == 0)
    {
        return boids[selfIndex].moveDirection;
    }

    float averageX = totalX / neighbours;
    float averageY = totalY / neighbours;

    float magnitude = std::sqrt(averageX * averageX + averageY * averageY);
    if (magnitude > 0)
    {
        averageX /= magnitude;
        averageY /= magnitude;
    }

    return { averageX, averageY };
}

float DistanceBetween(Vector2 a, Vector2 b)
{
    float dx = b.x - a.x;
    float dy = b.y - a.y;
    return std::sqrt(dx*dx + dy*dy);
}

Color ColourChanger(int index)
{
    switch (index)
    {
        case 0:
            return WHITE;
        case 1:
            return LIGHTGRAY;
        case 2:
            return GRAY;
        case 3:
            return DARKGRAY;
        case 4:
            return BLACK;
        default:
            return RED;
    }
}

Vector2 CircleSpawnPosition(Vector2 center, int index, int count, float radius)
{
    float angle = (2.0f * mathPI) * (static_cast<float>(index) / static_cast<float>(count));

    if (count <= 1)
    {
        return center;
    }
    else
    {
        return { center.x + radius * cosf(angle),
                center.y + radius * sinf(angle) };
    }
}

Vector2 GenerateRandomDirection()
{
    float x = (GetRandomValue(0, 1000000) / 1000000.0f) * (2.0f * (float)mathPI);
    return { cosf(x), sinf(x) };
}

Vector2 UpdatePosition(Vector2 position, Vector2 moveDirection, float speed, float deltaTime)
{
    return { position.x + (moveDirection.x * speed * deltaTime), position.y + (moveDirection.y * speed * deltaTime) };
}

Vector2 BounceOnEdges(Vector2 position, Vector2 moveDirection, Boid& boid)
{
    Vector2 newDirection = moveDirection;
    bool bounced = false;

    if (position.x <= sizeRadius)
    {
        newDirection.x = -newDirection.x;
        bounced = true;
    }

    else if (position.x >= screenWidth - sizeRadius)
    {
        newDirection.x = -newDirection.x;
        bounced = true;
    }

    if (position.y <= sizeRadius)
    {
        newDirection.y = -newDirection.y;
        bounced = true;
    }

    else if(position.y >= screenHeight - sizeRadius)
    {
        newDirection.y = -newDirection.y;
        bounced = true;
    }

    if (bounced == true)
    {
        boid.bounceCount++;
    }
    return newDirection;
}