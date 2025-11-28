#pragma once
#include "raylib.h"
#include <vector>
#include <memory>
#include <list>
using namespace std;

class Entity;
class Crow;

struct Cell
{
    list<shared_ptr<Entity>> entities;
};

class World
{
public:
    vector<shared_ptr<Entity>> entities;
    World(int gridWidth, int gridHeight);
    void Update();
    void Draw();
    void InitEntities();
    void AddEntity(shared_ptr<Entity> entity, int gridX, int gridY);
    void MoveEntity(shared_ptr<Entity> entity, int oldX, int oldY, int newX, int newY);
    void UpdateGrid();
    bool IsValidPosition(int x, int y) const;

    int gridWidth, gridHeight;
    vector<vector<Cell>> grid; 

private:
    bool IsValidPositionForGrass(int gridX, int gridY) const;
};

