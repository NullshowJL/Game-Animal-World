#include "Grass.h"
#include "World.h"
#include "Constants.h"

Grass::Grass(Vector2 pos, World& worldRef) :
    Entity(pos, worldRef),
    state(GrassState::GROWING),
    trampledCounter(0)
{
}

void Grass::Sense(const World& world)
{
    Vector2 grassPosition = this->position;

    // Only check 8 grid-neighbors
    int gridX = static_cast<int>(grassPosition.x) / cellWidth;
    int gridY = static_cast<int>(grassPosition.y) / cellHeight;

    for (int dy = -1; dy <= 1; ++dy)
    {
        for (int dx = -1; dx <= 1; ++dx)
        {
            int nx = gridX + dx;
            int ny = gridY + dy;
            if (!world.IsValidPosition(nx, ny)) continue;

            const Cell& cell = world.grid[ny][nx];
            for (const auto& entity : cell.entities)
            {
                if (entity->GetType() == SHEEP || entity->GetType() == WOLF)
                {
                    Vector2 entityPosition = entity->position;
                    int entityRadius = (entity->GetType() == SHEEP ? sheepRadius : wolfRadius);
                    if (CheckCollisionCircles(grassPosition, grassRadius, entityPosition, static_cast<float>(entityRadius)))
                    {
                        state = GrassState::TRAMPLED;
                        trampledCounter = 5;
                        return; 
                    }
                }
            }
        }
    }
}

void Grass::Decide()
{
    if (state == GrassState::TRAMPLED && trampledCounter > 0)
    {
        trampledCounter--;
        if (trampledCounter == 0)
        {
            state = GrassState::GROWING; 
        }
    }
    else if (health >= 100)
    {
        state = GrassState::SPREADING; 
    }
    else
    {
        state = GrassState::GROWING; 
    }
}

void Grass::Act()
{
    switch (state)
    {
    case GrassState::GROWING:
    {
        const float dt = GetFrameTime();
        health += GrassGrowPerSecond * dt;
        if (health > GrassMaxHealth) 
        {
            health = GrassMaxHealth;
        }
        break;
    }
    case GrassState::SPREADING:
        shouldSpread = true;
        break;
    case GrassState::TRAMPLED:
    {
        const float dt = GetFrameTime();
        health -= GrassTrampleDamagePerSecond * dt;
        if (health <= 0)
        {
            shouldBeRemoved = true; 
        }
        break;
    }
    }
}

void Grass::Draw()
{
    DrawCircleV(position, grassRadius, GREEN);
}