#pragma once
#include "TileEditor.h"
#include <unordered_map>
#include <string>
#include "Ramp.h"
#include "WorldObject.h"
#include "NPC.h"
#include "Cutscene.h"
#include "Player.h"
#include "LightSystem.h"
#include "Decal.h"
#include "DoorSwitch.h"
#include "BoxTrigger.h"

namespace Shared {
	extern bool editorMode;//EditorMode = 2D Tile Map Editor
	extern bool freeCamMode;//FreeCamMode = free cam in 3D Editor
	extern float worldScale;
	extern Vector2 worldPivot;

	extern bool popupOpen;
	extern std::vector<Wall*> walls;
	extern int globalWallHeight;
	extern std::unordered_map<std::string, Texture2D> textures;
	extern std::unordered_map<std::string, Model> models;
	extern std::unordered_map<int, WorldObject> worldObjects;
	extern std::vector<Sector> sectors;
	extern std::vector<Ramp> ramps;

	extern std::string* selectedTextureName;
	extern std::string* selectedModelName;
	extern CollisionType selectedCollisionType;
	extern bool sectorMode;
	extern bool floorOnly;
	extern bool ceilingOnly;
	extern int floor;
	extern bool onImguiWindow;
	extern bool doorMode;
	extern std::vector<DoorSwitch> doorSwitches;
	extern Vector3 playerPos;
	extern bool setPlayerPos;
	extern Player player;
	extern Player free;

	//Rays
	extern Ray freeRay;
	extern Ray playerRay;

	extern int layer;

	extern bool npcMode;
	extern std::unordered_map<std::string, NPC> npcs;
	extern NPC* selectedNpc;
	extern std::unordered_map<std::string, std::vector< std::string>> modelAnimationNames;

	extern WorldObject* selectedWorldObject;

	//Brush
	extern bool brushMode;
	extern float brushRadius;
	extern int brushAmount;

	extern float maxRenderDistance;

	extern Cutscene cutscenes;
	extern std::string trackName;
	extern bool isCutscenePlaying;

	extern std::unordered_map<std::string, Sound> sounds;
	extern std::unordered_map<std::string, Music> music;

	extern bool isMeshInstance;
	extern Vector3 rotationAxis;
	extern Vector3 entityScale;

	//Lights and Shaders
	extern std::vector<Light> lights;
	extern std::unordered_map<std::string, Shader> shaders;

	//Decals
	extern std::vector<Decal> decals;
	extern Decal* selectedDecal;

	//Dialouge System
	extern bool dialougeMode;

	//Triggers
	extern std::unordered_map< std::string, BoxTrigger> boxTriggers;
	extern BoxTrigger* selectedBoxTrigger;

	extern BoundingBox GetUpdatedBoundingBox(const BoundingBox& original, Vector3 position, Vector3 scale, Vector3 rotationAxis, float rotationAngle);
	
	extern Vector3 ToWorld(Vector3 p);// Tile-editor 2D point -> 3D world XZ
	extern Vector3 ToTile(Vector3 p);// 3D world XZ -> tile-editor 2D point (inverse)

}

//-------WALLS VECTOR------> A vector of walls(wall-> {{start position, end position}, floor, texture}) -> SHARED.H (Shared::walls)
//-------SECTORS VECTOR------> A vector of sectors(sector->{vector of points, floor, texture}) -> SHARED.H (Shared::sectors)
//-------TEXTURES MAP------> A map of textures(key-> filename, val->Texture2D) -> SHARED.H (Shared::sectors)
//-------SELECTEDTEXTURE---> A pointer pointing at the selected texture through the tilemap editor imgui window. -> SHARED.H (Shared::sectors)
//-------SECTORMODE--------> bool value. -> true means consider new walls for a sector | false means do not consider(no sectors)
//-------FLOOR-------------> The floor currently on-> updated in ImguiWindow.h.
//-------RAMPMODE----------> bool value that tells us if we are adding ramps or not.(ImguiWindow.h)
//-------onImguiWindow-----> bool value that tells us if the cursor is on an IMGUI window/Item(ImguiWindow.h)