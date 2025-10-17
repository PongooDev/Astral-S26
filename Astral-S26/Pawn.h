#pragma once
#include "framework.h"
#include "FortInventory.h"

namespace Pawn {
	void MovingEmoteStopped(UObject* Context, FFrame& Stack)
	{
		Stack.IncrementCode();

		AFortPawn* Pawn = (AFortPawn*)Context;

		Log("MovingEmoteStopped Called!");
		if (!Pawn)
			return;

		Pawn->bMovingEmote = false;
		Pawn->bMovingEmoteFollowingOnly = false;
	}

	void ServerHandlePickupInfo(AFortPlayerPawn* Pawn, AFortPickup* PickUp, FFortPickupRequestInfo Params) {
		Log("ServerHandlePickupInfo Called!");
		if (!Pawn || !PickUp || PickUp->bPickedUp)
			return;

		if ((Params.bTrySwapWithWeapon || Params.bUseRequestedSwap) && Pawn->CurrentWeapon && FortInventory::GetQuickBars(Pawn->CurrentWeapon->WeaponData) == EFortQuickBars::Primary && FortInventory::GetQuickBars(PickUp->PrimaryPickupItemEntry.ItemDefinition) == EFortQuickBars::Primary)
		{
			auto PC = (AFortPlayerControllerAthena*)Pawn->Controller;
			auto SwapEntry = FortInventory::FindItemEntryByGuid(PC, Params.SwapWithItem);
			PC->SwappingItemDefinition = (UFortWorldItemDefinition*)SwapEntry;
		}

		Pawn->IncomingPickups.Add(PickUp);

		PickUp->PickupLocationData.bPlayPickupSound = Params.bPlayPickupSound;
		PickUp->PickupLocationData.FlyTime = 0.4f;
		PickUp->PickupLocationData.ItemOwner = Pawn;
		PickUp->PickupLocationData.PickupGuid = PickUp->PrimaryPickupItemEntry.ItemGuid;
		PickUp->PickupLocationData.PickupTarget = Pawn;
		PickUp->OnRep_PickupLocationData();

		PickUp->bPickedUp = true;
		PickUp->OnRep_bPickedUp();

		FortInventory::GiveItem((AFortPlayerController*)Pawn->Controller, PickUp->PrimaryPickupItemEntry.ItemDefinition, PickUp->PrimaryPickupItemEntry.Count, PickUp->PrimaryPickupItemEntry.LoadedAmmo, false);
	}

	__int64 (*CompletePickupAnimationOG)(AFortPickup* Pickup);
	__int64 CompletePickupAnimation(AFortPickup* Pickup)
	{
		//Log("CompletePickupAnimation Called!");
		if (!Pickup) {
			Log("No Pickup!");
			return CompletePickupAnimationOG(Pickup);
		}

		FFortPickupLocationData& PickupLocationData = Pickup->PickupLocationData;
		FFortItemEntry& PickupEntry = Pickup->PrimaryPickupItemEntry;

		AFortPlayerPawnAthena* Pawn = (AFortPlayerPawnAthena*)PickupLocationData.PickupTarget.Get();
		if (!Pawn) {
			Log("No Pawn!");
			return CompletePickupAnimationOG(Pickup);
		}

		AFortPlayerControllerAthena* PC = (AFortPlayerControllerAthena*)Pawn->Controller;
		if (!PC) return CompletePickupAnimationOG(Pickup);
		AFortPlayerStateAthena* PlayerState = (AFortPlayerStateAthena*)PC->PlayerState;
		if (!PlayerState) return CompletePickupAnimationOG(Pickup);
		if (PlayerState->bIsABot) return CompletePickupAnimationOG(Pickup);

		UFortItemDefinition* PickupItemDefinition = PickupEntry.ItemDefinition;

		int PickupCount = PickupEntry.Count;
		int PickupLoadedAmmo = PickupEntry.LoadedAmmo;
		int PickupMaxStackSize = FortInventory::GetMaxStack(PickupItemDefinition);
		if (!PC->WorldInventory) return CompletePickupAnimationOG(Pickup);
		FFortItemEntry* ItemEntry = FortInventory::FindItemEntryByDef(PC, PickupItemDefinition);

		AFortWeapon* CurrentWeapon = Pawn->CurrentWeapon;
		if (!CurrentWeapon || !CurrentWeapon->WeaponData) {
			return CompletePickupAnimationOG(Pickup);
		}

		FVector Drop = Pawn->K2_GetActorLocation() + Pawn->GetActorForwardVector() * 100.f;
		if (ItemEntry) {
			if (PickupItemDefinition->IsStackable()) {
				bool bCanPickup = (ItemEntry->Count + PickupCount) <= PickupMaxStackSize;
				if (PickupItemDefinition->IsA(UFortTrapItemDefinition::StaticClass())) {
					bCanPickup = true;
				}
				if (bCanPickup) {
					FortInventory::GiveItem(PC, PickupItemDefinition, PickupCount, PickupLoadedAmmo, true);
				}
				else {
					int Space = PickupMaxStackSize - ItemEntry->Count;
					int AddToStack = UKismetMathLibrary::GetDefaultObj()->min_0(Space, PickupCount);
					int LeftOver = PickupCount - AddToStack;

					if (AddToStack > 0) {
						FortInventory::GiveItem(PC, PickupItemDefinition, AddToStack, 0, true);
						SpawnPickup(PickupItemDefinition, LeftOver, PickupLoadedAmmo, Drop, EFortPickupSourceTypeFlag::Player, EFortPickupSpawnSource::Unset, Pawn);
					}
					else {
						if (FortInventory::GetQuickBars(CurrentWeapon->WeaponData) == EFortQuickBars::Primary) {
							FFortItemEntry* CurrentWeaponItemEntry = FortInventory::FindItemEntryByDef(PC, CurrentWeapon->WeaponData);

							SpawnPickup(CurrentWeapon->WeaponData, CurrentWeaponItemEntry->Count, CurrentWeaponItemEntry->LoadedAmmo, Drop, EFortPickupSourceTypeFlag::Player, EFortPickupSpawnSource::Unset, Pawn);
							FortInventory::RemoveItem(PC, CurrentWeapon->WeaponData);
							FortInventory::GiveItem(PC, PickupItemDefinition, PickupCount, 0, false);
						}
						else {
							SpawnPickup(PickupItemDefinition, PickupCount, PickupLoadedAmmo, Drop, EFortPickupSourceTypeFlag::Player, EFortPickupSpawnSource::Unset, Pawn);
						}
					}
				}
			}
			else {
				if (FortInventory::GetQuickBars(CurrentWeapon->WeaponData) == EFortQuickBars::Primary) {
					if (FortInventory::IsInventoryFull(PC)) {
						FFortItemEntry* CurrentWeaponItemEntry = FortInventory::FindItemEntryByDef(PC, CurrentWeapon->WeaponData);

						SpawnPickup(CurrentWeapon->WeaponData, CurrentWeaponItemEntry->Count, CurrentWeaponItemEntry->LoadedAmmo, Drop, EFortPickupSourceTypeFlag::Player, EFortPickupSpawnSource::Unset, Pawn);
						FortInventory::RemoveItem(PC, CurrentWeapon->WeaponData);
						FortInventory::GiveItem(PC, PickupItemDefinition, PickupCount, 0);
					}
					else {
						FortInventory::GiveItem(PC, PickupItemDefinition, PickupCount, 0);
					}
				}
				else {
					SpawnPickup(PickupItemDefinition, PickupCount, PickupLoadedAmmo, Drop, EFortPickupSourceTypeFlag::Player, EFortPickupSpawnSource::Unset, Pawn);
				}
			}
		}
		else {
			if (PickupItemDefinition->IsStackable()) {
				if (PickupItemDefinition->IsA(UFortAmmoItemDefinition::StaticClass()) || PickupItemDefinition->IsA(UFortResourceItemDefinition::StaticClass()) ||
					PickupItemDefinition->IsA(UFortTrapItemDefinition::StaticClass())) {
					FortInventory::GiveItem(PC, PickupItemDefinition, PickupCount, 0);
				}
				else {
					if (FortInventory::GetQuickBars(CurrentWeapon->WeaponData) == EFortQuickBars::Primary) {
						if (FortInventory::IsInventoryFull(PC)) {
							FFortItemEntry* CurrentWeaponItemEntry = FortInventory::FindItemEntryByDef(PC, CurrentWeapon->WeaponData);

							SpawnPickup(CurrentWeapon->WeaponData, CurrentWeaponItemEntry->Count, CurrentWeaponItemEntry->LoadedAmmo, Drop, EFortPickupSourceTypeFlag::Player, EFortPickupSpawnSource::Unset, Pawn);
							FortInventory::RemoveItem(PC, CurrentWeapon->WeaponData);
							FortInventory::GiveItem(PC, PickupItemDefinition, PickupCount, 0);
						}
						else {
							FortInventory::GiveItem(PC, PickupItemDefinition, PickupCount, 0);
						}
					}
					else {
						if (FortInventory::IsInventoryFull(PC)) {
							SpawnPickup(PickupItemDefinition, PickupCount, PickupLoadedAmmo, Drop, EFortPickupSourceTypeFlag::Player, EFortPickupSpawnSource::Unset, Pawn);
						}
						else {
							FortInventory::GiveItem(PC, PickupItemDefinition, PickupCount, 0);
						}
					}
				}
			}
			else {
				if (PickupItemDefinition->IsA(UFortTrapItemDefinition::StaticClass())) {
					FortInventory::GiveItem(PC, PickupItemDefinition, PickupCount, PickupLoadedAmmo);
				}
				else if (FortInventory::IsInventoryFull(PC)) {
					if (FortInventory::GetQuickBars(CurrentWeapon->WeaponData) == EFortQuickBars::Primary) {
						FFortItemEntry* CurrentWeaponItemEntry = FortInventory::FindItemEntryByDef(PC, CurrentWeapon->WeaponData);

						SpawnPickup(CurrentWeapon->WeaponData, CurrentWeaponItemEntry->Count, CurrentWeaponItemEntry->LoadedAmmo, Drop, EFortPickupSourceTypeFlag::Player, EFortPickupSpawnSource::Unset, Pawn);
						FortInventory::RemoveItem(PC, CurrentWeapon->WeaponData);
						FortInventory::GiveItem(PC, PickupItemDefinition, PickupCount, PickupLoadedAmmo);
					}
					else {
						SpawnPickup(PickupItemDefinition, PickupCount, PickupLoadedAmmo, Drop, EFortPickupSourceTypeFlag::Player, EFortPickupSpawnSource::Unset, Pawn);
					}
				}
				else {
					FortInventory::GiveItem(PC, PickupItemDefinition, PickupCount, PickupLoadedAmmo);
				}
			}
		}

		FortInventory::Update(PC);

		Pickup->K2_DestroyActor();
		return CompletePickupAnimationOG(Pickup);
	}

	void (*NetMulticast_Athena_BatchedDamageCuesOG)(AFortPlayerPawnAthena* Pawn, FAthenaBatchedDamageGameplayCues_Shared SharedData, FAthenaBatchedDamageGameplayCues_NonShared NonSharedData);
	void NetMulticast_Athena_BatchedDamageCues(AFortPlayerPawnAthena* Pawn, FAthenaBatchedDamageGameplayCues_Shared SharedData, FAthenaBatchedDamageGameplayCues_NonShared NonSharedData)
	{
		if (!Pawn || Pawn->Controller->IsA(ABP_PhoebePlayerController_C::StaticClass()))
			return;

		AFortPlayerControllerAthena* PC = (AFortPlayerControllerAthena*)Pawn->Controller;
		if (!PC) return NetMulticast_Athena_BatchedDamageCuesOG(Pawn, SharedData, NonSharedData);

		if (Pawn->CurrentWeapon) {
			FFortItemEntry* ItemEntry = FortInventory::FindItemEntryByGuid(PC, Pawn->CurrentWeapon->ItemEntryGuid);
			if (!ItemEntry) return NetMulticast_Athena_BatchedDamageCuesOG(Pawn, SharedData, NonSharedData);
			ItemEntry->LoadedAmmo = Pawn->CurrentWeapon->AmmoCount;
			FortInventory::Update(PC, ItemEntry);
		}

		return NetMulticast_Athena_BatchedDamageCuesOG(Pawn, SharedData, NonSharedData);
	}

	void (*OnCapsuleBeginOverlapOG)(UObject* Context, FFrame& Stack);
	void OnCapsuleBeginOverlap(UObject* Context, FFrame& Stack)
	{
		UPrimitiveComponent* OverlappedComp;
		AActor* OtherActor;
		UPrimitiveComponent* OtherComp;
		int32 OtherBodyIndex;
		bool bFromSweep;
		FHitResult SweepResult;
		Stack.StepCompiledIn(&OverlappedComp);
		Stack.StepCompiledIn(&OtherActor);
		Stack.StepCompiledIn(&OtherComp);
		Stack.StepCompiledIn(&OtherBodyIndex);
		Stack.StepCompiledIn(&bFromSweep);
		Stack.StepCompiledIn(&SweepResult);
		Stack.IncrementCode();

		auto Pawn = (AFortPlayerPawn*)Context;

		if (!OtherActor) {
			return;
		}

		if (OtherActor->IsA(AFortPickup::StaticClass()))
		{
			auto PC = (AFortPlayerControllerAthena*)Pawn->GetOwner();
			if (PC->PlayerState->bIsABot) return callOG(Pawn, "/Script/FortniteGame.FortPlayerPawn", OnCapsuleBeginOverlap, OverlappedComp, OtherActor, OtherComp, OtherBodyIndex, bFromSweep, SweepResult);

			AFortPickup* Pickup = (AFortPickup*)OtherActor;

			if (Pickup->PawnWhoDroppedPickup == Pawn)
				return callOG(Pawn, "/Script/FortniteGame.FortPlayerPawn", OnCapsuleBeginOverlap, OverlappedComp, OtherActor, OtherComp, OtherBodyIndex, bFromSweep, SweepResult);

			UFortWorldItemDefinition* Def = (UFortWorldItemDefinition*)Pickup->PrimaryPickupItemEntry.ItemDefinition;

			if (!Def) {
				return callOG(Pawn, "/Script/FortniteGame.FortPlayerPawn", OnCapsuleBeginOverlap, OverlappedComp, OtherActor, OtherComp, OtherBodyIndex, bFromSweep, SweepResult);
			}

			FFortItemEntry* ItemEntry = FortInventory::FindItemEntryByDef(PC, Def);
			auto Count = ItemEntry ? ItemEntry->Count : 0;

			if (Def->IsStackable()) {
				if (Def->IsA(UFortAmmoItemDefinition::StaticClass()) || Def->IsA(UFortResourceItemDefinition::StaticClass()) || Def->IsA(UFortTrapItemDefinition::StaticClass())) {
					if (Count < FortInventory::GetMaxStack(Def)) {
						Pawn->ServerHandlePickup(Pickup, 0.30f, FVector(), true);
					}
				}
				else if (ItemEntry) {
					if (Count < FortInventory::GetMaxStack(Def)) {
						Pawn->ServerHandlePickup(Pickup, 0.30f, FVector(), true);
					}
				}
			}
		}

		return callOG(Pawn, "/Script/FortniteGame.FortPlayerPawn", OnCapsuleBeginOverlap, OverlappedComp, OtherActor, OtherComp, OtherBodyIndex, bFromSweep, SweepResult);
	}

	void ServerSendZiplineState(AFortPlayerPawn* This, FZiplinePawnState InZiplineState) {
		if (!This)
			return;

		Log("ServerSendZiplineState Called!");
		auto Zipline = This->GetActiveZipline();

		This->ZiplineState = InZiplineState;
		//OnRep_ZiplineState(This);

		if (InZiplineState.bJumped)
		{
			auto Velocity = This->CharacterMovement->Velocity;
			auto VelocityX = Velocity.X * -0.5;
			auto VelocityY = Velocity.Y * -0.5;
			This->LaunchCharacterJump({ VelocityX >= -750 ? min(VelocityX, 750) : -750, VelocityY >= -750 ? min(VelocityY, 750) : -750, 1200 }, false, false, true, true);
		}

		if (auto Ascender = Cast<AFortAscenderZipline>(Zipline))
		{
			if (Ascender->PawnUsingHandle.Get()) {
				Ascender->PawnUsingHandle = nullptr;
			}
			else {
				Ascender->PawnUsingHandle = This;
			}
			Ascender->PreviousPawnUsingHandle = This;
			Ascender->OnRep_PawnUsingHandle();
		}
	}

	void ServerMove(UObject* Context, FFrame& Stack)
	{
		FReplicatedPhysicsPawnState State;
		Stack.StepCompiledIn(&State);
		Stack.IncrementCode();
		auto Pawn = (AFortPhysicsPawn*)Context;

		if (UPrimitiveComponent* RootComponent = Cast<UPrimitiveComponent>(Pawn->RootComponent))
		{
			FRotator RealRotation = Rotator(State.Rotation);

			RealRotation.Yaw = FRotator::UnwindDegrees(RealRotation.Yaw);

			RealRotation.Pitch = 0;
			RealRotation.Roll = 0;

			RootComponent->K2_SetWorldLocationAndRotation(State.Translation, RealRotation, false, nullptr, true);
			RootComponent->SetPhysicsLinearVelocity(State.LinearVelocity, 0, FName(0));
			RootComponent->SetPhysicsAngularVelocityInDegrees(State.AngularVelocity, 0, FName(0));
		}
	}

	void Hook() {
		ExecHook("/Script/FortniteGame.FortPawn.MovingEmoteStopped", MovingEmoteStopped);

		HookVTable(APlayerPawn_Athena_C::GetDefaultObj(), 0x23C, ServerHandlePickupInfo, nullptr);

		//MH_CreateHook((LPVOID)(ImageBase + ), CompletePickupAnimation, (LPVOID*)&CompletePickupAnimationOG); // Need to find

		HookVTable(AFortPlayerPawnAthena::GetDefaultObj(), 0x13D, NetMulticast_Athena_BatchedDamageCues, (LPVOID*)&NetMulticast_Athena_BatchedDamageCuesOG);

		ExecHook("/Script/FortniteGame.FortPlayerPawn.OnCapsuleBeginOverlap", OnCapsuleBeginOverlap, OnCapsuleBeginOverlapOG);

		HookVTable(APlayerPawn_Athena_C::GetDefaultObj(), 0x24B, ServerSendZiplineState, nullptr);

		ExecHook("/Script/FortniteGame.FortPhysicsPawn.ServerMove", ServerMove);
		ExecHook("/Script/FortniteGame.FortPhysicsPawn.ServerMoveReliable", ServerMove);

		Log("Pawn Hooked!");
	}
}