#pragma once
#include "framework.h"

namespace PossibleLoot {
    struct LootItemInfo {
        UFortItemDefinition* ItemDefinition;
        float Probability;
        int LoadedAmmo;
    };

    struct ResourceInfo {
        UFortItemDefinition* Definition;
        int Quantity;
        int LoadedAmmo = 1;
    };

    inline TArray<LootItemInfo> Weapons() {
        static TArray<LootItemInfo> Weapons;
        if (Weapons.Num() == 0) {
            {
                // Assault Rifles
                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/MusterCoreWeapons/Items/Weapons/MusterScopedAR/WID_Assault_MusterScoped_Athena_C.WID_Assault_MusterScoped_Athena_C"), 50, 25 });
                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/MusterCoreWeapons/Items/Weapons/MusterScopedAR/WID_Assault_MusterScoped_Athena_UC.WID_Assault_MusterScoped_Athena_UC"), 30, 25 });
                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/MusterCoreWeapons/Items/Weapons/MusterScopedAR/WID_Assault_MusterScoped_Athena_R.WID_Assault_MusterScoped_Athena_R"), 10, 25 });
                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/MusterCoreWeapons/Items/Weapons/MusterScopedAR/WID_Assault_MusterScoped_Athena_VR.WID_Assault_MusterScoped_Athena_VR"), 5, 25 });
                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/MusterCoreWeapons/Items/Weapons/MusterScopedAR/WID_Assault_MusterScoped_Athena_SR.WID_Assault_MusterScoped_Athena_SR"), 3, 25 });

                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/RadicalWeaponsGameplay/Weapons/RadicalCoreAR/WID_Assault_Radical_CoreAR_Athena_C.WID_Assault_Radical_CoreAR_Athena_C"), 50, 30 });
                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/RadicalWeaponsGameplay/Weapons/RadicalCoreAR/WID_Assault_Radical_CoreAR_Athena_UC.WID_Assault_Radical_CoreAR_Athena_UC"), 30, 30 });
                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/RadicalWeaponsGameplay/Weapons/RadicalCoreAR/WID_Assault_Radical_CoreAR_Athena_R.WID_Assault_Radical_CoreAR_Athena_R"), 10, 30 });
                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/RadicalWeaponsGameplay/Weapons/RadicalCoreAR/WID_Assault_Radical_CoreAR_Athena_VR.WID_Assault_Radical_CoreAR_Athena_VR"), 5, 30 });
                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/RadicalWeaponsGameplay/Weapons/RadicalCoreAR/WID_Assault_Radical_CoreAR_Athena_SR.WID_Assault_Radical_CoreAR_Athena_SR"), 3, 30 });
            }

            {
                // Shotguns
                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/RadicalWeaponsGameplay/Weapons/RadicalShotgunPump/WID_Shotgun_RadicalPump_Athena_C.WID_Shotgun_RadicalPump_Athena_C"), 50, 6 });
                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/RadicalWeaponsGameplay/Weapons/RadicalShotgunPump/WID_Shotgun_RadicalPump_Athena_UC.WID_Shotgun_RadicalPump_Athena_UC"), 30, 6 });
                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/RadicalWeaponsGameplay/Weapons/RadicalShotgunPump/WID_Shotgun_RadicalPump_Athena_R.WID_Shotgun_RadicalPump_Athena_R"), 10, 6 });
                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/RadicalWeaponsGameplay/Weapons/RadicalShotgunPump/WID_Shotgun_RadicalPump_Athena_VR.WID_Shotgun_RadicalPump_Athena_VR"), 5, 6 });
                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/RadicalWeaponsGameplay/Weapons/RadicalShotgunPump/WID_Shotgun_RadicalPump_Athena_SR.WID_Shotgun_RadicalPump_Athena_SR"), 3, 6 });

                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/Game/Athena/Items/Weapons/WID_Shotgun_Combat_Athena_C_Ore_T03.WID_Shotgun_Combat_Athena_C_Ore_T03"), 50, 8 });
                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/Game/Athena/Items/Weapons/WID_Shotgun_Combat_Athena_UC_Ore_T03.WID_Shotgun_Combat_Athena_UC_Ore_T03"), 30, 8 });
                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/Game/Athena/Items/Weapons/WID_Shotgun_Combat_Athena_R_Ore_T03.WID_Shotgun_Combat_Athena_R_Ore_T03"), 10, 8 });
                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/Game/Athena/Items/Weapons/WID_Shotgun_Combat_Athena_VR_Ore_T03.WID_Shotgun_Combat_Athena_VR_Ore_T03"), 5, 8 });
                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/Game/Athena/Items/Weapons/WID_Shotgun_Combat_Athena_SR_Ore_T03.WID_Shotgun_Combat_Athena_SR_Ore_T03"), 3, 8 });

                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/MusterCoreWeapons/Items/Weapons/MusterPumpShotgun/WID_Shotgun_MusterPump_Athena_C.WID_Shotgun_MusterPump_Athena_C"), 50, 8 });
                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/MusterCoreWeapons/Items/Weapons/MusterPumpShotgun/WID_Shotgun_MusterPump_Athena_UC.WID_Shotgun_MusterPump_Athena_UC"), 30, 8 });
                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/MusterCoreWeapons/Items/Weapons/MusterPumpShotgun/WID_Shotgun_MusterPump_Athena_R.WID_Shotgun_MusterPump_Athena_R"), 10, 8 });
                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/MusterCoreWeapons/Items/Weapons/MusterPumpShotgun/WID_Shotgun_MusterPump_Athena_VR.WID_Shotgun_MusterPump_Athena_VR"), 5, 8 });
                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/MusterCoreWeapons/Items/Weapons/MusterPumpShotgun/WID_Shotgun_MusterPump_Athena_SR.WID_Shotgun_MusterPump_Athena_SR"), 3, 8 });
            }

            {
                // SMGs
                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/FlipperGameplay/Items/Weapons/CoreSMG/WID_SMG_CoreSMG_Athena_C.WID_SMG_CoreSMG_Athena_C"), 50, 30 });
                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/FlipperGameplay/Items/Weapons/CoreSMG/WID_SMG_CoreSMG_Athena_UC.WID_SMG_CoreSMG_Athena_UC"), 30, 30 });
                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/FlipperGameplay/Items/Weapons/CoreSMG/WID_SMG_CoreSMG_Athena_R.WID_SMG_CoreSMG_Athena_R"), 10, 30 });
                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/FlipperGameplay/Items/Weapons/CoreSMG/WID_SMG_CoreSMG_Athena_VR.WID_SMG_CoreSMG_Athena_VR"), 5, 30 });
                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/FlipperGameplay/Items/Weapons/CoreSMG/WID_SMG_CoreSMG_Athena_SR.WID_SMG_CoreSMG_Athena_SR"), 3, 30 });

                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/MusterCoreWeapons/Items/Weapons/MusterQuickSMG/WID_SMG_MusterQuick_Athena_C.WID_SMG_MusterQuick_Athena_C"), 50, 20 });
                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/MusterCoreWeapons/Items/Weapons/MusterQuickSMG/WID_SMG_MusterQuick_Athena_UC.WID_SMG_MusterQuick_Athena_UC"), 30, 20 });
                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/MusterCoreWeapons/Items/Weapons/MusterQuickSMG/WID_SMG_MusterQuick_Athena_R.WID_SMG_MusterQuick_Athena_R"), 10, 20 });
                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/MusterCoreWeapons/Items/Weapons/MusterQuickSMG/WID_SMG_MusterQuick_Athena_VR.WID_SMG_MusterQuick_Athena_VR"), 5, 20 });
                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/MusterCoreWeapons/Items/Weapons/MusterQuickSMG/WID_SMG_MusterQuick_Athena_SR.WID_SMG_MusterQuick_Athena_SR"), 3, 20 });
            }

            {
                // Pistols
                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/Smartgun/Gameplay/StackingLockons/WID_Pistol_AutoAim.WID_Pistol_AutoAim"), 20, 8 });
            }

            {
                // Snipers
                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/CobraDMR/DMR/WID_DMR22_Athena_C.WID_DMR22_Athena_C"), 50, 20 });
                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/CobraDMR/DMR/WID_DMR22_Athena_UC.WID_DMR22_Athena_UC"), 30, 20 });
                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/CobraDMR/DMR/WID_DMR22_Athena_R.WID_DMR22_Athena_R"), 10, 20 });
                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/CobraDMR/DMR/WID_DMR22_Athena_VR.WID_DMR22_Athena_VR"), 5, 20 });
                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/CobraDMR/DMR/WID_DMR22_Athena_SR.WID_DMR22_Athena_SR"), 3, 20 });
            }

            {
                // Explosives
            }

            {
                // Melee
                Weapons.Add({ StaticLoadObject<UFortWeaponRangedItemDefinition>("/ShockwaveMace/Items/WID_Muster_ShockwaveMace.WID_Muster_ShockwaveMace"), 25, 1 });
            }
        }

        return Weapons;
    }

    inline TArray<ResourceInfo> Utility() {
        static TArray<ResourceInfo> Utility;
        if (Utility.Num() == 0) {
            ResourceInfo Bandage;
            Bandage.Definition = StaticLoadObject<UFortWeaponRangedItemDefinition>("/Game/Athena/Items/Consumables/Bandage/Athena_Bandage.Athena_Bandage");
            Bandage.Quantity = 5;
            Utility.Add(Bandage);

            ResourceInfo Medkit;
            Medkit.Definition = StaticLoadObject<UFortWeaponRangedItemDefinition>("/Game/Athena/Items/Consumables/Medkit/Athena_Medkit.Athena_Medkit");
            Medkit.Quantity = 1;
            Utility.Add(Medkit);

            ResourceInfo MiniShield;
            MiniShield.Definition = StaticLoadObject<UFortWeaponRangedItemDefinition>("/Game/Athena/Items/Consumables/ShieldSmall/Athena_ShieldSmall.Athena_ShieldSmall");
            MiniShield.Quantity = 3;
            Utility.Add(MiniShield);

            ResourceInfo BigShield;
            BigShield.Definition = StaticLoadObject<UFortWeaponRangedItemDefinition>("/Game/Athena/Items/Consumables/Shields/Athena_Shields.Athena_Shields");
            BigShield.Quantity = 1;
            Utility.Add(BigShield);

            ResourceInfo ChugSplash;
            ChugSplash.Definition = StaticLoadObject<UFortWeaponRangedItemDefinition>("/Game/Athena/Items/Consumables/ChillBronco/Athena_ChillBronco.Athena_ChillBronco");
            ChugSplash.Quantity = 2;
            Utility.Add(ChugSplash);

            ResourceInfo ShieldKeg;
            ShieldKeg.Definition = StaticLoadObject<UFortWeaponRangedItemDefinition>("/FlipperGameplay/Items/ShieldGenerator/WID_Athena_ShieldGenerator.WID_Athena_ShieldGenerator");
            ShieldKeg.Quantity = 1;
            Utility.Add(ShieldKeg);

            ResourceInfo ShockwaveGrenade;
            ShockwaveGrenade.Definition = StaticLoadObject<UFortWeaponRangedItemDefinition>("/Game/Athena/Items/Consumables/ShockwaveGrenade/Athena_ShockGrenade.Athena_ShockGrenade");
            ShockwaveGrenade.Quantity = 2;
            Utility.Add(ShockwaveGrenade);

            ResourceInfo Grenade;
            Grenade.Definition = StaticLoadObject<UFortWeaponRangedItemDefinition>("/Game/Athena/Items/Consumables/Grenade/Athena_Grenade.Athena_Grenade");
            Grenade.Quantity = 3;
            Utility.Add(Grenade);

            ResourceInfo MedMist;
            MedMist.Definition = StaticLoadObject<UFortWeaponRangedItemDefinition>("/FlipperGameplay/Items/HealSpray/WID_Athena_HealSpray.WID_Athena_HealSpray");
            MedMist.Quantity = 100;
            MedMist.LoadedAmmo = 150;
            Utility.Add(MedMist);

            /*ResourceInfo FireflyJar;
            FireflyJar.Definition = StaticLoadObject<UFortWeaponRangedItemDefinition>("/Game/Athena/Items/Consumables/MolotovCocktail/WID_Athena_Grenade_Molotov.WID_Athena_Grenade_Molotov");
            FireflyJar.Quantity = 2;
            Utility.Add(FireflyJar);*/
        }

        return Utility;
    }

    inline TArray<ResourceInfo> Environmental() {
        static TArray<ResourceInfo> Environmental;
        if (Environmental.Num() == 0) {
            ResourceInfo SmallFry;
            SmallFry.Definition = StaticLoadObject<UFortWeaponRangedItemDefinition>("/Game/Athena/Items/Consumables/Flopper/Small/WID_Athena_FlopperSmall.WID_Athena_FlopperSmall");
            SmallFry.Quantity = 1;
            Environmental.Add(SmallFry);

            ResourceInfo Flopper;
            Flopper.Definition = StaticLoadObject<UFortWeaponRangedItemDefinition>("/Game/Athena/Items/Consumables/Flopper/WID_Athena_Flopper.WID_Athena_Flopper");
            Flopper.Quantity = 1;
            Environmental.Add(Flopper);

            ResourceInfo ShieldFish;
            ShieldFish.Definition = StaticLoadObject<UFortWeaponRangedItemDefinition>("/Game/Athena/Items/Consumables/Flopper/ShieldFlopper/WID_Athena_Flopper_Shield.WID_Athena_Flopper_Shield");
            ShieldFish.Quantity = 1;
            Environmental.Add(ShieldFish);

            ResourceInfo ThermalFish;
            ThermalFish.Definition = StaticLoadObject<UFortWeaponRangedItemDefinition>("/Game/Athena/Items/Consumables/Flopper/Thermal/WID_Athena_Flopper_Thermal.WID_Athena_Flopper_Thermal");
            ThermalFish.Quantity = 1;
            Environmental.Add(ThermalFish);

            ResourceInfo MidasFish;
            MidasFish.Definition = StaticLoadObject<UFortWeaponRangedItemDefinition>("/Game/Athena/Items/Consumables/Flopper/MechanicFlopper/WID_Athena_MechanicFlopper.WID_Athena_MechanicFlopper");
            MidasFish.Quantity = 1;
            Environmental.Add(MidasFish);

            ResourceInfo RustyCan;
            RustyCan.Definition = StaticLoadObject<UFortWeaponRangedItemDefinition>("/Game/Athena/Items/Consumables/Bucket/WID_Athena_Bucket_Old.WID_Athena_Bucket_Old");
            RustyCan.Quantity = 1;
            Environmental.Add(RustyCan);
        }

        return Environmental;
    }

    inline TArray<ResourceInfo> Traps() {
        static TArray<ResourceInfo> Traps;
        if (Traps.Num() == 0) {
            ResourceInfo ArmouredWall;
            ArmouredWall.Definition = StaticLoadObject<UFortContextTrapItemDefinition>("/CorruptionItems/Gameplay/Items/ReinforcedTrap/TID_Context_Reinforced_Athena.TID_Context_Reinforced_Athena");
            ArmouredWall.Quantity = 5;
            Traps.Add(ArmouredWall);

            /*ResourceInfo LaunchPad;
            LaunchPad.Definition = StaticLoadObject<UFortTrapItemDefinition>("/Game/Athena/Items/Traps/TID_Floor_Player_Launch_Pad_Athena.TID_Floor_Player_Launch_Pad_Athena");
            LaunchPad.Quantity = 1;
            Traps.Add(LaunchPad);*/
        }

        return Traps;
    }

    inline TArray<ResourceInfo> Ammo() {
        TArray<ResourceInfo> Ammo;
        if (Ammo.Num() == 0) {
            ResourceInfo SniperAmmo;
            SniperAmmo.Definition = StaticLoadObject<UFortAmmoItemDefinition>("/Game/Athena/Items/Ammo/AthenaAmmoDataBulletsHeavy.AthenaAmmoDataBulletsHeavy");
            SniperAmmo.Quantity = 6;
            Ammo.Add(SniperAmmo);

            ResourceInfo SMGAmmo;
            SMGAmmo.Definition = StaticLoadObject<UFortAmmoItemDefinition>("/Game/Athena/Items/Ammo/AthenaAmmoDataBulletsLight.AthenaAmmoDataBulletsLight");
            SMGAmmo.Quantity = 18;
            Ammo.Add(SMGAmmo);

            ResourceInfo AssaultAmmo;
            AssaultAmmo.Definition = StaticLoadObject<UFortAmmoItemDefinition>("/Game/Athena/Items/Ammo/AthenaAmmoDataBulletsMedium.AthenaAmmoDataBulletsMedium");
            AssaultAmmo.Quantity = 10;
            Ammo.Add(AssaultAmmo);

            ResourceInfo ShotgunInfo;
            ShotgunInfo.Definition = StaticLoadObject<UFortAmmoItemDefinition>("/Game/Athena/Items/Ammo/AthenaAmmoDataShells.AthenaAmmoDataShells");
            ShotgunInfo.Quantity = 4;
            Ammo.Add(ShotgunInfo);

            /*ResourceInfo RocketInfo;
            RocketInfo.Definition = StaticLoadObject<UFortAmmoItemDefinition>("/Game/Athena/Items/Ammo/AmmoDataRockets.AmmoDataRockets");
            RocketInfo.Quantity = 2;
            Ammo.Add(RocketInfo);*/
        }

        return Ammo;
    }

    LootItemInfo GetRandomItemByProbability(const TArray<LootItemInfo>& Items)
    {
        float TotalWeight = 0.0f;
        for (auto& Item : Items)
            TotalWeight += Item.Probability;

        float Rand = RandomFloatRange(0.0f, TotalWeight);
        float Accumulated = 0.0f;

        for (auto& Item : Items)
        {
            Accumulated += Item.Probability;
            if (Rand <= Accumulated)
                return Item;
        }

        return LootItemInfo{};
    }

    FFortItemEntry GetRandomWeapon() {
        TArray<LootItemInfo> Items = Weapons();

        TArray<LootItemInfo> FilteredItems;
        for (auto& Item : Items) {
            if (!Item.ItemDefinition) continue;
            FilteredItems.Add(Item);
        }

        LootItemInfo PickedItem = GetRandomItemByProbability(FilteredItems);

        FFortItemEntry ItemEntry{};
        ItemEntry.ItemDefinition = PickedItem.ItemDefinition;
        ItemEntry.LoadedAmmo = PickedItem.LoadedAmmo;
        ItemEntry.Count = 1;

        return ItemEntry;
    }

    FFortItemEntry GetRandomUtility() {
        TArray<ResourceInfo> Items = Utility();

        ResourceInfo PickedItem = Items[rand() % Items.Num()];

        FFortItemEntry ItemEntry{};
        ItemEntry.ItemDefinition = PickedItem.Definition;
        ItemEntry.LoadedAmmo = PickedItem.LoadedAmmo;
        ItemEntry.Count = PickedItem.Quantity;

        return ItemEntry;
    }

    FFortItemEntry GetRandomEnvironmental() {
        TArray<ResourceInfo> Items = Environmental();

        ResourceInfo PickedItem = Items[rand() % Items.Num()];

        FFortItemEntry ItemEntry{};
        ItemEntry.ItemDefinition = PickedItem.Definition;
        ItemEntry.LoadedAmmo = PickedItem.LoadedAmmo;
        ItemEntry.Count = PickedItem.Quantity;

        return ItemEntry;
    }

    FFortItemEntry GetRandomTrap() {
        TArray<ResourceInfo> Items = Traps();

        ResourceInfo PickedItem = Items[rand() % Items.Num()];

        FFortItemEntry ItemEntry{};
        ItemEntry.ItemDefinition = PickedItem.Definition;
        ItemEntry.LoadedAmmo = PickedItem.LoadedAmmo;
        ItemEntry.Count = PickedItem.Quantity;

        return ItemEntry;
    }

    FFortItemEntry GetRandomAmmo() {
        TArray<ResourceInfo> AmmoItems = Ammo();
        ResourceInfo AmmoItem = AmmoItems[rand() % AmmoItems.Num()];

        FFortItemEntry ItemEntry{};
        ItemEntry.ItemDefinition = AmmoItem.Definition;
        ItemEntry.LoadedAmmo = 1;
        ItemEntry.Count = AmmoItem.Quantity;

        return ItemEntry;
    }

    int GetClipSize(UFortItemDefinition* ItemDef) {
        if (!ItemDef) return 1;

        if (auto RangedDef = Cast<UFortWeaponRangedItemDefinition>(ItemDef)) {
            auto DataTable = RangedDef->WeaponStatHandle.DataTable;
            auto RowName = RangedDef->WeaponStatHandle.RowName;

            if (DataTable && RowName.ComparisonIndex) {
                auto& RowMap = *(TMap<FName, FFortRangedWeaponStats*>*)(__int64(DataTable) + 0x30);

                for (auto& Pair : RowMap) {
                    FName CurrentRowName = Pair.Key();
                    FFortRangedWeaponStats* PackageData = Pair.Value();

                    if (CurrentRowName == RowName && PackageData) {
                        return PackageData->ClipSize;
                    }
                }
            }
        }

        return 0;
    }
}