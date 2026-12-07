#include "Engine.h"
#include "Importer.h"
#include "DialougeSystem.h"
#include "Game.h"

Engine::Engine()
{
	// Initialize other engine components here
	this->is_running = true;
	Game::Start();
}

Engine::~Engine()
{
	// Clean up resources here
	this->is_running = false;
}

void Engine::UpdateEditor()
{

	//Update Editor
	tileEditor.UpdateEditor();
	Game::UpdateEditor();
}

void Engine::UpdateReal(Camera3D* cam)
{
	//Update Real Editor and Game
	realEditor.Update(cam);
	if(cam == &Shared::player.cam)
		Game::UpdateRealPlayer();
	else
		Game::UpdateRealFree();
}

void Engine::DrawReal(Camera3D* cam)
{

	//Draw Real Editor and Game
	realEditor.Draw();
	if(cam == &Shared::player.cam)
		Game::DrawRealPlayer();
	else
		Game::DrawRealFree();
}

void Engine::DrawEditor()
{
	//Draw Engine Entities
	tileEditor.Draw();
	Game::DrawEditor();
}

void Engine::DrawGUI()
{
	//Draw GUI Elements
	DrawFPS(GetScreenWidth()/2, 0);//FPS
	DrawCircle(GetScreenWidth() / 2, GetScreenHeight() / 2, 1, WHITE); //Crosshair

	if (Shared::dialougeMode) {
		DialougeSystem::DrawDialouge();//Dialouge Box Draw
		DialougeSystem::RenderDialougeTexts(DialougeSystem::selectedDialougeNpcName, DialougeSystem::selectedDialougeName);//Dialouge Text
	}


}
