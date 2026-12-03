#include "Socket.h"
#include "GameShared.h"


void Socket::DrawSockets()
{
	for (auto& [name, trigger] : Shared::boxTriggers) {
		if (name.find("socket") != std::string::npos) {
			DrawText(name.c_str(), Shared::ToTile(trigger.pos).x, Shared::ToTile(trigger.pos).z, 4, BLUE);
		}
	}
}

std::string Socket::GetHitSocketName()
{
	for (auto& [name, trigger] : Shared::boxTriggers)
	{
		if (name.find("socket") != std::string::npos &&
			!IsSocketUsed(name) &&
			trigger.IsRayHit(Shared::playerRay))
			return name;
	}

	return "";
}

bool Socket::IsSocketUsed(const std::string& socketName)
{
	for (const auto& cable : GameShared::cables)
	{
		if (cable.startSocket == socketName || cable.endSocket == socketName)
			return true;
	}

	return false;
}
