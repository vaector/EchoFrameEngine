#include "GameImGui.h"
#include "imgui/imgui.h"
#include "imgui/rlImGui.h"
#include "GameShared.h"
void GameImGui::UpdateImGui()
{
	ImGui::SetNextWindowPos(
		ImVec2(GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f),
		ImGuiCond_Appearing,
		ImVec2(0.5f, 0.5f)
	);

	ImGui::Begin("Game Editor");

	if(ImGui::CollapsingHeader("Enemy Spawners"))
	{
		if (ImGui::Button("Add Enemy Spawner")) {
			GameShared::enemySpawners.push_back(new EnemySpawner(Shared::free.cam.position));
		}
	}


	ImGui::End();
}
