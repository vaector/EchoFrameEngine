#include "raylib.h"
#include "Engine.h"
#include <iostream>
#include "rlgl.h"
#include "Importer.h"
#include "imgui/rlImGui.h"
#include "ImguiWindow.h"
#include "LightSystem.h"
#include "imgui/imgui.h"
#include "Game.h"

int main() {
    
    const int screenWidth = 1680;
    const int screenHeight = 1024;

    // Create the window and set FPS
    
    SetConfigFlags(FLAG_WINDOW_MAXIMIZED);
    InitWindow(screenWidth, screenHeight, "StarLight Engine");
    //ToggleBorderlessWindowed();
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);

    //ImGui Context
    rlImGuiSetup(true);
    //Initialize Audio
	InitAudioDevice();

    //Init Textures(Images)
    Importer::InitTextures();
    Importer::InitModels();
    Importer::InitModelAnimationNames();

    //Init Sounds and Music
    Importer::InitSounds();
    Importer::InitMusic();

    //Init Light
    Importer::InitShaders();
    LightSystem::InitLights();

    Engine engine;

	//Reserve memory for sectors and walls to improve performance
    Shared::sectors.reserve(1024);
    Shared::walls.reserve(1024);

    ImguiWindow imgui;
    
    bool running = true;

    while (running)
    {
        //Close window upon pressing the Window "Red X" Button.
        if (WindowShouldClose())
            running = false;

		//Press F to switch between Editor Mode and Real Mode
        if (IsKeyPressed(KEY_F) && Shared::freeCamMode && !Shared::popupOpen && !ImGui::GetIO().WantCaptureKeyboard){
            
            Shared::editorMode = !Shared::editorMode;
            if (!Shared::editorMode) {
                //RealEditor
                Shared::setPlayerPos = true;
                DisableCursor();
            }
            else {
                ImGuiIO& io = ImGui::GetIO();
                io.ConfigFlags &= ~ImGuiConfigFlags_NoMouse;
                EnableCursor();
            }
        }

        //Press P to switch from freecam to playerCam in real Editor Mode
        if(IsKeyPressed(KEY_P) && !Shared::editorMode && !Shared::popupOpen){
            Shared::freeCamMode = !Shared::freeCamMode;
            DisableCursor();
        }

        //----Update------
        if (Shared::editorMode)//TileEditor Updates
            engine.UpdateEditor();
        else if (!Shared::editorMode) {//Real Editor Updates
            if(Shared::freeCamMode)
                engine.UpdateReal(&Shared::free.cam);
            else {
                engine.UpdateReal(&Shared::player.cam);
                
            }
        }

        //----Draw------
        BeginDrawing();
        ClearBackground(BLACK);

        Camera3D* cam = Shared::freeCamMode ? &Shared::free.cam : &Shared::player.cam;

        if (Shared::editorMode) {
            
			//2D Editor
            BeginMode2D(engine.tileEditor.cam);

            engine.DrawEditor();

            EndMode2D();
        }
        else if (!Shared::editorMode) {

			//How far the player can see in the 3D world. (0.01 is the near plane, 10000.0 is the far plane)
            rlSetClipPlanes(0.01, 10000.0);

            //Real(3d Stuff)
			
            BeginMode3D(*cam);
                
            engine.DrawReal(cam);

            EndMode3D();
        }

        //GUI FOR 3D
        if (cam == &Shared::player.cam) {
            engine.DrawGUI();
            Game::DrawUi();
        }


        //Imgui
        rlImGuiBegin();
        if (cam == &Shared::free.cam) {
            imgui.UpdateImguiEditor();
            imgui.UpdateImguiExitPopup(running);
            Game::UpdateImgui();
        }

        rlImGuiEnd();


        EndDrawing();
    }

    //Unload
    Importer::UnloadTextures();
    Importer::UnloadModels();
    Importer::UnloadSounds();
    Importer::UnloadMusic();
    Importer::UnloadShaders();


    rlImGuiShutdown();
	CloseAudioDevice();
    CloseWindow(); 

    return 0;
}