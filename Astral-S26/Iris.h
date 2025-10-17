#pragma once
#include "framework.h"
#include "Replication.h"

enum class EReplicationSystemSendPass : unsigned
{
	Invalid,

	// Sending data directly after PostDispatch, this is a partial update only, not updating scope and filtering and will only process RPC/Attachmeents
	PostTickDispatch,

	// Sending data part of TickFlush, this will do a full update and replicate data to all connections
	TickFlush,
};

struct FSendUpdateParams
{
	EReplicationSystemSendPass SendPass = EReplicationSystemSendPass::TickFlush;

	float DeltaSeconds = 0.f;
};

void ForceNetUpdateAndReplicate(AActor* Actor, bool bAlwaysRelevant = false, bool bReplicate = false) {
	if (!Actor) return;
	UNetDriver* NetDriver = UWorld::GetWorld()->NetDriver;
	if (!NetDriver) return;

	static FReplayHelper* ReplayHelper = new FReplayHelper();

	Actor->FlushNetDormancy();

	Actor->Role = ENetRole::ROLE_Authority;
	Actor->RemoteRole = ENetRole::ROLE_Authority;

	Actor->SetNetDormancy(ENetDormancy::DORM_Awake);
	Actor->SetReplicates(true);
	Actor->bAlwaysRelevant = bAlwaysRelevant;
	Actor->SetReplicateMovement(true);
	Actor->NetDormancy = ENetDormancy::DORM_Awake;
	Actor->NetPriority = 3.f;
	Actor->bNetUseOwnerRelevancy = false;
	Actor->bOnlyRelevantToOwner = false;
	Actor->bForceNetAddressable = true;
	Actor->InputPriority = 3.f;
	Actor->ForceNetUpdate();

	Actor->OnRep_AttachmentReplication();
	Actor->OnRep_Instigator();
	Actor->OnRep_Owner();
	Actor->OnRep_ReplicatedMovement();
	Actor->OnRep_ReplicateMovement();

	if (bReplicate) {
		if (Globals::bUseIris) {
			auto ReplicationSystem = *(UReplicationSystem**)(__int64(NetDriver) + 0x738);
			static void(*UpdateReplicationViews)(UNetDriver*) = decltype(UpdateReplicationViews)(ImageBase + 0x5DD1C2C);
			static void(*PreSendUpdate)(UReplicationSystem*, FSendUpdateParams&) = decltype(PreSendUpdate)(ImageBase + 0x3E9BF70);

			UpdateReplicationViews(NetDriver);

			FSendUpdateParams Params;
			Params.SendPass = EReplicationSystemSendPass::PostTickDispatch;
			PreSendUpdate(ReplicationSystem, Params);
		}
		else {
			for (UNetConnection* Connection : NetDriver->ClientConnections) {
				//ReplayHelper->DemoReplicateActor(Actor, Connection, true);
				DemoReplicateActor(NetDriver, Actor, Connection, true);
				if (Actor->Owner) {
					DemoReplicateActor(NetDriver, Actor->Owner, Connection, true);
				}
			}
		}
	}
}

namespace Iris {
	void SendClientMoveAdjustments(UNetDriver* Driver)
	{
		for (UNetConnection* Connection : Driver->ClientConnections)
		{
			if (Connection == nullptr || Connection->ViewTarget == nullptr) continue;

			if (APlayerController* PC = Connection->PlayerController) Replication::SendClientAdjustment(PC);

			for (UNetConnection* ChildConnection : Connection->Children)
			{
				if (ChildConnection == nullptr) continue;

				if (APlayerController* PC = ChildConnection->PlayerController) Replication::SendClientAdjustment(PC);
			}
		}
	}

	void ForceNearbyActors(AFortPlayerPawnAthena* Pawn, TArray<AActor*> Actors, float Radius = 3000.f) {
		if (!Pawn) return;

		for (AActor* Actor : Actors) {
			if (!Actor || Actor->IsA(AFortPlayerController::StaticClass()) || Actor->IsA(AFortPlayerPawn::StaticClass())) continue;

			float Dist = Actor->GetDistanceTo(Pawn);
			if (Dist <= Radius) {
				//Log("Forcing Actor: " + Actor->GetName() + " Dist: " + std::to_string(Dist));
				ForceNetUpdateAndReplicate(Actor, true, false);
			}
		}
	}

	void ServerReplicateActors(UNetDriver* Driver, float DeltaTime) {
		auto Controller = Driver->ClientConnections[0]->PlayerController;
		if (!Controller) return;

		TArray<AActor*> Actors = GetAllActorsOfClass<AActor>();
		for (UNetConnection* Connection : Driver->ClientConnections) {
			if (!Connection || !Connection->PlayerController || !Connection->PlayerController->Pawn) continue;

			ForceNearbyActors((AFortPlayerPawnAthena*)Connection->PlayerController->Pawn, Actors);
		}

		auto ReplicationSystem = *(UReplicationSystem**)(__int64(Driver) + 0x738);
		static void(*UpdateReplicationViews)(UNetDriver*) = decltype(UpdateReplicationViews)(ImageBase + 0x5DD1C2C);
		static void(*PreSendUpdate)(UReplicationSystem*, FSendUpdateParams&) = decltype(PreSendUpdate)(ImageBase + 0x3E9BF70);

		UpdateReplicationViews(Driver);
		SendClientMoveAdjustments(Driver);
		FSendUpdateParams Params;
		Params.DeltaSeconds = DeltaTime;
		Params.SendPass = EReplicationSystemSendPass::TickFlush;
		PreSendUpdate(ReplicationSystem, Params);
	}
}