#pragma once
#include "framework.h"
#include "GameMode.h"
#include "Misc.h"

namespace GamePhase {
	void GamePhaseTick() // idk why tech did it like that he is sped dont touch you fat shit 
	{
		auto Time = UGameplayStatics::GetTimeSeconds(UWorld::GetWorld());
		auto GamePhaseLogic = UFortGameStateComponent_BattleRoyaleGamePhaseLogic::Get(UWorld::GetWorld());

		static bool gettingReady = false;
		if (!gettingReady)
		{
			if (((AFortGameModeAthena*)UWorld::GetWorld()->AuthorityGameMode)->AlivePlayers.Num() > 0 && GamePhaseLogic->WarmupCountdownEndTime - 10.f <= Time)
			{
				gettingReady = true;

				Misc::SetGamePhaseStep(UWorld::GetWorld(), EAthenaGamePhaseStep::GetReady);
			}
		}

		static bool startedBus = false;
		if (!startedBus)
		{
			if (((AFortGameModeAthena*)UWorld::GetWorld()->AuthorityGameMode)->AlivePlayers.Num() > 0 && GamePhaseLogic->WarmupCountdownEndTime <= Time)
			{
				startedBus = true;

				auto Aircraft = GamePhaseLogic->Aircrafts_GameState[0].Get();
				auto GameState = (AFortGameStateAthena*)UWorld::GetWorld()->GameState;
				auto& FlightInfo = GameState->MapInfo->FlightInfos[0];
				Aircraft->FlightElapsedTime = 0;
				Aircraft->DropStartTime = (float)Time + FlightInfo.TimeTillDropStart;
				Aircraft->DropEndTime = (float)Time + FlightInfo.TimeTillDropEnd;
				Aircraft->FlightStartTime = (float)Time;
				Aircraft->FlightEndTime = (float)Time + FlightInfo.TimeTillFlightEnd;
				Aircraft->ReplicatedFlightTimestamp = (float)Time;
				GamePhaseLogic->bAircraftIsLocked = true;
				for (auto& Player : ((AFortGameModeAthena*)UWorld::GetWorld()->AuthorityGameMode)->AlivePlayers)
				{
					Player->ClientActivateSlot(EFortQuickBars::Primary, 0, 0.f, true, true);
					if (Player->Pawn)
						Player->Pawn->K2_DestroyActor();
					auto Reset = (void (*)(APlayerController*)) (ImageBase + 0x5EA93EC);
					Reset(Player);
				}
				Misc::SetGamePhase(UWorld::GetWorld(), EAthenaGamePhase::Aircraft);
				Misc::SetGamePhaseStep(UWorld::GetWorld(), EAthenaGamePhaseStep::BusLocked);
			}
		}

		static bool busUnlocked = false;
		if (!busUnlocked)
		{
			if (((AFortGameModeAthena*)UWorld::GetWorld()->AuthorityGameMode)->AlivePlayers.Num() > 0 && GamePhaseLogic->Aircrafts_GameState[0]->DropEndTime != -1 && GamePhaseLogic->Aircrafts_GameState[0]->DropStartTime <= Time)
			{
				busUnlocked = true;
				GameMode::OnAircraftEnteredDropZone(GamePhaseLogic);
			}
		}

		static bool startedZones = false;
		if (!startedZones)
		{
			if (((AFortGameModeAthena*)UWorld::GetWorld()->AuthorityGameMode)->AlivePlayers.Num() > 0 && GamePhaseLogic->Aircrafts_GameState[0]->DropEndTime != -1 && GamePhaseLogic->Aircrafts_GameState[0]->DropEndTime <= Time)
			{
				startedZones = true;
				GameMode::OnAircraftExitedDropZone(GamePhaseLogic);
			}
		}
	}
}