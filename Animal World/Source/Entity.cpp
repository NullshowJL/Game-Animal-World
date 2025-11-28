#include "Entity.h"
#include "raymath.h"
#include "World.h"

Entity::Entity(Vector2 pos, World& worldRef) :
    position(pos),
    health(30),
    world(worldRef),
    lastDirectionChangeTime(-5.f),
    directionChangeInterval(5.f) 
{
    float angle = GetRandomValue(0, 360) * DEG2RAD; 
    direction.x = static_cast<float>(cos(angle)); 
    direction.y = static_cast<float>(sin(angle)); 
}

void Entity::Wander(float& lastDirectionChangeTime, Vector2& direction, float walkSpeed, float entityRadius) 
{
    float currentTime = static_cast<float>(GetTime()); 
    const float dt = GetFrameTime();

    Vector2 nextPosition = {
        position.x + direction.x * walkSpeed * dt,
        position.y + direction.y * walkSpeed * dt
    };

    bool hitHorizontalBoundary = nextPosition.x < entityRadius || nextPosition.x > GetScreenWidth() - entityRadius;
    bool hitVerticalBoundary = nextPosition.y < entityRadius || nextPosition.y > GetScreenHeight() - entityRadius;

    if (hitHorizontalBoundary || hitVerticalBoundary) 
    {
        float newAngle;
        if (hitHorizontalBoundary) 
        {
            newAngle = static_cast<float>(GetRandomValue(180, 360)) + (direction.y > 0 ? 0 : 180);
        }
        else
        {
            newAngle = static_cast<float>(GetRandomValue(180, 360) + (direction.x > 0 ? 90 : -90));
        }
        newAngle *= DEG2RAD; 
        direction.x = static_cast<float>(cos(newAngle));
        direction.y = static_cast<float>(sin(newAngle));

        lastDirectionChangeTime = currentTime;
    }
    else
    {
        position.x += direction.x * walkSpeed * dt;
        position.y += direction.y * walkSpeed * dt;
    }

    position.x = Clamp(position.x, entityRadius, GetScreenWidth() - entityRadius);
    position.y = Clamp(position.y, entityRadius, GetScreenHeight() - entityRadius);
}

void Entity::DecayHealth(float healthDecayAmount, float& lastDecayTime, float healthDecayInterval) 
{
    float currentTime = static_cast<float>(GetTime());
    if (currentTime - lastDecayTime >= healthDecayInterval) 
    {
        health -= healthDecayAmount;
        if (health <= 0) 
        {
            shouldBeRemoved = true;
        }
        lastDecayTime = currentTime;
    }
}