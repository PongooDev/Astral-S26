#include "framework.h"
#include "Globals.h"

#include "Misc.h"

#include "GameMode.h"
#include "Controller.h"
#include "Pawn.h"
#include "Abilities.h"

#include "BuildingActor.h"
#include "BuildingContainer.h"

#include "FortRuntimeOptions.h"

#include "NetDriver.h"
#include "Net.h"

void InitConsole() {
    AllocConsole();
    FILE* fptr;
    freopen_s(&fptr, "CONOUT$", "w+", stdout);
    SetConsoleTitleA("Astral-S26 | Starting...");
    Log("Welcome to Astral-S26, Not for public distribution!");
}

void LoadWorld() {
    Log("Loading World!");
    UWorld::GetWorld()->OwningGameInstance->LocalPlayers.Remove(0);
    if (!Globals::bCreativeEnabled && !Globals::bSTWEnabled) {
        UKismetSystemLibrary::ExecuteConsoleCommand(UWorld::GetWorld(), L"open Asteria_Terrain", nullptr);
    }
    else if (Globals::bCreativeEnabled) {
        UKismetSystemLibrary::ExecuteConsoleCommand(UWorld::GetWorld(), L"open Creative_NoApollo_Terrain", nullptr);
    }
}

void Hook() {
    Misc::Hook();

    GameMode::Hook();
    Controller::Hook();
    Pawn::Hook();

    BuildingActor::Hook();
    BuildingContainer::Hook();

	FortRuntimeOptions::Hook();
    Abilities::Hook();
    NetDriver::Hook();
    Net::Hook();

    Sleep(1000);
    MH_EnableHook(MH_ALL_HOOKS);
}

static void WaitForLogin() {
    Log("Waiting for login!");

    FName Frontend = UKismetStringLibrary::Conv_StringToName(L"Frontend");
    FName MatchState = UKismetStringLibrary::Conv_StringToName(L"InProgress");

    while (true) {
        UWorld* CurrentWorld = ((UWorld*)UWorld::GetWorld());
        if (CurrentWorld) {
            if (CurrentWorld->Name == Frontend) {
                auto GameMode = (AGameMode*)CurrentWorld->AuthorityGameMode;
                if (GameMode->GetMatchState() == MatchState) {
                    break;
                }
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(1000 * 1));
    Log("Logged In!");
}

DWORD Main(LPVOID) {
    InitConsole();
    MH_Initialize();
    Log("MinHook Initialised!");

    WaitForLogin();

    if (Globals::bClient) {
        UObject* ConsoleObj = UGameplayStatics::SpawnObject(UConsole::StaticClass(), UEngine::GetEngine()->GameViewport);
        if (ConsoleObj) {
            UEngine::GetEngine()->GameViewport->ViewportConsole = (UConsole*)ConsoleObj;
            Log("Initialized Console!");
        }
        else {
            Log("Failed to Spawn Console!");
        }

        MH_CreateHook((LPVOID)(ImageBase + 0x88DA9F0), Misc::False, nullptr);
		MH_EnableHook(MH_ALL_HOOKS);

        if (Globals::bUseIris) {
            *(bool*)(InSDKUtils::GetImageBase() + 0xE981F30) = true;
            UKismetSystemLibrary::ExecuteConsoleCommand(UWorld::GetWorld(), L"net.Iris.UseIrisReplication 0", nullptr);
        }

        return 0;
    }

    UKismetSystemLibrary::ExecuteConsoleCommand(UWorld::GetWorld(), L"log LogFortUIDirector", nullptr);
    /*UKismetSystemLibrary::ExecuteConsoleCommand(UWorld::GetWorld(), L"log LogSpecialRelevancyHealthComponent", nullptr);
    UKismetSystemLibrary::ExecuteConsoleCommand(UWorld::GetWorld(), L"log LogNet", nullptr);
    UKismetSystemLibrary::ExecuteConsoleCommand(UWorld::GetWorld(), L"log LogNetTraffic", nullptr);
    UKismetSystemLibrary::ExecuteConsoleCommand(UWorld::GetWorld(), L"log LogNetDormancy", nullptr);
    UKismetSystemLibrary::ExecuteConsoleCommand(UWorld::GetWorld(), L"log LogPhysics", nullptr);*/

    Hook();

    *(bool*)(InSDKUtils::GetImageBase() + 0xE83E1B2) = false; //GIsClient
    *(bool*)(InSDKUtils::GetImageBase() + 0xE81611D) = true; //GIsServer

    if (Globals::bUseIris) {
        *(bool*)(InSDKUtils::GetImageBase() + 0xE981F30) = true;
        UKismetSystemLibrary::ExecuteConsoleCommand(UWorld::GetWorld(), L"net.Iris.UseIrisReplication 0", nullptr);
    }
    UKismetSystemLibrary::ExecuteConsoleCommand(UWorld::GetWorld(), L"net.allowencryption 0", nullptr);

    Sleep(1000);
    LoadWorld();

    return 0;
}

BOOL APIENTRY DllMain(HMODULE hModule,
    DWORD  ul_reason_for_call,
    LPVOID lpReserved
)
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
        CreateThread(0, 0, Main, 0, 0, 0);
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}