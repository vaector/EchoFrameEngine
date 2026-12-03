#pragma once
#include <string>
#include <vector>
#include "raylib.h"

//Cable Gun
enum CableState
{
	None,
	FirstEndpointAttached,
	Connected
};

struct CableBend
{
	Vector3 pos;
	float   side;   // +1 / -1: which way the cable turns at this bend
};

class Cable
{

public:
	std::string startSocket = "";
	std::string endSocket = "";
	CableState state = FirstEndpointAttached;//Cable State

	std::vector<CableBend> bends;// clear() this whenever the cable is reset/cancelled

	static const float MAX_CABLE_LENGTH;

	static bool Connected(std::string firstSocket, std::string secondSocket);
	static void OpenDoor(int doorId);
	static void DrawCable();
	static float GetCableLength(Vector3 start, Vector3 end, const std::vector<CableBend>& bends);


};

