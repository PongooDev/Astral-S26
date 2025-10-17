#pragma once
#include "framework.h"
#include "Looting.h"
#include "Iris.h"

namespace BuildingContainer {
	bool SpawnLoot(ABuildingContainer* Container) {
		Log("SpawnLoot Called!");
		FName TierGroup = Container->SearchLootTierGroup;
		FVector Location = Container->K2_GetActorLocation() + (Container->GetActorForwardVector() * Container->LootSpawnLocation_Athena.X) + (Container->GetActorRightVector() * Container->LootSpawnLocation_Athena.Y) + (Container->GetActorUpVector() * Container->LootSpawnLocation_Athena.Z);
		EFortPickupSourceTypeFlag PickupSourceTypeFlags = EFortPickupSourceTypeFlag::Container;

		for (const auto& [OldTierGroup, RedirectedTierGroup] : ((AFortGameModeAthena*)UWorld::GetWorld()->AuthorityGameMode)->RedirectAthenaLootTierGroups)
		{
			if (OldTierGroup == Container->SearchLootTierGroup)
			{
				TierGroup = RedirectedTierGroup;
				break;
			}
		}

		if (TierGroup == ConvFName(L"Loot_AthenaFloorLoot") || TierGroup == ConvFName(L"Loot_AthenaFloorLoot_Warmup"))
		{
			PickupSourceTypeFlags = EFortPickupSourceTypeFlag::FloorLoot;
		}

		for (FFortItemEntry ItemEntry : Looting::PickLootDrops(TierGroup)) {
			AFortPickup* Pickup = SpawnPickup(ItemEntry, Location, PickupSourceTypeFlags);
			ForceNetUpdateAndReplicate(Pickup, true, true);
		}

		Container->bAlreadySearched = true;
		Container->OnRep_bAlreadySearched();
		Container->SearchBounceData.SearchAnimationCount++;
		Container->BounceContainer();

		ForceNetUpdateAndReplicate(Container, true, true);

		return true;
	}

	void Hook() {
		MH_CreateHook((LPVOID)(ImageBase + 0x7C4C0A4), SpawnLoot, nullptr);

		Log("BuildingContainer Hooked!");
	}
}