#include "Dregs.h"
#include "GameShared.h"
#include "LightSystem.h"

void Dregs::Update()
{

}

void Dregs::Draw()
{
	Model& model = Shared::models[this->modelName];
	for (int i = 0; i < model.materialCount; i++)
		model.materials[i].shader = LightSystem::lightShader.shader;

	DrawModelEx(model, this->pos, this->rotationAxis, this->rotationAngle, this->scale, WHITE);

}

Dregs::Dregs(Vector3 pos)
{
	    this->pos = pos;
		this->modelName = "green_crate1";
		if (GameShared::enemies.empty()) {
			this->id = 0;
		}
		else {
			auto& lastEnemy = GameShared::enemies.back();
			this->id = lastEnemy->id + 1;
		}
}
