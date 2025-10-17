#pragma once
#include "framework.h"
#include "Iris.h"
#include "Abilities.h"
#include "FortInventory.h"

namespace GameMode {
	enum ESpawnActorNameMode : uint8 // you can move these 
	{
		Required_Fatal,
		Required_ErrorAndReturnNull,
		Required_ReturnNull,
		Requested
	};

	struct FActorSpawnParameters
	{
	public:
		FName Name;

		AActor* Template;
		AActor* Owner;
		APawn* Instigator;
		ULevel* OverrideLevel;
		UChildActorComponent* OverrideParentComponent;
		ESpawnActorCollisionHandlingMethod SpawnCollisionHandlingOverride;
		ESpawnActorScaleMethod TransformScaleMethod = ESpawnActorScaleMethod::MultiplyWithRoot;
	public:
		uint8	bRemoteOwned : 1;
	public:
		uint8	bNoFail : 1;
		uint8	bDeferConstruction : 1;
		uint8	bAllowDuringConstructionScript : 1;
		uint8	bForceGloballyUniqueName : 1;
		ESpawnActorNameMode NameMode;
		EObjectFlags ObjectFlags;
		void* CallbackSum_Callable;
		void* CallbackSum_HeapAllocation;
	};


	AFortAthenaAircraft* SpawnAircraft(int InAircraftIdx) // this is 1:1 bro dont break 
	{
		auto GameState = (AFortGameStateAthena*)UWorld::GetWorld()->GameState;
		FActorSpawnParameters SpawnParams{};
		SpawnParams.NameMode = ESpawnActorNameMode::Required_Fatal;
		SpawnParams.ObjectFlags = EObjectFlags::Transactional;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		SpawnParams.bNoFail = true;
		SpawnParams.bDeferConstruction = true;
		auto Aircraft = ((AFortAthenaAircraft * (*)(UWorld*, UClass*, FTransform const*, FActorSpawnParameters*))(ImageBase + 0x132784C))(UWorld::GetWorld(), GameState->MapInfo->AircraftClass, new FTransform(FVector{}, FRotator{}), &SpawnParams);
		Aircraft->AircraftIndex = InAircraftIdx;
		Aircraft->FlightStartTime = -1;
		Aircraft->FlightEndTime = -1;
		Aircraft->DropStartTime = -1;
		Aircraft->DropEndTime = -1;
		Aircraft->FlightInfo = GameState->MapInfo->FlightInfos[InAircraftIdx];
		auto newTransform = FTransform(Aircraft->FlightInfo.FlightStartLocation, Aircraft->FlightInfo.FlightStartRotation);
		auto FinishSpawning = (void (*)(AActor*, FTransform&, bool, void*, ESpawnActorScaleMethod)) (ImageBase + 0xD6489C);
		FinishSpawning(Aircraft, newTransform, false, nullptr, ESpawnActorScaleMethod::MultiplyWithRoot);
		return Aircraft;
	}

	void (*HandleMatchHasStartedOG)(AFortGameModeAthena* GameMode);
	void HandleMatchHasStarted(AFortGameModeAthena* GameMode) // this is 1:1 bro dont break 
	{
		HandleMatchHasStartedOG(GameMode);
		Misc::SetGamePhase(GameMode, EAthenaGamePhase::Warmup);
		Misc::SetGamePhaseStep(GameMode, EAthenaGamePhaseStep::Warmup);

		auto Time = (float)UGameplayStatics::GetTimeSeconds(UWorld::GetWorld());
		auto WarmupDuration = Globals::WarmupTime;

		auto GamePhaseLogic = UFortGameStateComponent_BattleRoyaleGamePhaseLogic::Get(GameMode);

		GamePhaseLogic->WarmupCountdownStartTime = Time;
		GamePhaseLogic->WarmupCountdownEndTime = Time + WarmupDuration;
		GamePhaseLogic->WarmupCountdownDuration = WarmupDuration;
		GamePhaseLogic->WarmupEarlyCountdownDuration = 0.f;
		auto GameState = (AFortGameStateAthena*)GameMode->GameState;
		auto Aircraft = SpawnAircraft(0);
		GamePhaseLogic->Aircrafts_GameState.Add(Aircraft);
		GamePhaseLogic->Aircrafts_GameMode.Add(Aircraft);
	}

	bool ReadyToStartMatch(AGameMode* This) {
		if (!This || !This->GameState) {
			Log("ReadyToStartMatch: GameMode or GameState does not exist!");
			return false;
		}

		AFortGameModeAthena* GameMode = (AFortGameModeAthena*)This;
		AFortGameStateAthena* GameState = (AFortGameStateAthena*)GameMode->GameState;
		UFortGameStateComponent_BattleRoyaleGamePhaseLogic* GamePhaseLogic = UFortGameStateComponent_BattleRoyaleGamePhaseLogic::Get(UWorld::GetWorld());

		float CurrentTime = UGameplayStatics::GetDefaultObj()->GetTimeSeconds(UWorld::GetWorld());
		float WarmupTime = Globals::WarmupTime;

		static bool bSetupPlaylist = false;
		static bool bSetupMatch = false;
		static bool bSetupServer = false;

		if (!bSetupPlaylist) {
			bSetupPlaylist = true;
			UFortPlaylistAthena* Playlist = nullptr;
			if (Globals::bCreativeEnabled) {
				Playlist = StaticLoadObject<UFortPlaylistAthena>("/Game/Athena/Playlists/Creative/Playlist_PlaygroundV2.Playlist_PlaygroundV2");
			}
			else {
				//Playlist = StaticLoadObject<UFortPlaylistAthena>("/Game/Athena/Playlists/Playlist_DefaultSolo.Playlist_DefaultSolo");
				Playlist = UObject::FindObject<UFortPlaylistAthena>("FortPlaylistAthena Playlist_DefaultSolo.Playlist_DefaultSolo");
			}

			if (!Playlist) {
				Log("Could not find playlist!");
				return false;
			}
			else {
				Log("Found Playlist: " + Playlist->GetFullName());
			}

			GamePhaseLogic->GamePhase = EAthenaGamePhase::Setup;
			GamePhaseLogic->OnRep_GamePhase(EAthenaGamePhase::Setup);
			GamePhaseLogic->HandleGamePhaseStepChanged(EAthenaGamePhaseStep::Setup);

			GameState->CurrentPlaylistInfo.BasePlaylist = Playlist;
			GameState->CurrentPlaylistInfo.OverridePlaylist = Playlist;
			GameState->CurrentPlaylistInfo.PlaylistReplicationKey++;
			GameState->CurrentPlaylistInfo.MarkArrayDirty();

			GameMode->CurrentPlaylistName = Playlist->PlaylistName;
			GameMode->CurrentPlaylistId = Playlist->PlaylistId;
			GameMode->WarmupRequiredPlayerCount = 1;

			GameMode->bDBNOEnabled = Playlist->MaxTeamSize > 1;
			GameMode->bAlwaysDBNO = Playlist->MaxTeamSize > 1;
			GameState->bDBNODeathEnabled = Playlist->MaxTeamSize > 1;
			GameState->SetIsDBNODeathEnabled(Playlist->MaxTeamSize > 1);

			GameMode->GameSession->MaxPlayers = Playlist->MaxPlayers;
			GameMode->GameSession->MaxSpectators = 0;
			GameMode->GameSession->MaxPartySize = Playlist->MaxSquadSize;
			GameMode->GameSession->MaxSplitscreensPerConnection = 2;
			GameMode->GameSession->bRequiresPushToTalk = false;
			GameMode->GameSession->SessionName = UKismetStringLibrary::Conv_StringToName(FString(L"GameSession"));

			GamePhaseLogic->WarmupCountdownEndTime = CurrentTime + WarmupTime;
			GamePhaseLogic->WarmupCountdownDuration = WarmupTime;
			GamePhaseLogic->WarmupCountdownStartTime = CurrentTime;
			GamePhaseLogic->WarmupEarlyCountdownDuration = WarmupTime;
			GamePhaseLogic->OnRep_WarmupCountdownEndTime();

			GamePhaseLogic->bGameModeWillSkipAircraft = Playlist->bSkipAircraft;
			GamePhaseLogic->AirCraftBehavior = Playlist->AirCraftBehavior;

			GameState->bIsUsingDownloadOnDemand = false;
			GameMode->bDisableGCOnServerDuringMatch = true;

			GameMode->DefaultPawnClass = StaticLoadObject<UClass>("/Game/Athena/PlayerPawn_Athena.PlayerPawn_Athena_C");
			if (GameMode->DefaultPawnClass) {
				Log("DefaultPawnClass: " + GameMode->DefaultPawnClass->GetFullName());
			}
			else {
				Log("DefaultPawnClass is null!");
			}

			Globals::MaxPlayersPerTeam = Playlist->MaxSquadSize;
			Globals::NextTeamIndex = Playlist->DefaultFirstTeam;

			GameState->OnRep_CurrentPlaylistId();
			GameState->OnRep_CurrentPlaylistInfo();

			Log("Setup Playlist!");
		}

		if (!GameState->MapInfo) { // cant listen without map being fully loaded
			return false;
		}

		if (!bSetupMatch) {
			bSetupMatch = true;

			UAthenaAISettings* AISettingsInstance = nullptr;

			for (int i = 0; i < UObject::GObjects->Num(); i++)
			{
				auto Object = UObject::GObjects->GetByIndex(i);
				if (Object && Object->Class == UAthenaAISettings::StaticClass())
				{
					AISettingsInstance = (UAthenaAISettings*)Object;
					break;
				}
			}

			GameState->DefaultParachuteDeployTraceForGroundDistance = 10000;

			if (AISettingsInstance) {
				Log("FoundAISettingsInstance!");

				AISettingsInstance->AIServices.Add(UAthenaAIServicePlayerBots::StaticClass());
				//AISettingsInstance->AIServices.Add(StaticLoadObject<UClass>("/Game/Athena/AI/Phoebe/AIServices/BP_Phoebe_AIService_Loot.BP_Phoebe_AIService_Loot_C"));
				//AISettingsInstance->AIServices.Add(StaticLoadObject<UClass>("/Game/Athena/AI/Phoebe/AIServices/BP_Phoebe_AIService_Cover.BP_Phoebe_AIService_Cover_C"));
				//AISettingsInstance->AIServices.Add(UAthenaAIServiceVehicle::StaticClass());
				//AISettingsInstance->AIServices.Add(UAthenaAIServiceGroup::StaticClass());

				GameMode->AISettings = AISettingsInstance;

				GameMode->AISettings->MaxFootstepHearingRange = 3000.0f;
				GameMode->AISettings->ReducedDeAggroRange = 3500.0f;
			}
			else {
				Log("Couldnt Find AISettingsInstance!");
				GameMode->AISettings = StaticLoadObject<UAthenaAISettings>("/Game/Athena/AI/AISettings/Phoebe_Default_AISettings.Phoebe_Default_AISettings");

				GameMode->AISettings->AIServices.Free();

				GameMode->AISettings->AIServices.Add(UAthenaAIServicePlayerBots::StaticClass());
				GameMode->AISettings->AIServices.Add(StaticLoadObject<UClass>("/Game/Athena/AI/Phoebe/AIServices/BP_Phoebe_AIService_Loot.BP_Phoebe_AIService_Loot_C"));
				GameMode->AISettings->AIServices.Add(StaticLoadObject<UClass>("/Game/Athena/AI/Phoebe/AIServices/BP_Phoebe_AIService_Cover.BP_Phoebe_AIService_Cover_C"));
				GameMode->AISettings->AIServices.Add(UAthenaAIServiceVehicle::StaticClass());
				GameMode->AISettings->AIServices.Add(UAthenaAIServiceGroup::StaticClass());
				GameMode->AISettings->AIServices.Add(UAthenaAIServiceCreativePlayerBots::StaticClass());
				GameMode->AISettings->AIServices.Add(UAthenaAISettingsAIDIrectorLOD::StaticClass());
			}

			if (!GameMode->SpawningPolicyManager)
			{
				GameMode->SpawningPolicyManager = SpawnActor<AFortAthenaSpawningPolicyManager>({}, {});
			}
			GameMode->SpawningPolicyManager->GameModeAthena = GameMode;
			GameMode->SpawningPolicyManager->GameStateAthena = GameState;

			GameMode->AIDirector = SpawnActor<AAthenaAIDirector>({});
			GameMode->AIDirector->Activate();
			GameMode->AISettings->bAllowAIDirector = true;

			GameMode->AIGoalManager = SpawnActor<AFortAIGoalManager>({});
			GameMode->AISettings->bAllowAIGoalManager = true;

			UAISystem::GetDefaultObj()->AILoggingVerbose();

			for (size_t i = 0; i < UObject::GObjects->Num(); i++)
			{
				UObject* Obj = UObject::GObjects->GetByIndex(i);
				if (Obj && Obj->IsA(UAthenaCharacterItemDefinition::StaticClass()))
				{
					std::string SkinsData = ((UAthenaCharacterItemDefinition*)Obj)->Name.ToString();

					if (SkinsData.contains("Athena_Commando") || SkinsData.contains("CID_Character") || !SkinsData.contains("CID_NPC") || !SkinsData.contains("CID_VIP") || !SkinsData.contains("CID_TBD"))
					{
						Characters.push_back((UAthenaCharacterItemDefinition*)Obj);
					}
				}
				if (Obj && Obj->IsA(UAthenaBackpackItemDefinition::StaticClass()))
				{
					Backpacks.push_back((UAthenaBackpackItemDefinition*)Obj);
				}
				if (Obj && Obj->IsA(UAthenaPickaxeItemDefinition::StaticClass()))
				{
					Pickaxes.push_back((UAthenaPickaxeItemDefinition*)Obj);
				}
				if (Obj && Obj->IsA(UAthenaDanceItemDefinition::StaticClass()))
				{
					std::string EmoteData = ((UAthenaDanceItemDefinition*)Obj)->Name.ToString();

					if (EmoteData.contains("EID") || !EmoteData.contains("Sync") || !EmoteData.contains("Owned"))
					{
						Dances.push_back((UAthenaDanceItemDefinition*)Obj);
					}

				}
				if (Obj && Obj->IsA(UAthenaGliderItemDefinition::StaticClass()))
				{
					Gliders.push_back((UAthenaGliderItemDefinition*)Obj);
				}
			}

			for (auto& Level : GameState->CurrentPlaylistInfo.BasePlaylist->AdditionalLevels)
			{
				bool Success = false;
				ULevelStreamingDynamic::LoadLevelInstanceBySoftObjectPtr(UWorld::GetWorld(), Level, FVector(), FRotator(), &Success, FString(), nullptr, false);
				FAdditionalLevelStreamed level{};
				level.bIsServerOnly = false;
				level.LevelName = Level.ObjectID.AssetPath.AssetName;
				if (Success) GameState->AdditionalPlaylistLevelsStreamed.Add(level);
			}
			for (auto& Level : GameState->CurrentPlaylistInfo.BasePlaylist->AdditionalLevelsServerOnly)
			{
				bool Success = false;
				ULevelStreamingDynamic::LoadLevelInstanceBySoftObjectPtr(UWorld::GetWorld(), Level, FVector(), FRotator(), &Success, FString(), nullptr, false);
				FAdditionalLevelStreamed level{};
				level.bIsServerOnly = true;
				level.LevelName = Level.ObjectID.AssetPath.AssetName;
				if (Success) GameState->AdditionalPlaylistLevelsStreamed.Add(level);
			}
			GameState->OnRep_AdditionalPlaylistLevelsStreamed();
			GameState->OnFinishedStreamingAdditionalPlaylistLevel();

			Log("Initialized Game!");
		}
		
		if (!bSetupServer) {
			bSetupServer = true;

			UWorld* World = UWorld::GetWorld();
			if (World) {
				void* WorldContext = GetWorldContextFromObject(UEngine::GetEngine(), World);
				FName GameNetDriver = UKismetStringLibrary::Conv_StringToName(L"GameNetDriver");
				World->NetDriver = CreateNetDriver(UEngine::GetEngine(), WorldContext, GameNetDriver);

				if (World->NetDriver) {
					if (Globals::bUseIris) {
						*(bool*)(__int64(World->NetDriver) + 0x741) = true;
					}
					World->NetDriver->NetDriverName = GameNetDriver;
					World->NetDriver->World = World;

					FURL URL{};
					URL.Port = 7777;
					FString Error;

					for (int i = 0; i < World->LevelCollections.Num(); i++) {
						World->LevelCollections[i].NetDriver = World->NetDriver;
					}

					SetWorld(World->NetDriver, World);

					if (InitListen(World->NetDriver, World, URL, false, Error)) {
						SetWorld(World->NetDriver, World);
						GameMode->bWorldIsReady = true;

						static void* (*InitializeFlightPath)(AFortAthenaMapInfo*, AFortGameStateAthena*, UFortGameStateComponent_BattleRoyaleGamePhaseLogic*, bool, double, float, float) = decltype(InitializeFlightPath)(ImageBase + 0x787FF4C);
						InitializeFlightPath(GameState->MapInfo, GameState, UFortGameStateComponent_BattleRoyaleGamePhaseLogic::Get(World), false, 0.f, 0.f, 360.f);

						Log("Listening: 7777");
						SetConsoleTitleA("Astral-S26 | Listening: 7777");
					}
					else {
						Log("InitListen return false, Failed to listen! Error: " + Error.ToString());
					}
				}
				else {
					Log("World->NetDriver is null, Failed to listen!");
				}
			}
			else {
				Log("UWorld::GetWorld() returned null, Failed to listen!");
			}
		}
		
		if (UWorld::GetWorld()->NetDriver->ClientConnections.Num() != 0)
		{
			UCurveTable* AthenaGameDataTable = GameState->AthenaGameDataTable;
			if (AthenaGameDataTable)
			{
				static FName DefaultSafeZoneDamageName = FName(UKismetStringLibrary::Conv_StringToName(FString(L"Default.SafeZone.Damage")));

				for (const auto& [RowName, RowPtr] : ((UDataTable*)AthenaGameDataTable)->RowMap)
				{
					if (RowName != DefaultSafeZoneDamageName)
						continue;

					FSimpleCurve* Row = (FSimpleCurve*)RowPtr;
					for (auto& Key : Row->Keys)
					{
						FSimpleCurveKey* KeyPtr = &Key;

						if (KeyPtr->Time == 0.f)
						{
							KeyPtr->Value = 0.f;
						}
					}

					Row->Keys.Add(FSimpleCurveKey(1.f, 0.01f));
				}
			}
			else {
				Log("No AthenaGameDataTable!");
			}

			UGameplayStatics::GetDefaultObj()->GetAllActorsOfClass(UWorld::GetWorld(), AFortPlayerStartWarmup::StaticClass(), &PlayerStarts);
			UGameplayStatics::GetAllActorsOfClass(UWorld::GetWorld(), ABuildingFoundation::StaticClass(), &BuildingFoundations);

			Log("ReadyToStartMatch: Return True!");
			return true;
		}
		else
		{
			GamePhaseLogic->WarmupCountdownEndTime = CurrentTime + WarmupTime;
			GamePhaseLogic->WarmupCountdownDuration = WarmupTime;
			GamePhaseLogic->WarmupCountdownStartTime = CurrentTime;
			GamePhaseLogic->WarmupEarlyCountdownDuration = WarmupTime;
			GamePhaseLogic->OnRep_WarmupCountdownEndTime();
		}

		return false;
	}

	APawn* SpawnDefaultPawnFor(AFortGameModeAthena* GameMode, AFortPlayerController* Player, AActor* StartingLoc) {
		Log("SpawnDefaultPawnFor Called!");

		AFortPlayerPawnAthena* Pawn = (AFortPlayerPawnAthena*)GameMode->SpawnDefaultPawnAtTransform(Player, StartingLoc->GetTransform());

		//ApplyCharacterCustomization((AFortPlayerStateAthena*)Player->PlayerState, Pawn);

		ForceNetUpdateAndReplicate(Pawn, true, false);
		return Pawn;
	}

	void (*HandleStartingNewPlayerOG)(AFortGameModeAthena* GameMode, AFortPlayerControllerAthena* NewPlayer);
	void HandleStartingNewPlayer(AFortGameModeAthena* GameMode, AFortPlayerControllerAthena* NewPlayer)
	{
		Log("HandleStartingNewPlayer Called!");
		AFortGameStateAthena* GameState = (AFortGameStateAthena*)UWorld::GetWorld()->GameState;

		auto PlayerState = (AFortPlayerStateAthena*)NewPlayer->PlayerState;

		if (!PlayerState)
			return HandleStartingNewPlayerOG(GameMode, NewPlayer);

		UFortWeaponMeleeItemDefinition* PickDef = StaticLoadObject<UFortWeaponMeleeItemDefinition>("/Game/Athena/Items/Weapons/WID_Harvest_Pickaxe_Athena_C_T01.WID_Harvest_Pickaxe_Athena_C_T01");
		if (PickDef) {
			FortInventory::GiveItem(NewPlayer, PickDef, 1, 0);
		}
		else {
			Log("Pick Doesent Exist!");
		}

		for (size_t i = 0; i < GameMode->StartingItems.Num(); i++)
		{
			if (GameMode->StartingItems[i].Count > 0)
			{
				FortInventory::GiveItem(NewPlayer, GameMode->StartingItems[i].Item, GameMode->StartingItems[i].Count, 0);
			}
		}

		PlayerState->SquadId = PlayerState->TeamIndex - 3;
		PlayerState->OnRep_SquadId();

		static TArray<UFortAbilitySet*> AbilitySets;
		if (AbilitySets.Num() == 0) {
			AbilitySets.Add(StaticLoadObject<UFortAbilitySet>("/Game/Abilities/Player/Generic/Traits/DefaultPlayer/GAS_AthenaPlayer.GAS_AthenaPlayer"));
			AbilitySets.Add(UObject::FindObject<UFortAbilitySet>("FortAbilitySet AS_TacticalSprint.AS_TacticalSprint"));
			AbilitySets.Add(UObject::FindObject<UFortAbilitySet>("FortAbilitySet AS_Ascender.AS_Ascender"));
		}
		for (auto& AbilitySet : AbilitySets)
			Abilities::GiveAbilitySet(PlayerState->AbilitySystemComponent, AbilitySet);

		FGameMemberInfo Member;
		Member.MostRecentArrayReplicationKey = -1;
		Member.ReplicationID = -1;
		Member.ReplicationKey = -1;
		Member.TeamIndex = PlayerState->TeamIndex;
		Member.SquadId = PlayerState->SquadId;
		Member.MemberUniqueId = PlayerState->UniqueID;

		GameState->GameMemberInfoArray.Members.Add(Member);
		GameState->GameMemberInfoArray.MarkItemDirty(Member);

		if (!NewPlayer->MatchReport)
		{
			NewPlayer->MatchReport = (UAthenaPlayerMatchReport*)UGameplayStatics::SpawnObject(UAthenaPlayerMatchReport::StaticClass(), NewPlayer);
		}

		static auto Bars = StaticLoadObject<UFortItemDefinition>("/Game/Items/ResourcePickups/Athena_WadsItemData.Athena_WadsItemData");
		if (Bars) {
			FortInventory::GiveItem(NewPlayer, Bars, UKismetMathLibrary::RandomIntegerInRange(0, 5000), 0);
		}

		UAthenaGadgetItemDefinition* VictoryCrown = StaticLoadObject<UAthenaGadgetItemDefinition>("/VictoryCrownsGameplay/Items/AGID_VictoryCrown.AGID_VictoryCrown");
		if (VictoryCrown) {
			FortInventory::GiveItem(NewPlayer, VictoryCrown, 1, 0);
		}

		//ForceNetUpdateAndReplicate(NewPlayer, true, true);

		return HandleStartingNewPlayerOG(GameMode, NewPlayer);
	}

	EFortTeam(*PickTeamOG)(AFortGameModeAthena* GameMode, uint8_t PreferredTeam, AFortPlayerControllerAthena* Controller);
	EFortTeam PickTeam(AFortGameModeAthena* GameMode, uint8_t PreferredTeam, AFortPlayerControllerAthena* Controller)
	{
		int Ret = Globals::NextTeamIndex;

		++Globals::CurrentPlayersOnTeam;

		if (Globals::CurrentPlayersOnTeam == Globals::MaxPlayersPerTeam)
		{
			Globals::NextTeamIndex++;
			Globals::CurrentPlayersOnTeam = 0;
		}

		Log("PickTeam Called!");
		return EFortTeam(Ret);
	}

	void StartAircraftPhase(AFortGameModeAthena* GameMode)
	{
		Log("StartAircraftPhase Called!");

		AFortGameStateAthena* GameState = GameMode->GameState->Cast<AFortGameStateAthena>();
		UFortGameStateComponent_BattleRoyaleGamePhaseLogic* Logic = UFortGameStateComponent_BattleRoyaleGamePhaseLogic::Get(UWorld::GetWorld());

		for (auto& Player : GameMode->AlivePlayers)
		{
			static void* (*Reset)(AFortPlayerControllerAthena*) = decltype(Reset)(ImageBase + 0x5EA93EC);
			Reset(Player);

			AFortPlayerStateAthena* PlayerState = (AFortPlayerStateAthena*)Player->PlayerState;

			PlayerState->bInAircraft = true;
		}

		Logic->GamePhase = EAthenaGamePhase::Aircraft;
		Logic->OnRep_GamePhase(EAthenaGamePhase::Warmup);
		Logic->HandleGamePhaseStepChanged(EAthenaGamePhaseStep::BusLocked);
		Logic->AircraftStartTime = UGameplayStatics::GetTimeSeconds(UWorld::GetWorld());
		Logic->bAircraftIsLocked = true;
	}

	void OnAircraftEnteredDropZone(UFortGameStateComponent_BattleRoyaleGamePhaseLogic* This) {
		Log("OnAircraftEnteredDropZone Called!");

		This->bAircraftIsLocked = false;
		Misc::SetGamePhaseStep(UWorld::GetWorld(), EAthenaGamePhaseStep::BusFlying);
	}

	void OnAircraftExitedDropZone(UFortGameStateComponent_BattleRoyaleGamePhaseLogic* This) {
		Log("OnAircraftExitedDropZone Called!");

		AFortGameModeAthena* GameMode = (AFortGameModeAthena*)UWorld::GetWorld()->AuthorityGameMode;
		AFortGameStateAthena* GameState = (AFortGameStateAthena*)UWorld::GetWorld()->GameState;

		// Todo: Fix this because the camera doesent follow the player or the player doesent exist?
		for (auto& PC : GameMode->AlivePlayers)
		{
			Log("PC");
			if (!PC || !PC->PlayerState || !((AFortPlayerStateAthena*)PC->PlayerState)->bInAircraft) {
				continue;
			}
			
			AFortPlayerStateAthena* PlayerState = (AFortPlayerStateAthena*)PC->PlayerState;

			GameMode->RestartPlayer(PC);

			if (!PC->MyFortPawn) return;

			PC->MyFortPawn->BeginSkydiving(true);
			PC->ClientSetRotation({}, false);

			PlayerState->bInAircraft = false;
		}

		This->SafeZonesStartTime = (float)UGameplayStatics::GetTimeSeconds(UWorld::GetWorld()) + 60.f;
		Misc::SetGamePhase(GameState, EAthenaGamePhase::SafeZones);
		Misc::SetGamePhaseStep(UWorld::GetWorld(), EAthenaGamePhaseStep::StormForming);
	}

	void Hook() {
		MH_CreateHook((LPVOID)(ImageBase + 0x79181F8), HandleMatchHasStarted, (LPVOID*)&HandleMatchHasStartedOG);

		MH_CreateHook((LPVOID)(ImageBase + 0x791F310), ReadyToStartMatch, nullptr);

		HookVTable(AFortGameModeBR::GetDefaultObj(), 0xE5, SpawnDefaultPawnFor, nullptr);

		HookVTable(AFortGameModeBR::GetDefaultObj(), 0xEB, HandleStartingNewPlayer, (LPVOID*)&HandleStartingNewPlayerOG);

		MH_CreateHook((LPVOID)(ImageBase + 0x791D0F8), PickTeam, (LPVOID*)&PickTeamOG);

		Log("GameMode Hooked!");
	}
}