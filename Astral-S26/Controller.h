#pragma once
#include "framework.h"
#include "Iris.h"
#include "FortInventory.h"
#include "Looting.h"
#include "Vehicles.h"

namespace Controller {
	void (*ServerAcknowledgePossessionOG)(APlayerController* This, APawn* P);
	void ServerAcknowledgePossession(APlayerController* This, APawn* P) {
		Log("ServerAcknowledgePossession Called!");
		This->AcknowledgedPawn = P;
		
		((void (*)(APlayerState*, APawn*)) ApplyCharacterCustomization)(This->PlayerState, P);
		ServerAcknowledgePossessionOG(This, P);
	}

	void (*ServerReadyToStartMatchOG)(AFortPlayerControllerAthena* PC);
	void ServerReadyToStartMatch(AFortPlayerControllerAthena* PC) {
		if (!PC) {
			return;
		}

		static bool bSetupWorld = false;
		if (!bSetupWorld)
		{
			bSetupWorld = true;

			Looting::DestroyFloorLootSpawners();
			Vehicles::SpawnVehicles();

			Log("Setup World!");
		}

		return ServerReadyToStartMatchOG(PC);
	}

	void ServerAttemptAircraftJump(UFortControllerComponent_Aircraft* This, FRotator& ClientRotation) {
		AFortGameModeAthena* GameMode = (AFortGameModeAthena*)UWorld::GetWorld()->AuthorityGameMode;

		AFortPlayerControllerAthena* PC = (AFortPlayerControllerAthena*)This->GetOwner();
		AFortPlayerStateAthena* PlayerState = (AFortPlayerStateAthena*)PC->PlayerState;

		GameMode->RestartPlayer(PC);

		if (!PC || !PC->MyFortPawn) return;

		PC->MyFortPawn->BeginSkydiving(true);
		PC->ClientSetRotation(ClientRotation, false);
	}

	void ServerExecuteInventoryItem(AFortPlayerControllerAthena* PlayerController, FGuid ItemGuid)
	{
		if (!PlayerController || !PlayerController->MyFortPawn || PlayerController->IsInAircraft()) return;

		FFortItemEntry* Entry = FortInventory::FindItemEntryByGuid(PlayerController, ItemGuid);

		if (!Entry) return;

		if (PlayerController->MyFortPawn && Entry->ItemDefinition->IsA(UFortWeaponItemDefinition::StaticClass())) {
			PlayerController->MyFortPawn->EquipWeaponDefinition(Entry->ItemDefinition->Cast<UFortWeaponItemDefinition>(), ItemGuid, Entry->TrackerGuid, false);
		}

		if (PlayerController->MyFortPawn && Entry->ItemDefinition->IsA(UFortDecoItemDefinition::StaticClass()))
		{
			PlayerController->MyFortPawn->PickUpActor(nullptr, Entry->ItemDefinition->Cast<UFortDecoItemDefinition>());
			PlayerController->MyFortPawn->CurrentWeapon->ItemEntryGuid = ItemGuid;

			if (PlayerController->MyFortPawn->CurrentWeapon->IsA(AFortDecoTool_ContextTrap::StaticClass())) {
				PlayerController->MyFortPawn->CurrentWeapon->Cast<AFortDecoTool_ContextTrap>()->SetContextTrapItemDefinition(Entry->ItemDefinition->Cast<UFortContextTrapItemDefinition>());
			}
		}
	}

	void (*ServerAttemptInventoryDropOG)(AFortPlayerController* This, FGuid& ItemGuid, int32 Count, bool bTrash);
	void ServerAttemptInventoryDrop(AFortPlayerController* This, FGuid& ItemGuid, int32 Count, bool bTrash) {
		if (!This) return;

		FFortItemEntry* ItemEntry = FortInventory::FindItemEntryByGuid(This, ItemGuid);
		if (ItemEntry) {
			if (!bTrash) {
				SpawnPickup(ItemEntry->ItemDefinition, Count, ItemEntry->LoadedAmmo, This->Pawn->K2_GetActorLocation(), EFortPickupSourceTypeFlag::Player, EFortPickupSpawnSource::Unset, This->Pawn);
			}
			FortInventory::RemoveItem(This, ItemEntry->ItemDefinition, Count);
		}

		if (This->Pawn) {
			This->Pawn->ForceNetUpdate();
		}

		ServerAttemptInventoryDropOG(This, ItemGuid, Count, bTrash);
	}

	inline void (*ServerAttemptInteractOG)(UObject* Context, FFrame& Stack);
	inline void ServerAttemptInteract(UObject* Context, FFrame& Stack)
	{
		AActor* ReceivingActor;
		UPrimitiveComponent* InteractComponent;
		ETInteractionType InteractType;
		UObject* OptionalObjectData;
		EInteractionBeingAttempted InteractionBeingAttempted;
		int32 RequestID;
		Stack.StepCompiledIn(&ReceivingActor);
		Stack.StepCompiledIn(&InteractComponent);
		Stack.StepCompiledIn(&InteractType);
		Stack.StepCompiledIn(&OptionalObjectData);
		Stack.StepCompiledIn(&InteractionBeingAttempted);
		Stack.StepCompiledIn(&RequestID);

		UFortControllerComponent_Interaction* Comp = (UFortControllerComponent_Interaction*)Context;

		if (!ReceivingActor || !Comp) {
			return;
		}

		callOG(Comp, "/Script/FortniteGame.FortControllerComponent_Interaction", ServerAttemptInteract, ReceivingActor, InteractComponent, InteractType, OptionalObjectData, InteractionBeingAttempted, RequestID);
		//ServerAttemptInteractOG(Comp, ReceivingActor, InteractComponent, InteractType, OptionalData, InteractionBeingAttempted);

		AFortPlayerControllerAthena* PC = Cast<AFortPlayerControllerAthena>(Comp->GetOwner());
		if (!PC) {
			return;
		}

		Log("ServerAttemptInteract: " + ReceivingActor->GetName());
		ForceNetUpdateAndReplicate(ReceivingActor, true, true);
		/*if (PC->Pawn) {
			ForceNetUpdateAndReplicate(PC->Pawn, true, true);
		}*/
		if (ReceivingActor->Class) {
			UClass* ActorClass = ReceivingActor->Class;
			Log("Class: " + ActorClass->GetName());
			Log("SuperClass: " + ActorClass->Super->GetFullName());
		}

		if (PC->MyFortPawn && PC->MyFortPawn->IsInVehicle())
		{
			auto Vehicle = PC->MyFortPawn->BP_GetVehicle();

			if (Vehicle)
			{
				auto SeatIdx = PC->MyFortPawn->GetVehicleSeatIndex();
				Log(std::to_string(SeatIdx));
				auto WeaponComp = (UFortVehicleSeatWeaponComponent*)Vehicle->GetComponentByClass(UFortVehicleSeatWeaponComponent::StaticClass());
				if (WeaponComp)
				{
					FortInventory::GiveItem(PC, WeaponComp->WeaponSeatDefinitions[SeatIdx].VehicleWeapon, 1, 9999);
					for (size_t i = 0; i < PC->WorldInventory->Inventory.ReplicatedEntries.Num(); i++)
					{
						if (PC->WorldInventory->Inventory.ReplicatedEntries[i].ItemDefinition == WeaponComp->WeaponSeatDefinitions[SeatIdx].VehicleWeapon)
						{
							PC->SwappingItemDefinition = PC->MyFortPawn->CurrentWeapon->WeaponData;
							PC->ServerExecuteInventoryItem(PC->WorldInventory->Inventory.ReplicatedEntries[i].ItemGuid);
							break;
						}
					}
				}
			}
		}
	}

	void ServerPlayEmoteItem(AFortPlayerControllerAthena* PC, UFortMontageItemDefinitionBase* EmoteAsset, float EmoteRandomNumber) {
		Log("ServerPlayEmoteItem Called!");

		if (!PC || !EmoteAsset)
			return;

		UClass* DanceAbility = StaticLoadObject<UClass>("/Game/Abilities/Emotes/GAB_Emote_Generic.GAB_Emote_Generic_C");
		UClass* SprayAbility = StaticLoadObject<UClass>("/Game/Abilities/Sprays/GAB_Spray_Generic.GAB_Spray_Generic_C");

		if (!DanceAbility || !SprayAbility)
			return;

		auto EmoteDef = (UAthenaDanceItemDefinition*)EmoteAsset;
		if (!EmoteDef)
			return;

		PC->MyFortPawn->bMovingEmote = EmoteDef->bMovingEmote;
		PC->MyFortPawn->EmoteWalkSpeed = EmoteDef->WalkForwardSpeed;
		PC->MyFortPawn->bMovingEmoteForwardOnly = EmoteDef->bMoveForwardOnly;
		PC->MyFortPawn->EmoteWalkSpeed = EmoteDef->WalkForwardSpeed;

		FGameplayAbilitySpec Spec{};
		UGameplayAbility* Ability = nullptr;

		if (EmoteAsset->IsA(UAthenaSprayItemDefinition::StaticClass()))
		{
			Ability = (UGameplayAbility*)SprayAbility->DefaultObject;
		}

		if (Ability == nullptr) {
			Ability = (UGameplayAbility*)DanceAbility->DefaultObject;
		}

		AbilitySpecConstructor(&Spec, Ability, 1, -1, EmoteDef);
		GiveAbilityAndActivateOnce(((AFortPlayerStateAthena*)PC->PlayerState)->AbilitySystemComponent, &Spec.Handle, Spec, nullptr);
	}

	void ServerReturnToMainMenu(AFortPlayerControllerAthena* PC)
	{
		PC->ClientReturnToMainMenuWithTextReason(FText());
	}

	void GetPlayerViewPoint(UObject* Context, FFrame& Stack)
	{
		auto& Loc = Stack.StepCompiledInRef<FVector>();
		auto& Rot = Stack.StepCompiledInRef<FRotator>();
		Stack.IncrementCode();
		auto PlayerController = (AFortPlayerController*)Context;

		if (PlayerController->StateName == ConvFName(L"Spectating"))
		{
			Loc = PlayerController->LastSpectatorSyncLocation;
			Rot = PlayerController->LastSpectatorSyncRotation;
		}
		else if (PlayerController->GetViewTarget())
		{
			Loc = PlayerController->GetViewTarget()->K2_GetActorLocation();
			Rot = PlayerController->GetViewTarget()->K2_GetActorRotation();
		}
	}

	void Hook() {
		HookVTable(AFortPlayerControllerAthena::GetDefaultObj(), 0x131, ServerAcknowledgePossession, (LPVOID*)&ServerAcknowledgePossessionOG);

		HookVTable(AFortPlayerControllerAthena::GetDefaultObj(), 0x27F, ServerReadyToStartMatch, (LPVOID*)&ServerReadyToStartMatchOG);

		HookVTable(UFortControllerComponent_Aircraft::GetDefaultObj(), 0xA5, ServerAttemptAircraftJump, nullptr);

		HookVTable(AFortPlayerControllerAthena::GetDefaultObj(), 0x22d, ServerExecuteInventoryItem, nullptr);

		HookVTable(AFortPlayerControllerAthena::GetDefaultObj(), 0x238, ServerAttemptInventoryDrop, (LPVOID*)&ServerAttemptInventoryDropOG);

		ExecHook("/Script/FortniteGame.FortControllerComponent_Interaction.ServerAttemptInteract", ServerAttemptInteract, ServerAttemptInteractOG);

		HookVTable(AFortPlayerControllerAthena::GetDefaultObj(), 0x1F9, ServerPlayEmoteItem, nullptr);

		//HookVTable(AFortPlayerControllerAthena::GetDefaultObj(), 0x27D, ServerReturnToMainMenu, nullptr);

		ExecHook("/Script/Engine.Controller.GetPlayerViewPoint", GetPlayerViewPoint);

		Log("Hooked Controller!");
	}
}