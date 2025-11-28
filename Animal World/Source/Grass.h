#pragma once
#include "Entity.h"
#include "World.h"

enum class GrassState
{
    GROWING,
    SPREADING,
    TRAMPLED
};

class Grass : public Entity
{
public:
    Grass(Vector2 pos, World& worldRef);

    virtual void Sense(const World& world) override;
    virtual void Decide() override;
    virtual void Act() override;
    virtual void Draw() override;

    EntityType GetType() const override
    {
        return GRASS;
    }

    bool shouldSpread = false;
    float lastSpreadTime = 0.0f; 
    const float spreadInterval = 2.0f; 

private:
    GrassState state; 
    int trampledCounter;
};
