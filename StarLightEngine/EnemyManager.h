#pragma once
#include "raylib.h"
#include <vector>
#include "EnemySpawner.h"

class EnemyManager
{

private:
	static EnemySpawner* GetClosestSpawnerFree();
public:

	static void AddSpawner();
	static void RemoveSpawner();

};

