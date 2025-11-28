#include "World.h"
#include "Constants.h"
#include "Crow.h"

int main(void)
{
    // Initialization
    InitWindow(screenWidth, screenHeight, "ecosystem");
    SetTargetFPS(60); 

    World world(gridWidth, gridHeight);

    vector<Crow> crows;
    for (int i = 0; i < crowNum; ++i)
    {
        crows.emplace_back(GetRandomValue(0, screenWidth), GetRandomValue(0, screenHeight));
    }

    // Main game loop
    while (!WindowShouldClose()) 
    {
        // Update  
        world.Update();
        for (auto& crow : crows)
        {
            crow.ApplyBehavior(crows);
            crow.Update();
        }
        // Draw
        BeginDrawing();

        ClearBackground(GRAY);

        world.Draw();
        for (auto& crow : crows)
        {
            crow.Draw();
        }

        EndDrawing();
    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}
