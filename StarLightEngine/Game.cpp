#include "Game.h"
#include "GameShared.h"
#include <string>
#include  <iostream>
#include "Socket.h"

void Game::Start()
{
	//Start the game, initialize all the necessary components and resources.

	GameShared::hand.CreateHand("handGun");
}

void Game::DrawReal()
{
	//Draw the game scene, render all the entities and UI elements.
	Cable::DrawCable();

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

void Game::UpdateReal()
{
	//Update the game state, handle input, update entities.

	GameShared::hand.UpdateHand();


	for(auto& cable: GameShared::cables)
	{
		//Open the door with ID 103 when the cable is connected between socket_1 and socket_2
		if(cable.Connected("socket_1", "socket_2") && cable.Connected("socket_3", "socket_4")) cable.OpenDoor(103);
	}

}

void Game::UpdateEditor()
{
	//Update the Tile editor Additions


}
