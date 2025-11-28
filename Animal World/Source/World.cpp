#include "World.h"
#include <cassert>
#include <memory>
#include "Entity.h"
#include "Grass.h"
#include "Sheep.h"
#include "Wolf.h"

World::World(int gridWidth, int gridHeight) :
    gridWidth(gridWidth),
    gridHeight(gridHeight),
    grid(gridHeight, vector<Cell>(gridWidth))
{
    InitEntities();
}

void World::InitEntities()
{
    // Initialization positions on map 40*40 grids
    std::vector<Vector2> points = {
        {33, 12}, {20, 30}, {30, 30},
        {14, 10}, {22, 20}, {33, 30},
        {20, 31}, {11, 12}, {15, 10},
        {25, 20}, {35, 15}, {12, 25},
        {15, 35}, {16, 17}, {11, 33},
        {11, 22}, {30, 5}, {21, 20},
        {33, 2}, {17, 3}, {15, 20},
        {25, 11}, {35, 6}, {4, 17},
        {5, 14}, {6, 18}, {15, 15}
    };

    assert(gridHeight > 0 && gridWidth > 0);

    for (int i = 0; i < min(10, static_cast<int>(points.size())); ++i)
    {
        Vector2 pixelPos = { points[i].x * cellWidth, points[i].y * cellHeight };

        auto grass = make_shared<Grass>(pixelPos, *this);
        entities.push_back(grass); 

        int gridX = static_cast<int>(pixelPos.x) / cellWidth;
        int gridY = static_cast<int>(pixelPos.y) / cellHeight;
        AddEntity(grass, gridX, gridY); 
    }

    for (int i = 15; i < min(24, static_cast<int>(points.size())); ++i)
    {
        Vector2 pixelPos = { points[i].x * cellWidth, points[i].y * cellHeight };

        auto sheep = make_shared<Sheep>(pixelPos, *this);
        entities.push_back(sheep);

        int gridX = static_cast<int>(pixelPos.x) / cellWidth;
        int gridY = static_cast<int>(pixelPos.y) / cellHeight;
        AddEntity(sheep, gridX, gridY); 
    }

    for (int i = 24; i < min(27, static_cast<int>(points.size())); ++i)
    {
        Vector2 pixelPos = { points[i].x * cellWidth, points[i].y * cellHeight };

        auto wolf = make_shared<Wolf>(pixelPos, *this);
        entities.push_back(wolf);

        int gridX = static_cast<int>(pixelPos.x) / cellWidth;
        int gridY = static_cast<int>(pixelPos.y) / cellHeight;
        AddEntity(wolf, gridX, gridY); 
    }
}

void World::AddEntity(shared_ptr<Entity> entity, int gridX, int gridY)
{
    if (IsValidPosition(gridX, gridY))
    {
        grid[gridY][gridX].entities.push_back(entity);
    }
}


void World::MoveEntity(shared_ptr<Entity> entity, int oldX, int oldY, int newX, int newY)
{
    if (IsValidPosition(oldX, oldY) && IsValidPosition(newX, newY))
    {
        auto& oldCell = grid[oldY][oldX].entities;
        auto iter = find_if(oldCell.begin(), oldCell.end(), [&](const shared_ptr<Entity>& e) { return e == entity; });
        if (iter != oldCell.end())
        {
            oldCell.erase(iter);
            AddEntity(entity, newX, newY);
        }
    }
}

bool World::IsValidPosition(int x, int y) const
{
    return x >= 0 && x < gridWidth && y >= 0 && y < gridHeight;
}

bool World::IsValidPositionForGrass(int gridX, int gridY) const 
{
    if (!IsValidPosition(gridX, gridY)) 
    {
        return false;
    }

    const auto& cell = grid[gridY][gridX];
    for (const auto& entity : cell.entities) 
    {
        if (dynamic_pointer_cast<Grass>(entity)) 
        {
            return false; 
        }
    }

    return true; 
}

void World::Update()
{
    for (int y = 0; y < gridHeight; ++y)
    {
        for (int x = 0; x < gridWidth; ++x)
        {
            auto& cell = grid[y][x];
            for (auto it = cell.entities.begin(); it != cell.entities.end(); )
            {
                auto& entity = *it;
                entity->Update();

                if (entity->shouldBeRemoved)
                {
                    it = cell.entities.erase(it); 
                    continue; 
                }

                auto grass = dynamic_pointer_cast<Grass>(entity);
                if (grass && grass->shouldSpread && (GetTime() - grass->lastSpreadTime) >= grass->spreadInterval)
                {
                    Vector2 newPosInPixels = { grass->position.x + GetRandomValue(-50, 50), grass->position.y + GetRandomValue(-50, 50) };

                    int gridX = static_cast<int>(newPosInPixels.x) / cellWidth;
                    int gridY = static_cast<int>(newPosInPixels.y) / cellHeight;

                    if (IsValidPositionForGrass(gridX, gridY))
                    {
                        AddEntity(make_shared<Grass>(newPosInPixels, *this), gridX, gridY);
                    }
                    grass->shouldSpread = false; 
                    grass->lastSpreadTime = static_cast<float>(GetTime());
                }
                ++it; 
            }
        }
    }

    UpdateGrid();
}

void World::UpdateGrid()
{
    vector<vector<Cell>> newGrid(gridHeight, vector<Cell>(gridWidth));

    for (int y = 0; y < gridHeight; ++y)
    {
        for (int x = 0; x < gridWidth; ++x)
        {
            for (auto& entity : grid[y][x].entities)
            {
                if (!entity->shouldBeRemoved)
                {
                    int newX = static_cast<int>(entity->position.x) / cellWidth;
                    int newY = static_cast<int>(entity->position.y) / cellHeight;
                    if (IsValidPosition(newX, newY))
                    {
                        newGrid[newY][newX].entities.push_back(entity);
                    }
                }
            }
        }
    }
    grid = move(newGrid);
}

void World::Draw()
{
    for (int y = 0; y < gridHeight; ++y)
    {
        for (int x = 0; x < gridWidth; ++x)
        {
            auto& cell = grid[y][x];

            for (const auto& entity : cell.entities)
            {
                entity->Draw();
            }
        }
    }
}

