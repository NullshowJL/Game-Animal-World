#pragma once
#include "raylib.h"
#include <vector>
using namespace std;

class Crow
{
public:
	Crow(float x, float y);
	void Update();
	void Draw();
	void ApplyForce(const Vector2& force);
	Vector2 Cohesion(vector<Crow>& crows);
	Vector2 Seek(Vector2 target);
	Vector2 Alignment(vector<Crow>& crows); 
	Vector2 Vector2Limit(Vector2 v, float max); 
	Vector2 Separation(vector<Crow>& crows);
	void ApplyBehavior(vector<Crow>& crows);
	void CheckBorders();

	Vector2 position; 
	Vector2 velocity; 
	Vector2 acceleration; 
	float maxForce; 
	float maxSpeed; 
};