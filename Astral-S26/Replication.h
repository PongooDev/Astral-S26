#pragma once
#include "framework.h"
#include "Globals.h"

namespace Replication {
	struct FActorPriority
	{
		int32 Priority;
		FNetworkObjectInfo* ActorInfo;
		UActorChannel* Channel;

		FActorPriority()
			: Priority(0), ActorInfo(nullptr), Channel(nullptr) {
		}

		FActorPriority(UActorChannel* InChannel, FNetworkObjectInfo* InActorInfo)
			: Priority(0), ActorInfo(InActorInfo), Channel(InChannel) {
		}
	};

	#define CLOSEPROXIMITY					500.
	#define NEARSIGHTTHRESHOLD				2000.
	#define MEDSIGHTTHRESHOLD				3162.
	#define FARSIGHTTHRESHOLD				8000.
	#define CLOSEPROXIMITYSQUARED			(CLOSEPROXIMITY*CLOSEPROXIMITY)
	#define NEARSIGHTTHRESHOLDSQUARED		(NEARSIGHTTHRESHOLD*NEARSIGHTTHRESHOLD)
	#define MEDSIGHTTHRESHOLDSQUARED		(MEDSIGHTTHRESHOLD*MEDSIGHTTHRESHOLD)
	#define FARSIGHTTHRESHOLDSQUARED		(FARSIGHTTHRESHOLD*FARSIGHTTHRESHOLD)

	enum class EChannelCreateFlags : uint32_t
	{
		None = (1 << 0),
		OpenedLocally = (1 << 1)
	};

	/*AActor* GetViewTarget(APlayerController* Controller)
	{
		if (!Controller)
			return nullptr;

		static AActor* (*GetViewTargetOG)(APlayerController*) = decltype(GetViewTargetOG)(ImageBase + );

		return GetViewTargetOG(Controller);
	}*/

	int32 ServerReplicateActors_PrepConnections(UNetDriver* Driver, float DeltaTime)
	{
		if (!Driver) return 0;

		int32 NumClientsToTick = Driver->ClientConnections.Num();
		bool bFoundReadyConnection = false;

		for (UNetConnection* Conn : Driver->ClientConnections) {
			AActor* OwningActor = Conn->OwningActor;

			if (OwningActor && (Driver->ElapsedTime() - Conn->LastReceiveTime < 1.5f)) {
				bFoundReadyConnection = true;

				AActor* DesiredViewTarget = OwningActor;

				if (Conn->PlayerController) {
					if (AActor* ViewTarget = ((APlayerController*)Conn->PlayerController)->GetViewTarget()) {
						DesiredViewTarget = ViewTarget;
					}
				}

				Conn->ViewTarget = DesiredViewTarget;

				for (UNetConnection* Child : Conn->Children) {
					AActor* DesiredChildViewTarget = Child->OwningActor;

					if (Child->PlayerController) {
						if (AActor* ChildViewTarget = ((APlayerController*)Child->PlayerController)->GetViewTarget()) {
							DesiredChildViewTarget = ChildViewTarget;
						}
					}

					Child->ViewTarget = DesiredChildViewTarget;
				}
			}
			else {
				Conn->ViewTarget = nullptr;
				for (UNetConnection* Child : Conn->Children) {
					Child->ViewTarget = nullptr;
				}
			}
		}

		return bFoundReadyConnection ? NumClientsToTick : 0;
	}

	__forceinline float FRand()
	{
		/*random_device rd;
		mt19937 gen(rd());
		uniform_real_distribution<> dis(0, 1);
		float random_number = (float) dis(gen);

		return random_number;*/
		constexpr int32 RandMax = 0x00ffffff < RAND_MAX ? 0x00ffffff : RAND_MAX;
		return (rand() & RandMax) / (float)RandMax;
	}

	float fastLerp(float a, float b, float t)
	{
		//return (a * (1.f - t)) + (b * t);
		return a - (a + b) * t;
	}

	bool IsDormInitialStartupActor(AActor* Actor)
	{
		return Actor && (Actor->NetDormancy == ENetDormancy::DORM_Initial);
	}

	void RemoveNetworkActor(UNetDriver* Driver, AActor* Actor)
	{
		if (!Driver || !Actor)
			return;

		//void (*RemoveNetworkActorOG)(UNetDriver*, AActor*) = decltype(RemoveNetworkActorOG)(ImageBase + );

		RemoveNetworkActor(Driver, Actor);
	}

	bool IsNetReady(UNetConnection* Connection, bool bSaturate) {
		bool (*IsNetReady)(UNetConnection*, bool) = decltype(IsNetReady)(ImageBase + 0x5DA6EA8);
		return IsNetReady(Connection, bSaturate);

		return true;
	}

	bool ReplicateActorIfReady(UNetDriver* Driver, UNetConnection* Conn, UActorChannel* Channel, FNetworkObjectInfo* ActorInfo) {
		if (!Channel || !ReplicateActor)
			return false;

		bool bReplicated = ReplicateActor(Channel);
		if (bReplicated) {
			ActorInfo->LastNetReplicateTime = UGameplayStatics::GetTimeSeconds(UWorld::GetWorld());
			return true;
		}
		return false;
	}

	UActorChannel* FindChannel(AActor* Actor, UNetConnection* Connection) {
		for (UChannel* Chan : Connection->OpenChannels) {
			if (!Chan || !Chan->IsA(UActorChannel::StaticClass()) || ((UActorChannel*)Chan)->Actor != Actor)
				continue;

			UActorChannel* ActorChan = (UActorChannel*)Chan;
			if (ActorChan->Actor == Actor)
				return ActorChan;
		}
		return nullptr;
	}

	UActorChannel* CreateActorChannel(UNetConnection* Conn, AActor* Actor) {
		using CreateChannelByNameFn = UChannel * (*)(UNetConnection*, FName*, EChannelCreateFlags, int32_t);
		using SetChannelActorFn = int64(*)(UActorChannel*, AActor*, int);

		static CreateChannelByNameFn CreateChannelByName = (CreateChannelByNameFn)(ImageBase + 0xD5B7DC);
		static SetChannelActorFn SetChannelActor = (SetChannelActorFn)(ImageBase + 0x19DF4C0);

		static auto ActorFName = (FName*)(ImageBase + 0xEAEBC18);
		UActorChannel* Channel = (UActorChannel*)CreateChannelByName(Conn, ActorFName, EChannelCreateFlags::OpenedLocally, -1);
		if (Channel) {
			SetChannelActor(Channel, Actor, 0);
			return Channel;
		}
		return nullptr;
	}

	void ServerReplicateActors_BuildConsiderList(TArray<FNetworkObjectInfo*>& OutConsiderList, UNetDriver* Driver, const float ServerTickTime) {
		if (!Driver) {
			return;
		}
		//Log("ServerReplicateActors_BuildConsiderList, Building ConsiderList at WorldTime : " + std::to_string(UGameplayStatics::GetTimeSeconds(UWorld::GetWorld())) + " ServerTickTime : " + std::to_string(ServerTickTime));

		if (!&OutConsiderList) {
			Log("NetworkObjectList is null!");
			return;
		}

		int32 NumInitiallyDormant = 0;

		TArray<AActor*> ActorsToRemove;

		FNetworkObjectList NetworkObjectList = Driver->NetworkObjectList();
		if (NetworkObjectList.ActiveNetworkObjects.Num() == 0) {
			return;
		}

		for (const TSharedPtr<FNetworkObjectInfo>& ObjectInfo : NetworkObjectList.ActiveNetworkObjects)
		{
			FNetworkObjectInfo* ActorInfo = ObjectInfo.Get();
			if (!ActorInfo) {
				continue;
			}

			if (!ActorInfo->bPendingNetUpdate && UGameplayStatics::GetTimeSeconds(UWorld::GetWorld()) <= ActorInfo->NextUpdateTime)
			{
				continue;
			}

			AActor* Actor = ActorInfo->Actor;
			if (!Actor) {
				continue;
			}

			/*if (Actor->IsA(AFortPickupAthena::StaticClass())) {
				continue;
			}*/

			if (Actor->bActorIsBeingDestroyed)
			{
				//Log("Actor " + Actor->GetName() + " was found in the NetworkObjectList, but is PendingKillPending");
				ActorsToRemove.Add(Actor);
				continue;
			}

			if (Actor->RemoteRole == ENetRole::ROLE_None)
			{
				ActorsToRemove.Add(Actor);
				continue;
			}

			if (Actor->NetDriverName != Driver->NetDriverName)
			{
				//Log("Actor " + Actor->GetName() + " in wrong network actors list! (Has net driver '" + Actor->NetDriverName.ToString() + "', expected '" + Driver->NetDriverName.ToString() + "')");
				continue;
			}

			if (IsDormInitialStartupActor(Actor) || Actor->NetDormancy == ENetDormancy::DORM_Initial)
			{
				NumInitiallyDormant++;
				ActorsToRemove.Add(Actor);
				continue;
			}

			if (ActorInfo->LastNetReplicateTime == 0)
			{
				ActorInfo->LastNetReplicateTime = UGameplayStatics::GetTimeSeconds(UWorld::GetWorld());
				ActorInfo->OptimalNetUpdateDelta = 1.0f / Actor->NetUpdateFrequency;
			}

			const float ScaleDownStartTime = 2.0f;
			const float ScaleDownTimeRange = 5.0f;

			const float LastReplicateDelta = UGameplayStatics::GetTimeSeconds(UWorld::GetWorld()) - ActorInfo->LastNetReplicateTime;

			if (LastReplicateDelta > ScaleDownStartTime)
			{
				if (Actor->MinNetUpdateFrequency == 0.0f)
				{
					Actor->MinNetUpdateFrequency = 2.0f;
				}

				const float MinOptimalDelta = 1.0f / Actor->NetUpdateFrequency;
				const float MaxOptimalDelta = UKismetMathLibrary::GetDefaultObj()->max_0(1.0f / Actor->NetUpdateFrequency, MinOptimalDelta);

				const float Alpha = UKismetMathLibrary::GetDefaultObj()->clamp((LastReplicateDelta - ScaleDownStartTime) / ScaleDownTimeRange, 0.0f, 1.0f);
				ActorInfo->OptimalNetUpdateDelta = UKismetMathLibrary::GetDefaultObj()->Lerp(MinOptimalDelta, MaxOptimalDelta, Alpha);
			}

			if (!ActorInfo->bPendingNetUpdate)
			{
				//Log("actor " + Actor->GetName() + " requesting new net update, time: " + std::to_string(UGameplayStatics::GetTimeSeconds(UWorld::GetWorld())));

				const float NextUpdateDelta = ActorInfo->OptimalNetUpdateDelta;

				float RandDelay = UKismetMathLibrary::RandomFloatInRange(0.f, 0.1f);

				ActorInfo->NextUpdateTime = UGameplayStatics::GetTimeSeconds(UWorld::GetWorld()) + RandDelay + NextUpdateDelta;

				ActorInfo->LastNetUpdateTimeStamp = (float)Driver->ElapsedTime();
			}

			ActorInfo->bPendingNetUpdate = false;

			OutConsiderList.Add(ActorInfo);

			static void (*CallPreReplication)(AActor*, UNetDriver * NetDriver) = decltype(CallPreReplication)(ImageBase + 0x5A0D324);
			CallPreReplication(Actor, Driver);
		}

		/*for (AActor* Actor : ActorsToRemove)
		{
			RemoveNetworkActor(Driver, Actor);
		}*/

		ActorsToRemove.Free();
	}

	__forceinline bool IsActorRelevantToConnection(const AActor* Actor, const TArray<FNetViewer>& ConnectionViewers)
	{
		bool (*IsNetRelevantFor)(const AActor*, const AActor*, const AActor*, const FVector&) = decltype(IsNetRelevantFor)(((void**)AActor::GetDefaultObj())[0x9E]);

		for (auto& Viewer : ConnectionViewers)
		{
			if (IsNetRelevantFor(Actor, Viewer.InViewer, Viewer.ViewTarget, Viewer.ViewLocation))
			{
				return true;
			}
		}

		return false;
		//return true;
	}

	__forceinline FNetViewer ConstructNetViewer(UNetConnection* NetConnection)
	{
		FNetViewer newViewer{};
		newViewer.Connection = NetConnection;
		newViewer.InViewer = NetConnection->PlayerController ? (AActor*)NetConnection->PlayerController : NetConnection->OwningActor;
		newViewer.ViewTarget = NetConnection->ViewTarget;

		APlayerController* ViewingController = (APlayerController*)NetConnection->PlayerController;

		newViewer.ViewLocation = newViewer.ViewTarget->K2_GetActorLocation();

		if (ViewingController)
		{
			FRotator ViewRotation = ViewingController->ControlRotation;
			constexpr auto radian = 0.017453292519943295;
			double cosPitch = cos(ViewRotation.Pitch * radian), sinPitch = sin(ViewRotation.Pitch * radian), cosYaw = cos(ViewRotation.Yaw * radian), sinYaw = sin(ViewRotation.Yaw * radian);
			newViewer.ViewDir = FVector(cosPitch * cosYaw, cosPitch * sinYaw, sinPitch);
		}

		return newViewer;
	}

	__forceinline bool ShouldActorGoDormant(AActor* Actor, const TArray<FNetViewer>& ConnectionViewers, UActorChannel* Channel, const float Time, const bool bLowNetBandwidth)
	{
		if (Actor->NetDormancy <= ENetDormancy::DORM_Awake || !Channel)
		{
			// Either shouldn't go dormant, or is already dormant
			return false;
		}

		if (Actor->NetDormancy == ENetDormancy::DORM_DormantPartial)
		{
			for (int32 viewerIdx = 0; viewerIdx < ConnectionViewers.Num(); viewerIdx++)
			{
				//if (!GetNetDormancy(Actor, ConnectionViewers[viewerIdx].ViewLocation, ConnectionViewers[viewerIdx].ViewDir, ConnectionViewers[viewerIdx].InViewer, ConnectionViewers[viewerIdx].ViewTarget, Channel, Time, bLowNetBandwidth))
				{
					return false;
				}
			}
		}

		return true;
	}

	__forceinline void SendClientAdjustment(APlayerController* PlayerController)
	{
		void (*SendClientAdjustmentOG)(INetworkPredictionInterface*) = decltype(SendClientAdjustmentOG)(ImageBase + 0x5B2E11C);

		auto Pawn = (ACharacter*)PlayerController->Pawn;

		if (!Pawn || Pawn->RemoteRole != ENetRole::ROLE_AutonomousProxy)
		{
			return;
		}

		auto Interface = GetInterface<INetworkPredictionInterface>(Pawn->CharacterMovement);

		if (Interface)
		{
			SendClientAdjustmentOG(Interface);
		}
	}

	__forceinline bool IsNetReady(UChannel* Channel, bool bSaturate) {
		return IsNetReady(Channel->Connection, bSaturate);
	}

	bool IsConnectionInDormantSet(const TSet<TWeakObjectPtr<UNetConnection>>& Set, UNetConnection* Conn)
	{
		for (const auto& WeakConn : Set)
		{
			if (WeakConn.Get() == Conn)
				return true;
		}
		return false;
	}

	int32 ServerReplicateActors_PrioritizeActors(
		UNetDriver* Driver,
		UNetConnection* Connection,
		const TArray<FNetViewer>& ConnectionViewers,
		const TArray<FNetworkObjectInfo*>& ConsiderList,
		const bool bCPUSaturated,
		FActorPriority*& OutPriorityList,
		FActorPriority**& OutPriorityActors)
	{
		Driver->NetTag()++;

		for (int32 j = 0; j < Connection->SentTemporaries.Num(); j++)
		{
			Connection->SentTemporaries[j]->NetTag = Driver->NetTag();
		}

		int32 FinalSortedCount = 0;
		int32 DeletedCount = 0;

		const int32 MaxSortedActors = ConsiderList.Num();

		if (MaxSortedActors > 0)
		{
			OutPriorityList = new FActorPriority[MaxSortedActors];
			OutPriorityActors = new FActorPriority * [MaxSortedActors];

			bool bLowNetBandwidth = false;

			for (FNetworkObjectInfo* ActorInfo : ConsiderList)
			{
				AActor* Actor = ActorInfo->Actor;
				if (!Actor) continue;

				UActorChannel* Channel = FindChannel(Actor, Connection);

				if (!Channel && !IsActorRelevantToConnection(Actor, ConnectionViewers))
					continue;

				if (Actor->NetTag == Driver->NetTag())
					continue;

				Actor->NetTag = Driver->NetTag();

				FVector ViewLocation = ConnectionViewers[0].ViewLocation;
				float DistanceSquared = (Actor->K2_GetActorLocation() - ViewLocation).SizeSquared();

				int32 Priority = static_cast<int32>(UKismetMathLibrary::GetDefaultObj()->clamp(1000000.0f - DistanceSquared, 0.0f, 1000000.0f));

				OutPriorityList[FinalSortedCount] = FActorPriority(Channel, ActorInfo);
				OutPriorityList[FinalSortedCount].Priority = Priority;
				OutPriorityActors[FinalSortedCount] = &OutPriorityList[FinalSortedCount];
				FinalSortedCount++;
			}

			std::sort(OutPriorityActors, OutPriorityActors + FinalSortedCount, [](FActorPriority* A, FActorPriority* B)
				{
					return A->Priority > B->Priority;
				});
		}

		return FinalSortedCount;
	}

	int32 ServerReplicateActors_ProcessPrioritizedActorsRange(
		UNetDriver* Driver,
		UNetConnection* Connection,
		const TArray<FNetViewer>& ConnectionViewers,
		FActorPriority** PriorityActors,
		int32 StartIndex,
		int32 Count,
		int32& OutUpdated,
		bool bIgnoreSaturation)
	{
		int32 FinalRelevantCount = 0;

		for (int32 j = StartIndex; j < (StartIndex + Count); j++)
		{
			FNetworkObjectInfo* ActorInfo = PriorityActors[j]->ActorInfo;
			if (!ActorInfo || !ActorInfo->Actor) continue;

			AActor* Actor = ActorInfo->Actor;
			UActorChannel* Channel = FindChannel(Actor, Connection);

			if (!Channel && IsNetReady(Connection, false)) {
				Channel = CreateActorChannel(Connection, Actor);
			}

			if (Channel && ReplicateActorIfReady(Driver, Connection, Channel, ActorInfo)) {
				OutUpdated++;
				FinalRelevantCount++;
			}
		}

		return FinalRelevantCount;
	}

	void ServerReplicateActors_MarkRelevantActors(
		UNetConnection* Connection,
		const TArray<FNetViewer>& ConnectionViewers,
		int32 StartActorIndex, int32 EndActorIndex,
		FActorPriority** PriorityActors)
	{
		for (int32 k = StartActorIndex; k < EndActorIndex; k++)
		{
			if (!PriorityActors[k]->ActorInfo)
			{
				continue;
			}

			AActor* Actor = PriorityActors[k]->ActorInfo->Actor;

			UActorChannel* Channel = PriorityActors[k]->Channel;

			if (Channel != NULL)
			{
				PriorityActors[k]->ActorInfo->bPendingNetUpdate = true;
			}
			else if (IsActorRelevantToConnection(Actor, ConnectionViewers))
			{
				PriorityActors[k]->ActorInfo->bPendingNetUpdate = true;
			}
		}
	}

	int32 ServerReplicateActors(UNetDriver* Driver, float DeltaTime) {
		if (!Driver || !Driver->World) {
			if (!Driver) {
				Log("NetDriver does not exist!");
			}
			else {
				Log("NetDriver World does not exist!");
			}
			return 0;
		}

		if (Driver->ClientConnections.Num() == 0)
		{
			return 0;
		}

		static FReplayHelper* ReplayHelper = new FReplayHelper();

		Driver->ReplicationFrame()++;

		int32 Updated = 0;

		const int32 NumClientsToTick = ServerReplicateActors_PrepConnections(Driver, DeltaTime);
		if (NumClientsToTick == 0) return 0;

		AWorldSettings* WorldSettings = Driver->World->K2_GetWorldSettings();

		bool bCPUSaturated = false;
		float ServerTickTime = Globals::MaxTickRate;
		ServerTickTime = 1.f / ServerTickTime;

		TArray<FNetworkObjectInfo*> ConsiderList;
		//ConsiderList.ResizeTo(Driver->NetworkObjectList().ActiveNetworkObjects.Num());

		ServerReplicateActors_BuildConsiderList(ConsiderList, Driver, ServerTickTime);

		for (UNetConnection* Conn : Driver->ClientConnections) {
			if (!Conn || !Conn->ViewTarget) continue;

			if (Conn->PlayerController)
				SendClientAdjustment((APlayerController*)Conn->PlayerController);
			for (auto& Child : Conn->Children)
				if (Child && Child->PlayerController)
					SendClientAdjustment((APlayerController*)Child->PlayerController);

			TArray<FNetViewer> Viewers = WorldSettings->ReplicationViewers;

			Viewers.Add(ConstructNetViewer(Conn));
			for (auto& Child : Conn->Children)
				if (Child->ViewTarget)
					Viewers.Add(ConstructNetViewer(Child));

			if (!Globals::bUseIris) {
				for (FNetworkObjectInfo* ActorInfo : ConsiderList) {
					if (!ActorInfo || !ActorInfo->Actor) continue;
					AActor* Actor = ActorInfo->Actor;
					if (Actor->bActorIsBeingDestroyed) {
						continue;
					}

					if (IsConnectionInDormantSet(ActorInfo->DormantConnections, Conn))
						continue;

					if (/*ReplayHelper->DemoReplicateActor(Actor, Conn, true)*/ DemoReplicateActor(Driver, Actor, Conn, false)) {
						Updated++;
						Log("Actor: " + Actor->GetName());
					}
					else {
						Actor->ForceNetUpdate();
					}
					continue;

					UActorChannel* Channel = FindChannel(Actor, Conn);
					if (!Channel && IsNetReady(Conn, false)) {
						Channel = CreateActorChannel(Conn, Actor);
					}

					if (Channel) {
						if (ReplicateActor(Channel)) {
							Updated++;
							Log("Actor: " + Actor->GetName());
						}
						else {
							Actor->ForceNetUpdate();
						}
					}
				}
			}

			Conn->LastProcessedFrame() = Driver->ReplicationFrame();

			/*if (GetPendingCloseDueToReplicationFailure(Conn)) {
				//void (*CloseConnection)(UNetConnection*) = decltype(CloseConnection)(ImageBase + 0x3EDB74C);
				CloseConnection(Conn);
			}*/
		}

		ConsiderList.Free();

		return Updated;
	}
}