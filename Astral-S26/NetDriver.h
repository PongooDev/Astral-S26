#pragma once
#include "framework.h"
#include "GamePhase.h"
#include "Iris.h"

namespace NetDriver {
	inline void (*TickFlushOG)(UNetDriver*, float);
	void TickFlush(UNetDriver* Driver, float DeltaTime)
	{
		if (!Driver)
			return TickFlushOG(Driver, DeltaTime);

		AFortGameModeAthena* GameMode = (AFortGameModeAthena*)UWorld::GetWorld()->AuthorityGameMode;
		AFortGameStateAthena* GameState = (AFortGameStateAthena*)UWorld::GetWorld()->GameState;

		if (Driver->ClientConnections.Num() != 0) {
			if (Globals::bUseIris) {
				Iris::ServerReplicateActors(Driver, DeltaTime);
			}
			else {
				Replication::ServerReplicateActors(Driver, DeltaTime);
			}
			GamePhase::GamePhaseTick();
		}

		return TickFlushOG(Driver, DeltaTime);
	}


	float GetMaxTickRate()
	{
		return Globals::MaxTickRate;
	}

	void Hook() {
		MH_CreateHook((LPVOID)(ImageBase + 0x381B060), TickFlush, (LPVOID*)&TickFlushOG);

		MH_CreateHook((LPVOID)(ImageBase + 0x15A64B4), GetMaxTickRate, nullptr);

		Log("NetDriver Hooked!");
	}
}