#include "GlobalTimerManager.h"

#include "GlobalTimerSubsystem.h"

#include "Engine/World.h"
#include "GameFramework/GameStateBase.h"
#include "Net/UnrealNetwork.h"

// =====================================================
// CONSTRUCTOR
// =====================================================

AGlobalTimerManager::AGlobalTimerManager()
{
    PrimaryActorTick.bCanEverTick = false;

    bReplicates = true;
    bAlwaysRelevant = true;

    SetReplicateMovement(false);
}

// =====================================================
// BEGIN PLAY
// =====================================================

void AGlobalTimerManager::BeginPlay()
{
    Super::BeginPlay();

    if (UWorld* World = GetWorld())
    {
        if (UGlobalTimerSubsystem* Subsystem =
            World->GetSubsystem<UGlobalTimerSubsystem>())
        {
            Subsystem->RegisterManager(this);
        }
    }
}

// =====================================================
// REPLICATION
// =====================================================

void AGlobalTimerManager::GetLifetimeReplicatedProps(
    TArray<FLifetimeProperty>& OutLifetimeProps
) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(
        AGlobalTimerManager,
        Timers
    );
}

// =====================================================
// FIND TIMER
// =====================================================

FGlobalTimerData* AGlobalTimerManager::FindTimer(
    const FGameplayTag& Tag,
    int32 InstanceId
)
{
    return Timers.FindByPredicate(
        [&Tag, InstanceId](const FGlobalTimerData& Timer)
        {
            return Timer.Tag == Tag && Timer.InstanceId == InstanceId;
        }
    );
}

const FGlobalTimerData* AGlobalTimerManager::FindTimer(
    const FGameplayTag& Tag,
    int32 InstanceId
) const
{
    return Timers.FindByPredicate(
        [&Tag, InstanceId](const FGlobalTimerData& Timer)
        {
            return Timer.Tag == Tag && Timer.InstanceId == InstanceId;
        }
    );
}

// =====================================================
// SERVER TIME
// =====================================================

double AGlobalTimerManager::GetServerTime() const
{
    const UWorld* World = GetWorld();

    if (!World)
    {
        return 0.0;
    }

    if (const AGameStateBase* GameState =
        World->GetGameState())
    {
        return GameState->GetServerWorldTimeSeconds();
    }

    return World->GetTimeSeconds();
}

// =====================================================
// ELAPSED CALCULATION
// =====================================================

float AGlobalTimerManager::CalculateElapsed(
    const FGlobalTimerData& Timer
) const
{
    const double TotalElapsed = Timer.bPaused
        ? static_cast<double>(Timer.ElapsedBeforePause)
        : Timer.ElapsedBeforePause + GetServerTime() - Timer.StartServerTime;

    const float Elapsed = FMath::Max(static_cast<float>(TotalElapsed), 0.0f);

    return Timer.bInfinite
        ? Elapsed
        : FMath::Min(Elapsed, Timer.Duration);
}

// =====================================================
// SCHEDULE FINISH
// =====================================================

void AGlobalTimerManager::ScheduleFinish(
    const FGameplayTag& Tag,
    int32 InstanceId
)
{
    if (!HasAuthority())
    {
        return;
    }

    // Never allow two finish callbacks for the same timer key.
    ClearFinishHandle(Tag, InstanceId);

    const FGlobalTimerData* Timer =
        FindTimer(Tag, InstanceId);

    if (!Timer || Timer->bPaused || Timer->bInfinite)
    {
        return;
    }

    const float Remaining =
        GetRemainingTime(Tag, InstanceId);

    if (Remaining <= 0.0f)
    {
        HandleTimerFinished(Tag, InstanceId);
        return;
    }

    FTimerHandle& Handle =
        FinishHandles.FindOrAdd(FGlobalTimerKey{Tag, InstanceId});

    FTimerDelegate FinishDelegate;

    FinishDelegate.BindUObject(
        this,
        &AGlobalTimerManager::HandleTimerFinished,
        Tag,
        InstanceId
    );

    GetWorldTimerManager().SetTimer(
        Handle,
        FinishDelegate,
        Remaining,
        false
    );
}

// =====================================================
// CLEAR FINISH HANDLE
// =====================================================

void AGlobalTimerManager::ClearFinishHandle(
    const FGameplayTag& Tag,
    int32 InstanceId
)
{
    FTimerHandle* Handle =
        FinishHandles.Find(FGlobalTimerKey{Tag, InstanceId});

    if (!Handle)
    {
        return;
    }

    GetWorldTimerManager().ClearTimer(
        *Handle
    );

    FinishHandles.Remove(FGlobalTimerKey{Tag, InstanceId});
}

// =====================================================
// TIMER FINISHED
// =====================================================

void AGlobalTimerManager::HandleTimerFinished(
    FGameplayTag Tag,
    int32 InstanceId
)
{
    if (!HasAuthority())
    {
        return;
    }

    const FGlobalTimerData* Timer =
        FindTimer(Tag, InstanceId);

    if (!Timer || Timer->bPaused || Timer->bInfinite)
    {
        FinishHandles.Remove(FGlobalTimerKey{Tag, InstanceId});
        return;
    }

    // The World Timer may fire a tiny fraction before
    // our server-time calculation reaches Duration.
    // If that happens, schedule the tiny remaining amount.
    const float Remaining =
        GetRemainingTime(Tag, InstanceId);

    if (Remaining > 0.0f)
    {
        ScheduleFinish(Tag, InstanceId);
        return;
    }

    // Callback already fired, so we only remove our stored handle.
    FinishHandles.Remove(FGlobalTimerKey{Tag, InstanceId});

    if (UWorld* World = GetWorld())
    {
        if (UGlobalTimerSubsystem* Subsystem =
            World->GetSubsystem<UGlobalTimerSubsystem>())
        {
            if (InstanceId == INDEX_NONE)
            {
                Subsystem->BroadcastTimerFinished(Tag);
            }
            else
            {
                Subsystem->BroadcastInstancedTimerFinished(Tag, InstanceId);
            }
        }
    }

    // IMPORTANT:
    // We do NOT remove the timer data here.
    //
    // After finishing:
    // Remaining = 0
    // Active    = false
    // Exists    = true
    //
    // It stays stored until Remove Timer is called.
}

// =====================================================
// START
// =====================================================

bool AGlobalTimerManager::StartTimer(
    const FGameplayTag& Tag,
    float Duration,
    int32 InstanceId
)
{
    return StartTimerInternal(Tag, Duration, InstanceId, false);
}

bool AGlobalTimerManager::StartInfiniteTimer(
    const FGameplayTag& Tag,
    int32 InstanceId
)
{
    return StartTimerInternal(Tag, 0.0f, InstanceId, true);
}

bool AGlobalTimerManager::StartTimerInternal(
    const FGameplayTag& Tag,
    float Duration,
    int32 InstanceId,
    bool bInfinite
)
{
    if (!HasAuthority())
    {
        return false;
    }

    if (!Tag.IsValid() || InstanceId < INDEX_NONE ||
        (!bInfinite && (!FMath::IsFinite(Duration) || Duration <= 0.0f)))
    {
        return false;
    }

    // If this key already had a timer, its old callback
    // cannot be allowed to fire later.
    ClearFinishHandle(Tag, InstanceId);

    FGlobalTimerData* Timer =
        FindTimer(Tag, InstanceId);

    if (!Timer)
    {
        FGlobalTimerData NewTimer;
        NewTimer.Tag = Tag;
        NewTimer.InstanceId = InstanceId;

        Timers.Add(NewTimer);

        Timer = &Timers.Last();
    }

    Timer->bInfinite = bInfinite;
    Timer->Duration = bInfinite ? 0.0f : Duration;
    Timer->StartServerTime = GetServerTime();
    Timer->ElapsedBeforePause = 0.0f;
    Timer->bPaused = false;

    ForceNetUpdate();

    ScheduleFinish(Tag, InstanceId);

    return true;
}

// =====================================================
// PAUSE
// =====================================================

bool AGlobalTimerManager::PauseTimer(
    const FGameplayTag& Tag,
    int32 InstanceId
)
{
    if (!HasAuthority())
    {
        return false;
    }

    FGlobalTimerData* Timer =
        FindTimer(Tag, InstanceId);

    if (!Timer || Timer->bPaused)
    {
        return false;
    }

    const float Elapsed =
        CalculateElapsed(*Timer);

    if (!Timer->bInfinite && Elapsed >= Timer->Duration)
    {
        return false;
    }

    Timer->ElapsedBeforePause = Elapsed;
    Timer->bPaused = true;

    // A paused timer must not fire its finish event.
    ClearFinishHandle(Tag, InstanceId);

    ForceNetUpdate();

    return true;
}

// =====================================================
// RESUME
// =====================================================

bool AGlobalTimerManager::ResumeTimer(
    const FGameplayTag& Tag,
    int32 InstanceId
)
{
    if (!HasAuthority())
    {
        return false;
    }

    FGlobalTimerData* Timer =
        FindTimer(Tag, InstanceId);

    if (!Timer || !Timer->bPaused)
    {
        return false;
    }

    if (!Timer->bInfinite &&
        Timer->ElapsedBeforePause >= Timer->Duration)
    {
        return false;
    }

    // ElapsedBeforePause remains saved.
    // From now on we measure the new running section.
    Timer->StartServerTime = GetServerTime();
    Timer->bPaused = false;

    ForceNetUpdate();

    // Schedule only the time that is still missing.
    ScheduleFinish(Tag, InstanceId);

    return true;
}

// =====================================================
// RESTART
// =====================================================

bool AGlobalTimerManager::RestartTimer(
    const FGameplayTag& Tag,
    int32 InstanceId
)
{
    if (!HasAuthority())
    {
        return false;
    }

    FGlobalTimerData* Timer =
        FindTimer(Tag, InstanceId);

    if (!Timer)
    {
        return false;
    }

    ClearFinishHandle(Tag, InstanceId);

    Timer->StartServerTime = GetServerTime();
    Timer->ElapsedBeforePause = 0.0f;
    Timer->bPaused = false;

    ForceNetUpdate();

    // Full duration again.
    ScheduleFinish(Tag, InstanceId);

    return true;
}

// =====================================================
// REMOVE
// =====================================================

bool AGlobalTimerManager::RemoveTimer(
    const FGameplayTag& Tag,
    int32 InstanceId
)
{
    if (!HasAuthority())
    {
        return false;
    }

    // A removed timer must never fire later.
    ClearFinishHandle(Tag, InstanceId);

    const int32 Removed =
        Timers.RemoveAll(
            [&Tag, InstanceId](const FGlobalTimerData& Timer)
            {
                return Timer.Tag == Tag && Timer.InstanceId == InstanceId;
            }
        );

    if (Removed <= 0)
    {
        return false;
    }

    ForceNetUpdate();

    return true;
}

// =====================================================
// EXISTS
// =====================================================

bool AGlobalTimerManager::TimerExists(
    const FGameplayTag& Tag,
    int32 InstanceId
) const
{
    return FindTimer(Tag, InstanceId) != nullptr;
}

// =====================================================
// ACTIVE
// =====================================================

bool AGlobalTimerManager::IsTimerActive(
    const FGameplayTag& Tag,
    int32 InstanceId
) const
{
    const FGlobalTimerData* Timer =
        FindTimer(Tag, InstanceId);

    if (!Timer || Timer->bPaused)
    {
        return false;
    }

    return Timer->bInfinite || GetRemainingTime(Tag, InstanceId) > 0.0f;
}

// =====================================================
// REMAINING
// =====================================================

float AGlobalTimerManager::GetRemainingTime(
    const FGameplayTag& Tag,
    int32 InstanceId
) const
{
    const FGlobalTimerData* Timer =
        FindTimer(Tag, InstanceId);

    // Remaining time is undefined for an infinite timer; return 0 by convention.
    if (!Timer || Timer->bInfinite)
    {
        return 0.0f;
    }

    return FMath::Max(
        Timer->Duration -
        CalculateElapsed(*Timer),
        0.0f
    );
}

// =====================================================
// ELAPSED
// =====================================================

float AGlobalTimerManager::GetElapsedTime(
    const FGameplayTag& Tag,
    int32 InstanceId
) const
{
    const FGlobalTimerData* Timer =
        FindTimer(Tag, InstanceId);

    if (!Timer)
    {
        return 0.0f;
    }

    return CalculateElapsed(*Timer);
}

// =====================================================
// PROGRESS
// =====================================================

float AGlobalTimerManager::GetProgress(
    const FGameplayTag& Tag,
    int32 InstanceId
) const
{
    const FGlobalTimerData* Timer =
        FindTimer(Tag, InstanceId);

    if (!Timer || Timer->bInfinite ||
        Timer->Duration <= 0.0f)
    {
        return 0.0f;
    }

    return FMath::Clamp(
        CalculateElapsed(*Timer) /
        Timer->Duration,
        0.0f,
        1.0f
    );
}

// =====================================================
// DURATION
// =====================================================

float AGlobalTimerManager::GetDuration(
    const FGameplayTag& Tag,
    int32 InstanceId
) const
{
    const FGlobalTimerData* Timer =
        FindTimer(Tag, InstanceId);

    return Timer
        ? Timer->Duration
        : 0.0f;
}

bool AGlobalTimerManager::IsInfiniteTimer(
    const FGameplayTag& Tag,
    int32 InstanceId
) const
{
    const FGlobalTimerData* Timer = FindTimer(Tag, InstanceId);
    return Timer && Timer->bInfinite;
}
