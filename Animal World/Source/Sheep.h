#pragma once
#include "Entity.h"

enum class SheepState
{
    EVADE,
    EAT,
    BREED,
    WANDER,
    FIND_GRASS
};

class Sheep : public Entity
{
public:
    Sheep(Vector2 pos, World& worldRef);

    virtual void Sense(const World& world) override;
    virtual void Decide() override;
    virtual void Act() override;
    virtual void Draw() override;
    EntityType GetType() const override
    {
        return SHEEP;
    }

    bool seesWolf = false;
    bool seesGrass = false; 

private:
    SheepState state; 
    float walkSpeed = 1.0f * TargetFps; 
    float runSpeed = 3.0f * TargetFps;  
    Vector2 nearestGrassPosition{}; 
    Vector2 CalculateEscapeDirection();
    float lastDecayTime = 0.0f; 
};