#include "Wolf.h"
#include "World.h"
#include "raymath.h"
#include "Sheep.h"

Wolf::Wolf(Vector2 pos, World& worldRef) :
    Entity(pos, worldRef),
    targetSheep(nullptr),
    state(WolfState::WANDER)
{
}

void Wolf::Sense(const World& world)
{
    float senseRange = 150.0f; 

    if (targetSheep && Vector2Distance(position, targetSheep->position) <= senseRange)
    {
        seesSheep = true;
        return;
    }

    targetSheep = nullptr;
    seesSheep = false;
    float minDistance = numeric_limits<float>::max();

    for (const auto& entity : world.entities)
    {
        if (entity->GetType() == EntityType::SHEEP)
        {
            float distance = Vector2Distance(position, entity->position);
            if (distance < senseRange && distance < minDistance)
            {
                minDistance = distance;
                targetSheep = dynamic_pointer_cast<Sheep>(entity);
                seesSheep = true;
            }
        }
    }
}

void Wolf::Decide()
{
    if (targetSheep && !targetSheep->shouldBeRemoved && seesSheep)
    {
        float distanceToSheep = Vector2Distance(position, targetSheep->position);

        if (health < 100)
        {
            if (distanceToSheep < eatRange)
            {
                state = WolfState::EAT;
                color = RED; 
            }
            else
            {
                state = WolfState::PURSUE;
                color = BROWN; 
            }
        }
        else
            state = WolfState::BREED; 
    }
    else
    {
        state = health >= 100 ? WolfState::BREED : WolfState::WANDER;
        color = health >= 100 ? DARKBLUE : PURPLE; 
    }
}

void Wolf::Act()
{
    DecayHealth(4.0f, lastDecayTime, 2.0f); 

    switch (state)
    {
    case WolfState::PURSUE:
    {
        float eatRange = 20.0f;

        if (targetSheep && !targetSheep->shouldBeRemoved) 
        {
            Vector2 direction = Vector2Subtract(targetSheep->position, this->position);
            direction = Vector2Normalize(direction);

            const float dt = GetFrameTime();
            this->position.x += direction.x * this->runSpeed * dt;
            this->position.y += direction.y * this->runSpeed * dt;

            float distance = Vector2Distance(this->position, targetSheep->position);
            if (distance < eatRange) 
            {
                state = WolfState::EAT;
            }
        }
        else 
        {
            state = WolfState::WANDER;
            targetSheep.reset(); 
        }
        break;
    }
    case WolfState::EAT:
    {        
            if (targetSheep && !targetSheep->shouldBeRemoved)
            {
                if (CheckCollisionCircles(this->position, wolfRadius, targetSheep->position, sheepRadius))
                {
                    targetSheep->health -= 40;
                    health += 30; 
                    if (health > 100) health = 100;

                    if (targetSheep->health <= 0)
                    {
                        targetSheep->shouldBeRemoved = true; 
                        targetSheep = nullptr;
                        seesSheep = false;                        
                    }
                    state = WolfState::WANDER; 
                }
            }
            else
            {
                state = WolfState::WANDER;
            }
        break;
    }
    case WolfState::BREED:
    {        
        Vector2 newPosition = { position.x + GetRandomValue(-30, 30), position.y + GetRandomValue(-30, 30) };

        auto newWolf = make_shared<Wolf>(newPosition, world);
        int gridX = static_cast<int>(newPosition.x) / cellWidth; 
        int gridY = static_cast<int>(newPosition.y) / cellHeight; 
        world.AddEntity(newWolf, gridX, gridY);

        health -= 80; 
        if (health < 0) health = 0;
        state = WolfState::PURSUE; 
        break;
    }
    case WolfState::WANDER:        
        Wander(lastDirectionChangeTime, direction, walkSpeed,wolfRadius);
        break;
    }
}

void Wolf::Draw()
{
    DrawCircleV(position, wolfRadius, color);
}