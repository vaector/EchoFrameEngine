#include "EnemyManager.h"
#include "GameShared.h"

EnemySpawner* EnemyManager::GetClosestSpawnerFree()
{

	float distance = INFINITY;
	EnemySpawner* closestSpawn = nullptr;
	for (auto& spawn : GameShared::enemySpawners) {
		RayCollision rayCol = GetRayCollisionSphere(Shared::freeRay, spawn->position, spawn->radius);
		if (rayCol.hit && rayCol.distance < distance) {
			closestSpawn = spawn;
		}
	}

	return closestSpawn;
}

void EnemyManager::AddSpawner()
{
	EnemySpawner* spawn = new EnemySpawner(Shared::free.cam.position);

	GameShared::enemySpawners.push_back(spawn);
}

void EnemyManager::RemoveSpawner()
{
	EnemySpawner* spawner = GetClosestSpawnerFree();
	if (!spawner) return;

	auto it = std::find(GameShared::enemySpawners.begin(), GameShared::enemySpawners.end(), spawner);

	if (it != GameShared::enemySpawners.end())
	{
		delete* it;
		GameShared::enemySpawners.erase(it);
	}
}

