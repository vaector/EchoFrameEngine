#pragma once
#include <string>

class Socket
{

public:
	static void DrawSockets();

	//Helpers
	static std::string GetHitSocketName();
	static bool IsSocketUsed(const std::string& socketName);

};

