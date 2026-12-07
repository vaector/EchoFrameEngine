#include "EnemySpawner.h"
#include "GameShared.h"

void EnemySpawner::DrawSpawners()
{
	for (auto& spawner: GameShared::enemySpawners) {
		DrawSphereWires(spawner->position, spawner->radius, 8,8,YELLOW);
	}
}

EnemySpawner::EnemySpawner(Vector3 pos)
{
	this->position = pos;

}
