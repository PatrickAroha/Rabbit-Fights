#include "GlobalTimerSubsystem.h"

#include "GlobalTimerManager.h"
#include "Engine/World.h"

// =====================================================
// WORLD BEGIN PLAY
// =====================================================

void UGlobalTimerSubsystem::OnWorldBeginPlay(
    UWorld& InWorld
)
{
    Super::OnWorldBeginPlay(InWorld);

    if (!InWorld.IsGameWorld())
    {
        return;
    }

    // Clients do not create the Manager.
    // They receive the server's Manager through replication.
    if (InWorld.GetNetMode() == NM_Client)
    {
        return;
    }

    if (IsValid(Manager.Get()))
    {
        return;
    }

    FActorSpawnParameters SpawnParams;

    SpawnParams.SpawnCollisionHandlingOverride =
        ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

    Manager =
        InWorld.SpawnActor<AGlobalTimerManager>(
            AGlobalTimerManager::StaticClass(),
            FVector::ZeroVector,
            FRotator::ZeroRotator,
            SpawnParams
        );
}

// =====================================================
// REGISTER MANAGER
// =====================================================

void UGlobalTimerSubsystem::RegisterManager(
    AGlobalTimerManager* NewManager
)
{
    if (IsValid(NewManager))
    {
        Manager = NewManager;
    }
}

// =====================================================
// GET MANAGER
// =====================================================

AGlobalTimerManager*
UGlobalTimerSubsystem::GetManager() const
{
    return IsValid(Manager.Get())
        ? Manager.Get()
        : nullptr;
}

// =====================================================
// FINISH EVENT
// =====================================================

void UGlobalTimerSubsystem::BroadcastTimerFinished(
    const FGameplayTag& Tag
)
{
    OnTimerFinished.Broadcast(Tag);
}

void UGlobalTimerSubsystem::BroadcastInstancedTimerFinished(
    const FGameplayTag& Tag,
    int32 InstanceId
)
{
    OnInstancedTimerFinished.Broadcast(Tag, InstanceId);
}
