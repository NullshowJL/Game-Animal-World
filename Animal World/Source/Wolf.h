#pragma once
#include "Entity.h"
#include <memory> 

class Sheep;

enum class WolfState
{
    PURSUE,
    EAT,
    BREED,
    WANDER
};

class Wolf : public Entity
{
public:
    Wolf(Vector2 pos, World& worldRef); 

    virtual void Sense(const World& world) override;
    virtual void Decide() override;
    virtual void Act() override;
    virtual void Draw() override;
    EntityType GetType() const override
    {
        return WOLF;
    }

    bool seesSheep = false; 

private:
    WolfState state; 
    float walkSpeed = 2.0f * TargetFps; 
    float runSpeed = 4.0f * TargetFps; 
    Color color = PURPLE;
    std::shared_ptr<Sheep> targetSheep;
    const float eatRange = 30.0f; 
    float lastDecayTime = 0.0f; 
};