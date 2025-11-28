#pragma once
#include "raylib.h"
#include "Constants.h"

class World; 

class Entity
{
public: 
    Entity(Vector2 pos, World& worldRef);

    virtual void Sense(const World& worldRef) = 0;
    virtual void Decide() = 0; 
    virtual void Act() = 0; 

    virtual void Update()
    {
        frameCounter++;
        if (frameCounter >= 5)
        {
            Sense(world);
            Decide();
            frameCounter = 0;
        }
        Act();
    }

    virtual void Draw() = 0; 
    virtual EntityType GetType() const = 0; 

    Vector2 position; // pixel position
    float health;
    int frameCounter = 0; 
    World& world; 
    bool shouldBeRemoved = false; 
    float lastDirectionChangeTime; 
    float directionChangeInterval; 
    Vector2 direction; 

    void Wander(float& lastDirectionChangeTime, Vector2& direction, float walkSpeed, float entityRadius);
    void DecayHealth(float healthDecayAmount, float& lastDecayTime, float healthDecayInterval);
};