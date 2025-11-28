#include "Sheep.h"
#include "raymath.h"
#include "World.h"
#include "Grass.h"
#include "Wolf.h"

#define ESCAPE_RADIUS 100.0f

Sheep::Sheep(Vector2 pos, World& worldRef) :
    Entity(pos, worldRef),
    state(SheepState::WANDER)
{
}

void Sheep::Sense(const World& world) 
{
    const float senseRange = 100.0f; 

    seesGrass = false;
    seesWolf = false;
    float minDistance = numeric_limits<float>::max();
    Vector2 closestGrassPosition = { 0, 0 }; 

    for (int y = 0; y < world.gridHeight; ++y)
    {
        for (int x = 0; x < world.gridWidth; ++x)
        {
            auto& cell = world.grid[y][x];
            for (const auto& entity : cell.entities)
            {
                auto grass = dynamic_pointer_cast<Grass>(entity);
                if (grass)
                {
                    float distance = Vector2Distance(this->position, grass->position);
                    if (distance < minDistance && distance <= senseRange)
                    {
                        minDistance = distance;
                        closestGrassPosition = grass->position;
                        seesGrass = true;
                    }
                }

                auto wolf = dynamic_pointer_cast<Wolf>(entity);
                if (wolf && Vector2Distance(position, wolf->position) <= senseRange)
                {
                    seesWolf = true;
                }
            }
        }
    }

    if (seesGrass)
    {
        nearestGrassPosition = closestGrassPosition;
    }
    else
    {
        nearestGrassPosition = Vector2{}; 
    }
}

void Sheep::Decide()
{
    if (seesWolf)
    {
        state = SheepState::EVADE;
    }
    else if (health < 20 && seesGrass) 
    {
        state = SheepState::EAT;
    }
    else if (health > 80)
    {
        state = SheepState::BREED;
    }
    else if (seesGrass)
    {
        state = SheepState::FIND_GRASS;
    }
    else
    {
        state = SheepState::WANDER;
    }
}

void Sheep::Act()
{
    DecayHealth(5.0f, lastDecayTime, 2.0f); 

    switch (state)
    {
    case SheepState::EVADE:
    {
        Vector2 escapeDirection = CalculateEscapeDirection();
        const float dt = GetFrameTime();
        position.x += escapeDirection.x * runSpeed * dt;
        position.y += escapeDirection.y * runSpeed * dt;
        break;
    }
    case SheepState::EAT:
    {
        bool hasEaten = false;
        for (int y = 0; y < world.gridHeight; ++y)
        {
            for (int x = 0; x < world.gridWidth; ++x)
            {
                auto& cell = world.grid[y][x];
                for (const auto& entity : cell.entities)
                {
                    auto grass = dynamic_pointer_cast<Grass>(entity);
                    if (grass)
                    {
                        if (CheckCollisionCircles(this->position, sheepRadius, grass->position, grassRadius))
                        {
                            grass->health -= 20; 
                            if (grass->health <= 0)
                            {
                                grass->shouldBeRemoved = true; 
                            }
                            health += 10; 
                            if (health > 100) health = 100;
                            hasEaten = true;
                            break; 
                        }
                    }
                }
                if (hasEaten) break;
            }
            if (hasEaten) break;
        }

        if (!hasEaten)
        {
            state = SheepState::WANDER; 
        }
        break;
        }
        case SheepState::BREED:
        {
            Vector2 newPosition = { position.x + GetRandomValue(-20, 20), position.y + GetRandomValue(-20, 20) };

            auto newSheep = make_shared<Sheep>(newPosition, world);
            int gridX = static_cast<int>(newPosition.x) / cellWidth; 
            int gridY = static_cast<int>(newPosition.y) / cellHeight; 
            world.AddEntity(newSheep, gridX, gridY);

            health -= 50; 
            if (health < 0) health = 0;
            state = SheepState::FIND_GRASS; 
            break;
        }
        case SheepState::FIND_GRASS:
        {
            Vector2 direction = Vector2Subtract(nearestGrassPosition, position);
            direction = Vector2Normalize(direction);
            const float dt = GetFrameTime();
            position.x += direction.x * walkSpeed * dt;
            position.y += direction.y * walkSpeed * dt;
            state = SheepState::EAT;
            break;
        }
        case SheepState::WANDER:
        {
            Wander(lastDirectionChangeTime, direction, walkSpeed,sheepRadius);
            break;
        }
    }
}

void Sheep::Draw()
{
    DrawCircleV(position, sheepRadius, WHITE);
}

Vector2 Sheep::CalculateEscapeDirection()
{
    Vector2 escapeVector = { 0, 0 };
    int wolvesCount = 0;

    for (int y = 0; y < world.gridHeight; ++y)
    {
        for (int x = 0; x < world.gridWidth; ++x)
        {
            auto& cell = world.grid[y][x];
            for (const auto& entity : cell.entities)
            {
                auto wolf = dynamic_pointer_cast<Wolf>(entity);
                if (wolf)
                {
                    float distance = Vector2Distance(position, wolf->position);

                    if (distance < ESCAPE_RADIUS)
                    {
                        Vector2 toWolf = Vector2Subtract(wolf->position, position);
                        escapeVector = Vector2Subtract(escapeVector, toWolf);
                        wolvesCount++;
                    }
                }
            }
        }
    }

    if (wolvesCount > 0)
    {
        escapeVector = Vector2Scale(escapeVector, 1.0f / wolvesCount);
        escapeVector = Vector2Normalize(escapeVector);
    }

    return escapeVector;
}