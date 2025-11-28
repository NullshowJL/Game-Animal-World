#include "Crow.h"
#include "raymath.h"
#include "Constants.h"

Crow::Crow(float x, float y) :
	position({ x, y }),
	acceleration({ 0, 0 }),
	maxForce(.1f),
	maxSpeed(4.0f)
{
	int vx = GetRandomValue(-4, 4);
	int vy = GetRandomValue(-4, 4);

	if (vx == 0 && vy == 0)
	{
		vx = 2;
		vy = 2;
	}

	velocity = { static_cast<float>(vx), static_cast<float>(vy) };
}

void Crow::Update()
{
	Vector2 randomAccel = { GetRandomValue(-100,100) / 100.f,GetRandomValue(-100,100) / 100.f };
	randomAccel = Vector2Limit(randomAccel, 0.2f);
	ApplyForce(randomAccel);

	position = Vector2Add(position, velocity);
	velocity = Vector2Add(velocity, acceleration);
	velocity = Vector2Limit(velocity, maxSpeed);

	acceleration = { 0, 0 };

	CheckBorders();
}

void Crow::ApplyForce(const Vector2& force)
{
	acceleration = Vector2Add(acceleration, force);
}

Vector2 Crow::Cohesion(vector<Crow>& crows)
{
	Vector2 sum = { 0, 0 }; 
	int count = 0; 
	for (Crow& other : crows)
	{
		float d = Vector2Distance(position, other.position); 
		if (d > 0 && d < perceptionRadius)
		{
			sum = Vector2Add(sum, other.position); 
			count++;
		}
	}
	if (count > 0)
	{
		sum = Vector2Scale(sum, 1.f / count); 

		Vector2 cohesionForce = Seek(sum);
		cohesionForce = Vector2Scale(cohesionForce, 0.5);
	}
	return { 0,0 };
}

Vector2 Crow::Seek(Vector2 target)
{
	Vector2 desired = Vector2Subtract(target, position); 
	desired = Vector2Normalize(desired); 
	desired = Vector2Scale(desired, maxSpeed); 

	Vector2 steer = Vector2Subtract(desired, velocity);
	steer = Vector2Limit(steer, maxForce); 
	return steer;
}

Vector2 Crow::Alignment(vector<Crow>& crows)
{
	Vector2 averageVelocity = { 0,0 };
	int count = 0; 
	for (auto& other : crows)
	{
		float d = Vector2Distance(position, other.position);
		if (d > 0 && d < perceptionRadius)
		{
			averageVelocity = Vector2Add(averageVelocity, other.velocity);
			count++;
		}
	}
	if (count > 0)
	{
		averageVelocity = Vector2Scale(averageVelocity, 1.f / count);
		averageVelocity = Vector2Normalize(averageVelocity); 
		averageVelocity = Vector2Scale(averageVelocity, maxSpeed); 
		Vector2 steer = Vector2Subtract(averageVelocity, velocity);
		steer = Vector2Limit(steer, maxForce); 
		return steer;
	}
	return { 0,0 }; 
}

Vector2 Crow::Vector2Limit(Vector2 v, float max)
{
	if (Vector2Length(v) > max)
	{
		v = Vector2Normalize(v); 
		v = Vector2Scale(v, max);
	}
	return v;
}

void Crow::CheckBorders()
{
	if (position.x < 0)
		position.x = screenWidth;
	else if (position.x > screenWidth)
		position.x = 0;

	if (position.y < 0)
		position.y = screenHeight;
	else if (position.y > screenHeight)
		position.y = 0;
}

Vector2 Crow::Separation(vector<Crow>& crows)
{
	Vector2 steer = { 0,0 };
	int count = 0; 
	float desiredSeparation = 30.f;
	for (auto& other : crows)
	{
		float d = Vector2Distance(position, other.position);
		if (d > 0 && d < desiredSeparation)
		{
			Vector2 diff = Vector2Subtract(position, other.position); 
			diff = Vector2Normalize(diff); 
			diff = Vector2Scale(diff, 1 / d); 
			steer = Vector2Add(steer, diff);
			count++;
		}
	}
	if (count > 0)
	{
		steer = Vector2Scale(steer, 1.f / count);
	}

	if (Vector2Length(steer) > 0)
	{
		steer = Vector2Normalize(steer); 
		steer = Vector2Scale(steer, maxSpeed); 
		steer = Vector2Subtract(steer, velocity); 
		steer = Vector2Limit(steer, maxForce);
	}
	return steer;
}

void Crow::ApplyBehavior(vector<Crow>& crows)
{
	Vector2 alignmentForce = Alignment(crows);
	ApplyForce(alignmentForce);
	Vector2 cohesionForce = Cohesion(crows);
	ApplyForce(cohesionForce);
	Vector2 separationForce = Separation(crows);
	ApplyForce(separationForce);
}

void Crow::Draw()
{
	double angle = atan2(velocity.y, velocity.x);
	Vector2 center = { position.x, position.y }; 
	int sides = 3;
	float radius = 15; 
	float rotation = static_cast<float>(angle * (180.f / PI) - 90); 
	DrawPoly(center, sides, radius, rotation, BLACK);
}