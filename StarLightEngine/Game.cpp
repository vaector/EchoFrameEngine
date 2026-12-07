#include "Game.h"
#include "GameShared.h"
#include <string>
#include  <iostream>
#include "Socket.h"
#include "GameImGui.h"

void Game::Start()
{
	//Start the game, initialize all the necessary components and resources.

	GameShared::hand.CreateHand("handGun");
	GameShared::enemySpawners.push_back(new EnemySpawner(Shared::free.cam.position));
	
}

void Game::DrawRealPlayer()
{
	//Draw the game scene, render all the entities and UI elements.
	Cable::DrawCable();
	
	//Draw all the enemies in the game
	for (auto& enemy : GameShared::enemies)
	{
		enemy->Draw();
	}

}

void Game::DrawRealFree()
{
	//Draw the game scene, render all the entities and UI elements for free camera mode.
	
	//Draw Enemy Spawners
	EnemySpawner::DrawSpawners();
}

void Game::DrawEditor()
{
	//Draw the tile editor Additions

	//Sockets
	Socket::DrawSockets();
	
}

void Game::DrawUi()
{
	//Draw the game UI elements, such as health bars, score, etc.
	GameShared::hand.DrawHand();

}

void Game::UpdateRealPlayer()
{
	//update the game state, handle input, update entities for player-controlled camera mode.

	GameShared::hand.UpdateHand();

	//Cable Puzzels
	for(auto& cable: GameShared::cables)
	{
		//Open the door with ID 103 when the cable is connected between socket_1 and socket_2
		if(cable.Connected("socket_1", "socket_2") && cable.Connected("socket_3", "socket_4")) cable.OpenDoor(103);
	}


	//Update all the enemies in the game
	for (auto& enemy : GameShared::enemies)
	{
		enemy->Update();
	}
	
}

void Game::UpdateRealFree()
{
	//Update the game state, handle input, update entities for free camera mode.
}

void Game::UpdateEditor()
{
	//Update the Tile editor Additions


}

void Game::UpdateImgui()
{
	//Update the ImGui interface, handle ImGui events and interactions.
	GameImGui::UpdateImGui();
	
}
