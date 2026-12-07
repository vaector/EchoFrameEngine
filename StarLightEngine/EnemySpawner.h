#pragma once
#include "raylib.h"
class EnemySpawner
{
public:
	Vector3 position = { 0 };
	float radius = 20;


	static void DrawSpawners();

	EnemySpawner(Vector3 pos);

};

