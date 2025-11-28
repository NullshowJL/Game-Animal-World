#pragma once

const int screenWidth = 1200;
const int screenHeight = 1200;

const int cellWidth = 30;
const int cellHeight = 30;

const int gridWidth = screenWidth / cellWidth;  
const int gridHeight = screenHeight / cellHeight; 

const int grassRadius = 10;
const int sheepRadius = 15;
const int wolfRadius = 20;

enum EntityType
{
    GRASS,
    SHEEP,
    WOLF
};

const int crowNum = 100;
const float perceptionRadius = 70.f;

constexpr float TargetFps = 60.0f;

constexpr float GrassMaxHealth = 100.0f;
constexpr float GrassGrowPerSecond = 30.0f;             
constexpr float GrassTrampleDamagePerSecond = 60.0f;    
