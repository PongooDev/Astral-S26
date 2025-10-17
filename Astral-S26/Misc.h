#pragma once
#include "framework.h"

namespace Misc {
    void nullFunc() {}

    void SetGamePhase(UObject* WorldContextObject, EAthenaGamePhase GamePhase) // yes we need these dont touch 
    {
        auto GamePhaseLogic = UFortGameStateComponent_BattleRoyaleGamePhaseLogic::Get(WorldContextObject);
        auto OldGamePhase = GamePhaseLogic->GamePhase;
        GamePhaseLogic->GamePhase = GamePhase;
        GamePhaseLogic->OnRep_GamePhase(OldGamePhase);
    }

    void SetGamePhaseStep(UObject* WorldContextObject, EAthenaGamePhaseStep GamePhaseStep)
    {
        auto GamePhaseLogic = UFortGameStateComponent_BattleRoyaleGamePhaseLogic::Get(WorldContextObject);
        GamePhaseLogic->GamePhaseStep = GamePhaseStep;
        GamePhaseLogic->HandleGamePhaseStepChanged(GamePhaseStep);
    }

    int True() {
        return 1;
    }

    int False() {
        return 0;
    }

    uint32 CheckCheckpointHeartBeat() {
        return -1;
    }

    static inline void (*KickPlayerOG)(AGameSession*, AController*);
    static void KickPlayer(AGameSession*, AController*) {
        Log("KickPlayer Called!");
        return;
    }

    void (*DispatchRequestOG)(void* a1, void* MCPData, int a3);
    void DispatchRequest(void* a1, void* MCPData, int a3)
    {
        return DispatchRequestOG(a1, MCPData, 3);
    }

    void Hook() {
        //MH_CreateHook((LPVOID)(ImageBase + ), True, nullptr); // collectgarbage
        MH_CreateHook((LPVOID)(ImageBase + 0x339D85C), KickPlayer, (LPVOID*)&KickPlayerOG); // Kickplayer
        MH_CreateHook((LPVOID)(ImageBase + 0x1060B88), DispatchRequest, (LPVOID*)&DispatchRequestOG);

        MH_CreateHook((LPVOID)(ImageBase + 0x3E53000), CheckCheckpointHeartBeat, nullptr);

        HookVTable(AActor::GetDefaultObj(), 0x21, True, nullptr);
        HookVTable(AAthenaAIDirector::GetDefaultObj(), 0x21, True, nullptr);
        HookVTable(AAthenaNavMesh::GetDefaultObj(), 0x21, True, nullptr);

        MH_CreateHook((LPVOID)(ImageBase + 0x31E93FC), nullFunc, nullptr); // RequestExit
        MH_CreateHook((LPVOID)(ImageBase + 0x31E946C), nullFunc, nullptr); // RequestExitWithStatus
        MH_CreateHook((LPVOID)(ImageBase + 0x4AC53E4), nullFunc, nullptr); // RequestEngineExit

        MH_CreateHook((LPVOID)(ImageBase + 0x3819AB4), False, nullptr);
        MH_CreateHook((LPVOID)(ImageBase + 0x88DA9F0), False, nullptr);
        PatchMemory(0x4366E7C, 0x90);
        PatchMemory(0x1AD2068, 0xC3);
        PatchMemory(0x11782CC, 0xC3);

        Log("Misc Hooked!");
    }
}