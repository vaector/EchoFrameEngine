#pragma once
#include "raylib.h"
#include <string>

class Enemy
{
public:
    int id = 0;
    Vector3 pos = { 0 };
    std::string modelName = "";
	Vector3  scale = { 50, 50, 50 };
	Vector3  rotationAxis = { 0, 1, 0 };
	float  rotationAngle = 0.0f;


    virtual void Update() = 0;
    virtual void Draw() = 0;

    static void AddEnemy(Enemy* enemy);
    static void RemoveEnemy(Enemy* enemy);

    virtual ~Enemy() = default;
};