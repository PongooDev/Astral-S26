#pragma once
#include "framework.h"

namespace Globals {
	bool bClient = false;

	bool bIsProdServer = false;
	bool bCreativeEnabled = false;
	bool bSTWEnabled = false;

	bool bUseIris = true;

	float WarmupTime = 30.f;

	float MaxTickRate = 30.f;

	int MinPlayersForEarlyStart = 10;

	//REAL PLAYERS
	static int NextTeamIndex = 0;
	static int CurrentPlayersOnTeam = 0;
	static int MaxPlayersPerTeam = 1;
}