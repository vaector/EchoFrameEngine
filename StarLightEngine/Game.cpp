#include "Game.h"
#include "GameShared.h"
#include <string>
#include  <iostream>
#include "Socket.h"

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

	//Draw Enemy Spawners
	EnemySpawner::DrawSpawners();
}

void Game::DrawRealFree()
{
	//Draw the game scene, render all the entities and UI elements for free camera mode.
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
<<<<<<< HEAD
	//Update the game state, handle input, update entities.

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

	if (IsKeyPressed(KEY_G)) {
		GameShared::enemies.push_back(new Dregs(GameShared::enemySpawners[0]->position));
	}
=======
	//update the game state, handle input, update entities for player-controlled camera mode.
}

void Game::UpdateRealFree()
{
	//Update the game state, handle input, update entities for free camera mode.
>>>>>>> origin
}

void Game::UpdateEditor()
{
	//Update the Tile editor Additions


}

void Game::UpdateImgui()
{
	//Update the ImGui interface, handle ImGui events and interactions.
}
