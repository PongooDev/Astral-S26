#pragma once
#include "framework.h"
#include "Iris.h"
#include "FortInventory.h"

namespace BuildingActor {
	void (*OnDamageServerOG)(ABuildingActor* This, float Damage, FGameplayTagContainer& DamageTags, FVector& Momentum, FHitResult& HitInfo, AController* InstigatedBy, AActor* DamageCauser, FGameplayEffectContextHandle& EffectContext);
	void OnDamageServer(ABuildingActor* This, float Damage, FGameplayTagContainer& DamageTags, FVector& Momentum, FHitResult& HitInfo, AController* InstigatedBy, AActor* DamageCauser, FGameplayEffectContextHandle& EffectContext) {
		if (!This || !InstigatedBy) return;
		OnDamageServerOG(This, Damage, DamageTags, Momentum, HitInfo, InstigatedBy, DamageCauser, EffectContext);
		ForceNetUpdateAndReplicate(This, true, true);
		if (!InstigatedBy->IsA(AFortPlayerControllerAthena::StaticClass()) || !DamageCauser->IsA(AFortWeapon::StaticClass()) || !((AFortWeapon*)DamageCauser)->WeaponData->IsA(UFortWeaponMeleeItemDefinition::StaticClass()) || This->bPlayerPlaced) {
			return;
		}

		ABuildingSMActor* BuildingSMActor = (ABuildingSMActor*)This;
		AFortPlayerControllerAthena* PC = (AFortPlayerControllerAthena*)InstigatedBy;
		if (!PC->Pawn) {
			return;
		}
		AFortPlayerPawnAthena* Pawn = (AFortPlayerPawnAthena*)PC->Pawn;
		//ForceNetUpdateAndReplicate(Pawn, true, true);

		int MaterialCount = (Damage / (UKismetMathLibrary::GetDefaultObj()->RandomIntegerInRange(6, 12)));

		PC->ClientReportDamagedResourceBuilding(BuildingSMActor, BuildingSMActor->ResourceType, MaterialCount, BuildingSMActor->bDestroyed, (Damage == 100.f));

		UFortResourceItemDefinition* ResourceItemDefinition = UFortKismetLibrary::K2_GetResourceItemDefinition(BuildingSMActor->ResourceType);
		if (!ResourceItemDefinition) {
			return;
		}

		AFortPickup* Pickup = SpawnPickup(ResourceItemDefinition, MaterialCount, 0, PC->K2_GetActorLocation(), EFortPickupSourceTypeFlag::Player, EFortPickupSpawnSource::Unset, true, PC->MyFortPawn);
		Pawn->ServerHandlePickup(Pickup, 0.3f, FVector(), true);

		This->OnRep_AbilitySystemComponent();
		This->OnRep_bCollisionBlockedByPawns();
		This->OnRep_bDestroyed();
		This->OnRep_BuildingAttributeSet();
		This->OnRep_CurrentBuildingLevel();
		This->OnRep_CustomState();
		This->OnRep_InitialOverlappingVehicles();
		This->OnRep_InstantDeath();
		This->OnRep_Team();

		return;
	}

	void Hook() {
		MH_CreateHook((LPVOID)(ImageBase + 0x7C470BC), OnDamageServer, (LPVOID*)&OnDamageServerOG);

		Log("BuildingActor Hooked!");
	}
}