
#pragma once
#include "framework.h"
namespace Abilities {
    struct TReferenceControllerBase {
        int32 SharedReferenceCount{ 1 };
        int32 WeakReferenceCount{ 1 };
    };

    template <class ObjectType>
    struct TSharedRef {
        ObjectType* Object;

        /** Interface to the reference counter for this object.  Note that the actual reference
            controller object is shared by all shared and weak pointers that refer to the object */
        TReferenceControllerBase* SharedReferenceCount;
    };


    struct FAbilityReplicatedData
    {
        /** Event has triggered */
        bool bTriggered;

        /** Optional Vector payload for event */
        FVector_NetQuantize100 VectorPayload;

        /** Delegate that will be called on replication */
        TMulticastInlineDelegate<void()> Delegate;
    };

    struct FAbilityReplicatedDataCache
    {
        /** What elements this activation is targeting */
        FGameplayAbilityTargetDataHandle TargetData;

        /** What tag to pass through when doing an application */
        FGameplayTag ApplicationTag;

        /** True if we've been positively confirmed our targeting, false if we don't know */
        bool bTargetConfirmed;

        /** True if we've been positively cancelled our targeting, false if we don't know */
        bool bTargetCancelled;

        /** Delegate to call whenever this is modified */
        TMulticastInlineDelegate<void(FGameplayAbilityTargetDataHandle&, FGameplayTag)> TargetSetDelegate;

        /** Delegate to call whenever this is confirmed (without target data) */
        TMulticastInlineDelegate<void()> TargetCancelledDelegate;

        /** Generic events that contain no payload data */
        FAbilityReplicatedData	GenericEvents[12];

        /** Prediction Key when this data was set */
        FPredictionKey PredictionKey;
    };

    struct FGameplayAbilityReplicatedDataContainer
    {
    public:
        typedef TPair<FGameplayAbilitySpecHandleAndPredictionKey, TSharedRef<FAbilityReplicatedDataCache>> FKeyDataPair;

        TArray<FKeyDataPair> InUseData;
        TArray<TSharedRef<FAbilityReplicatedDataCache>> FreeData;
    };

    void ConsumeAllReplicatedData(UFortAbilitySystemComponentAthena* AbilitySystemComponent, FGameplayAbilitySpecHandle AbilityHandle, FPredictionKey AbilityOriginalPredictionKey) {
        auto& AbilityTargetDataMap = *(FGameplayAbilityReplicatedDataContainer*)(__int64(AbilitySystemComponent) + offsetof(UAbilitySystemComponent, ActivatableAbilities) + sizeof(FGameplayAbilitySpecContainer));

        for (FGameplayAbilityReplicatedDataContainer::FKeyDataPair& Pair : AbilityTargetDataMap.InUseData)
            if (Pair.Key().AbilityHandle.Handle == AbilityHandle.Handle && Pair.Key().PredictionKeyAtCreation == AbilityOriginalPredictionKey.Current)
            {
                Pair.Value().Object = nullptr;
                Pair.Value().SharedReferenceCount->SharedReferenceCount = 1;
            }
    }



    void InternalServerTryActivateAbility(UFortAbilitySystemComponentAthena* AbilitySystemComponent, FGameplayAbilitySpecHandle Handle, bool InputPressed, FPredictionKey& PredictionKey, FGameplayEventData* TriggerEventData) {
        auto Spec = AbilitySystemComponent->ActivatableAbilities.Items.Search([&](FGameplayAbilitySpec& item) {
            return item.Handle.Handle == Handle.Handle;
            });

        if (!Spec)
            return AbilitySystemComponent->ClientActivateAbilityFailed(Handle, PredictionKey.Current);

        ConsumeAllReplicatedData(AbilitySystemComponent, Handle, PredictionKey);
        Spec->InputPressed = true;

        UGameplayAbility* InstancedAbility = nullptr;

        auto InternalTryActivateAbility = (bool (*)(UAbilitySystemComponent*, FGameplayAbilitySpecHandle, FPredictionKey, UGameplayAbility**, void*, const FGameplayEventData*)) (ImageBase + 0x68E7084);
        if (!InternalTryActivateAbility(AbilitySystemComponent, Handle, PredictionKey, &InstancedAbility, nullptr, TriggerEventData))
        {
            AbilitySystemComponent->ClientActivateAbilityFailed(Handle, PredictionKey.Current);
            Spec->InputPressed = false;
            AbilitySystemComponent->ActivatableAbilities.MarkItemDirty(*Spec);
        }
      
    }

    void GiveAbility(UAbilitySystemComponent* AbilitySystemComponent, TSubclassOf<UFortGameplayAbility> Ability)
    {
        if (!AbilitySystemComponent || !Ability)
            return;

        FGameplayAbilitySpec Spec{};

        ((void (*)(FGameplayAbilitySpec*, UGameplayAbility*, int, int, UObject*)) (ImageBase + 0x6919894))(&Spec, (UGameplayAbility*)Ability->DefaultObject, 1, -1, nullptr);
        ((FGameplayAbilitySpecHandle * (__fastcall*)(UAbilitySystemComponent*, FGameplayAbilitySpecHandle*, FGameplayAbilitySpec)) (ImageBase + 0x68E489C))(AbilitySystemComponent, &Spec.Handle, Spec);
    }

    void GiveAbilitySet(UAbilitySystemComponent* AbilitySystemComponent, UFortAbilitySet* Set)
    {
        if (Set)
        {
            for (auto& GameplayAbility : Set->GameplayAbilities)
                GiveAbility(AbilitySystemComponent, GameplayAbility);
            for (auto& GameplayEffect : Set->PassiveGameplayEffects)
                AbilitySystemComponent->BP_ApplyGameplayEffectToSelf(GameplayEffect.GameplayEffect.Get(), GameplayEffect.Level, AbilitySystemComponent->MakeEffectContext());
        }
    }


    void Hook() {
        HookVTable(UAbilitySystemComponent::GetDefaultObj(), 0x116, InternalServerTryActivateAbility, nullptr);
        HookVTable(UFortAbilitySystemComponent::GetDefaultObj(), 0x116, InternalServerTryActivateAbility, nullptr);
        HookVTable(UFortAbilitySystemComponentAthena::GetDefaultObj(), 0x116, InternalServerTryActivateAbility, nullptr);

        Log("Hooked Abilities!");
    }
}
