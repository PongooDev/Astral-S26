#pragma once
#include "framework.h"
#include "PossibleLoot.h"

namespace Looting {
    std::vector<FFortItemEntry> PickLootDrops(FName TierGroupName)
    {
        static auto Bars = StaticLoadObject<UFortItemDefinition>("/Game/Items/ResourcePickups/Athena_WadsItemData.Athena_WadsItemData");
        static auto Wood = StaticLoadObject<UFortItemDefinition>("/Game/Items/ResourcePickups/WoodItemData.WoodItemData");
        static auto Metal = StaticLoadObject<UFortItemDefinition>("/Game/Items/ResourcePickups/MetalItemData.MetalItemData");
        static auto Stone = StaticLoadObject<UFortItemDefinition>("/Game/Items/ResourcePickups/StoneItemData.StoneItemData");

        static UFortWeaponRangedItemDefinition* FishingRod = StaticLoadObject<UFortWeaponRangedItemDefinition>("/Game/Athena/Items/Consumables/FloppingRabbit/WID_Athena_FloppingRabbit.WID_Athena_FloppingRabbit");
        static UFortWeaponRangedItemDefinition* ProFishingRod = StaticLoadObject<UFortWeaponRangedItemDefinition>("/Game/Athena/Items/Consumables/FloppingRabbit/WID_Athena_FloppingRabbit_HighTier.WID_Athena_FloppingRabbit_HighTier");

        static UFortWeaponRangedItemDefinition* OffRoadTires = StaticLoadObject<UFortWeaponRangedItemDefinition>("/ValetMods/Mods/TiresOffRoad/Thrown/ID_ValetMod_Tires_OffRoad_Thrown.ID_ValetMod_Tires_OffRoad_Thrown");
        static UFortWeaponRangedItemDefinition* CowCatcher = StaticLoadObject<UFortWeaponRangedItemDefinition>("/CowCatcherMod/Mods/CowCatcher/ID_ValetMod_CowCatcher.ID_ValetMod_CowCatcher");

        std::vector<FFortItemEntry> LootDrops;
        if (TierGroupName.ToString().contains("Ammo")) {
            for (int i = 0; i < 2; i++) {
                LootDrops.push_back(PossibleLoot::GetRandomAmmo());
            }
        }
        else if (TierGroupName.ToString().contains("AthenaTreasure") || TierGroupName.ToString().contains("FactionChest")) {
            int TimesToLoop = 1;
            if (TierGroupName.ToString().contains("FactionChest")) {
                TimesToLoop = 2;
            }

            for (int i = 0; i < TimesToLoop; i++) {
                {
                    FFortItemEntry Weapon = PossibleLoot::GetRandomWeapon();

                    if (Weapon.ItemDefinition) {
                        LootDrops.push_back(Weapon);

                        if (Weapon.ItemDefinition->IsA(UFortWeaponRangedItemDefinition::StaticClass()) || ((UFortWeaponRangedItemDefinition*)Weapon.ItemDefinition)->GetAmmoWorldItemDefinition_BP()) {
                            UFortAmmoItemDefinition* Ammo = (UFortAmmoItemDefinition*)((UFortWeaponRangedItemDefinition*)Weapon.ItemDefinition)->GetAmmoWorldItemDefinition_BP();
                            if (Ammo) {
                                FFortItemEntry ItemEntry{};
                                ItemEntry.ItemDefinition = Ammo;
                                ItemEntry.LoadedAmmo = PossibleLoot::GetClipSize(ItemEntry.ItemDefinition);
                                ItemEntry.Count = Ammo->DropCount;

                                LootDrops.push_back(ItemEntry);
                            }
                        }
                    }
                }

                auto Loot = PossibleLoot::GetRandomUtility();
                LootDrops.push_back(Loot);

                UFortItemDefinition* Mats = (rand() % 40 > 20) ? ((rand() % 20 > 10) ? Wood : Stone) : Metal;

                FFortItemEntry ItemEntry{};
                ItemEntry.ItemDefinition = Mats;
                ItemEntry.LoadedAmmo = 0;
                ItemEntry.Count = 30;

                LootDrops.push_back(ItemEntry);

                if (Bars)
                {
                    FFortItemEntry ItemEntry{};
                    ItemEntry.ItemDefinition = Bars;
                    ItemEntry.LoadedAmmo = 0;
                    ItemEntry.Count = UKismetMathLibrary::GetDefaultObj()->RandomIntegerInRange(1, 30);

                    LootDrops.push_back(ItemEntry);
                }
            }
        }
        else if (TierGroupName.ToString().contains("RodBox")) {
            if (UKismetMathLibrary::RandomBool()) {
                FFortItemEntry ItemEntry{};
                ItemEntry.ItemDefinition = FishingRod;
                ItemEntry.LoadedAmmo = 0;
                ItemEntry.Count = 1;

                LootDrops.push_back(ItemEntry);
            }
            else {
                FFortItemEntry ItemEntry{};
                ItemEntry.ItemDefinition = ProFishingRod;
                ItemEntry.LoadedAmmo = 0;
                ItemEntry.Count = 1;

                LootDrops.push_back(ItemEntry);
            }
        }
        else if (TierGroupName.ToString().contains("CoolerBox")) {
            LootDrops.push_back(PossibleLoot::GetRandomEnvironmental());

            if (UKismetMathLibrary::RandomBool()) {
                FFortItemEntry ItemEntry{};
                ItemEntry.ItemDefinition = CowCatcher;
                ItemEntry.LoadedAmmo = 0;
                ItemEntry.Count = 1;

                LootDrops.push_back(ItemEntry);
            }
            else {
                FFortItemEntry ItemEntry{};
                ItemEntry.ItemDefinition = OffRoadTires;
                ItemEntry.LoadedAmmo = 0;
                ItemEntry.Count = 1;

                LootDrops.push_back(ItemEntry);
            }
        }
        else if (TierGroupName.ToString().contains("FoodBox_Produce")) {
            LootDrops.push_back(PossibleLoot::GetRandomEnvironmental());
        }
        else if (TierGroupName.ToString().contains("AthenaIceBox")) {
            LootDrops.push_back(PossibleLoot::GetRandomEnvironmental());
            LootDrops.push_back(PossibleLoot::GetRandomEnvironmental());
        }
        else if (TierGroupName.ToString().contains("AthenaWadStash")) {
            FFortItemEntry ItemEntry{};
            ItemEntry.ItemDefinition = Bars;
            ItemEntry.LoadedAmmo = 0;
            ItemEntry.Count = UKismetMathLibrary::GetDefaultObj()->RandomIntegerInRange(1, 120);

            LootDrops.push_back(ItemEntry);
        }
        else if (TierGroupName.ToString().contains("AoT_Chest")) {
            UFortWeaponRangedItemDefinition* ShockwaveHammer = StaticLoadObject<UFortWeaponRangedItemDefinition>("/ShockwaveMace/Items/WID_Muster_ShockwaveMace.WID_Muster_ShockwaveMace");
            FFortItemEntry ItemEntry{};
            ItemEntry.ItemDefinition = ShockwaveHammer;
            ItemEntry.LoadedAmmo = 1;
            ItemEntry.Count = 1;

            LootDrops.push_back(ItemEntry);
        }
        else if (TierGroupName.ToString().contains("Katana_Container")) {
            UFortWeaponMeleeItemDefinition* KineticBlade = StaticLoadObject<UFortWeaponMeleeItemDefinition>("/KatanaGameplay/Items/Katana/WID_Melee_Katana.WID_Melee_Katana");
            FFortItemEntry ItemEntry{};
            ItemEntry.ItemDefinition = KineticBlade;
            ItemEntry.LoadedAmmo = 3;
            ItemEntry.Count = 1;

            LootDrops.push_back(ItemEntry);
        }
        else if (TierGroupName.ToString().contains("FloorLoot") && !TierGroupName.ToString().contains("Warmup")) {
            float Chance = UKismetMathLibrary::RandomFloat();

            if (TierGroupName.ToString().contains("FloorLoot_Warmup")) //just incase
                return {};

            if (Chance <= 0.7f)
            {
                FFortItemEntry Weapon = PossibleLoot::GetRandomWeapon();
                LootDrops.push_back(Weapon);

                UFortAmmoItemDefinition* Ammo = (UFortAmmoItemDefinition*)((UFortWeaponRangedItemDefinition*)Weapon.ItemDefinition)->GetAmmoWorldItemDefinition_BP();
                if (Ammo) {
                    FFortItemEntry ItemEntry{};
                    ItemEntry.ItemDefinition = Ammo;
                    ItemEntry.LoadedAmmo = PossibleLoot::GetClipSize(ItemEntry.ItemDefinition);
                    ItemEntry.Count = Ammo->DropCount;

                    LootDrops.push_back(ItemEntry);
                }
            }
            else
            {
                float SubChance = UKismetMathLibrary::RandomFloat();
                if (SubChance <= 0.33f) {
                    LootDrops.push_back(PossibleLoot::GetRandomAmmo());
                }
                else {
                    float SubChance = UKismetMathLibrary::RandomFloat();
                    if (SubChance > 0.33f) {
                        LootDrops.push_back(PossibleLoot::GetRandomUtility());
                    }
                    else {
                        LootDrops.push_back(PossibleLoot::GetRandomTrap());
                    }
                }
            }
        }
        else if (TierGroupName.ToString().contains("FloorLoot_Warmup"))
        {
            float Chance = UKismetMathLibrary::RandomFloat();

            if (Chance <= 0.7f)
            {
                FFortItemEntry Weapon = PossibleLoot::GetRandomWeapon();
                LootDrops.push_back(Weapon);

                UFortAmmoItemDefinition* Ammo = (UFortAmmoItemDefinition*)((UFortWeaponRangedItemDefinition*)Weapon.ItemDefinition)->GetAmmoWorldItemDefinition_BP();
                if (Ammo) {
                    FFortItemEntry ItemEntry{};
                    ItemEntry.ItemDefinition = Ammo;
                    ItemEntry.LoadedAmmo = PossibleLoot::GetClipSize(ItemEntry.ItemDefinition);
                    ItemEntry.Count = Ammo->DropCount;

                    LootDrops.push_back(ItemEntry);
                }
            }
            else
            {
                LootDrops.push_back(PossibleLoot::GetRandomAmmo());
            }
        }
        else {
            Log("TierGroupName: " + TierGroupName.ToString());

            {
                FFortItemEntry ItemEntry{};
                ItemEntry.ItemDefinition = Bars;
                ItemEntry.LoadedAmmo = 0;
                ItemEntry.Count = UKismetMathLibrary::GetDefaultObj()->RandomIntegerInRange(1, 30);

                LootDrops.push_back(ItemEntry);
            }
        }

        return LootDrops;
    }

    void DestroyFloorLootSpawners()
    {
        auto Statics = (UGameplayStatics*)UGameplayStatics::StaticClass()->DefaultObject;

        TArray<AActor*> FloorLootSpawners;
        UClass* SpawnerClass = StaticLoadObject<UClass>("/Game/Athena/Environments/Blueprints/Tiered_Athena_FloorLoot_Warmup.Tiered_Athena_FloorLoot_Warmup_C");
        Statics->GetAllActorsOfClass(UWorld::GetWorld(), SpawnerClass, &FloorLootSpawners);

        for (size_t i = 0; i < FloorLootSpawners.Num(); i++)
        {
            FloorLootSpawners[i]->K2_DestroyActor();
        }

        FloorLootSpawners.Free();

        SpawnerClass = StaticLoadObject<UClass>("/Game/Athena/Environments/Blueprints/Tiered_Athena_FloorLoot_01.Tiered_Athena_FloorLoot_01_C");
        Statics->GetAllActorsOfClass(UWorld::GetWorld(), SpawnerClass, &FloorLootSpawners);

        for (size_t i = 0; i < FloorLootSpawners.Num(); i++)
        {
            FloorLootSpawners[i]->K2_DestroyActor();
        }

        FloorLootSpawners.Free();
    }
}