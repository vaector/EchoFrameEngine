#include "Cable.h"
#include "GameShared.h"

const float Cable::MAX_CABLE_LENGTH = 600.f;

bool Cable::Connected(std::string firstSocket, std::string secondSocket)
{
	for(const auto& cable : GameShared::cables)
	{
		if((cable.startSocket == firstSocket && cable.endSocket == secondSocket) ||
		   (cable.startSocket == secondSocket && cable.endSocket == firstSocket))
		{
			return true;
		}
	}

	return false;
}

void Cable::OpenDoor(int doorId)
{
	for (auto& wall : Shared::walls) {
		if (wall->id != doorId) continue;

		//Found the wall check if it is open and if it is NOT a door. if true then return.
		if (!wall->isDoor) return;//Check if it is a door
		if (wall->isOpen) return;//check if it is already open

		//If the wall is a door and it is closed then open it.
		wall->isOpen = true;

	}
}
void Cable::DrawCable()
{
	for (auto& cable : GameShared::cables)
	{
		Vector3 start = Shared::boxTriggers[cable.startSocket].pos;
		Vector3 end;

		if (cable.state == CableState::Connected)
			end = Shared::boxTriggers[cable.endSocket].pos;
		else if (cable.state == CableState::FirstEndpointAttached)
			end = Vector3Subtract(Shared::playerRay.position, { 0, 2, 0 });
		else
			continue;

		GameShared::UpdateBends(start, end, cable.bends);
		GameShared::DrawBezier(start, end, cable.bends);
	}
}

float Cable::GetCableLength(Vector3 start, Vector3 end, const std::vector<CableBend>& bends)
{
	float length = 0.0f;
	Vector3 prev = start;

	for (const auto& b : bends)
	{
		length += Vector3Distance(prev, b.pos);
		prev = b.pos;
	}
	return length + Vector3Distance(prev, end);
}

