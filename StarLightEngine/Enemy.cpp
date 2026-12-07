#include "Enemy.h"
#include  "GameShared.h"

void Enemy::AddEnemy(Enemy* enemy)
{
    if (enemy == nullptr)
        return;

    GameShared::enemies.push_back(enemy);
}

void Enemy::RemoveEnemy(Enemy* enemy)
{
    auto& enemies = GameShared::enemies;

    auto it = std::find(enemies.begin(), enemies.end(), enemy);

    if (it != enemies.end())
    {
        delete* it;
        enemies.erase(it);
    }
}