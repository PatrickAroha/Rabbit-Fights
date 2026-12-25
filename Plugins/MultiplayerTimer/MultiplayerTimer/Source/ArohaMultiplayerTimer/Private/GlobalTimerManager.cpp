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

void AGlobalTimerManager::MulticastTimerFinished_Implementation(
    FGameplayTag Tag
)
{
    if (UWorld* World = GetWorld())
    {
        if (UGlobalTimerSubsystem* Subsystem =
            World->GetSubsystem<UGlobalTimerSubsystem>())
        {
            Subsystem->BroadcastTimerFinished(Tag);
        }
    }
}

// =====================================================
// FIND TIMER
// =====================================================

FGlobalTimerData* AGlobalTimerManager::FindTimer(
    const FGameplayTag& Tag
)
{
    return Timers.FindByPredicate(
        [&Tag](const FGlobalTimerData& Timer)
        {
            return Timer.Tag == Tag;
        }
    );
}

const FGlobalTimerData* AGlobalTimerManager::FindTimer(
    const FGameplayTag& Tag
) const
{
    return Timers.FindByPredicate(
        [&Tag](const FGlobalTimerData& Timer)
        {
            return Timer.Tag == Tag;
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
    if (Timer.bPaused)
    {
        return FMath::Clamp(
            Timer.ElapsedBeforePause,
            0.0f,
            Timer.Duration
        );
    }

    const double RunningTime =
        GetServerTime() - Timer.StartServerTime;

    const double TotalElapsed =
        Timer.ElapsedBeforePause + RunningTime;

    return FMath::Clamp(
        static_cast<float>(TotalElapsed),
        0.0f,
        Timer.Duration
    );
}

// =====================================================
// SCHEDULE FINISH
// =====================================================

void AGlobalTimerManager::ScheduleFinish(
    const FGameplayTag& Tag
)
{
    if (!HasAuthority())
    {
        return;
    }

    // Never allow two finish callbacks for the same Tag.
    ClearFinishHandle(Tag);

    const FGlobalTimerData* Timer =
        FindTimer(Tag);

    if (!Timer || Timer->bPaused)
    {
        return;
    }

    const float Remaining =
        GetRemainingTime(Tag);

    if (Remaining <= 0.0f)
    {
        HandleTimerFinished(Tag);
        return;
    }

    FTimerHandle& Handle =
        FinishHandles.FindOrAdd(Tag);

    FTimerDelegate FinishDelegate;

    FinishDelegate.BindUObject(
        this,
        &AGlobalTimerManager::HandleTimerFinished,
        Tag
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
    const FGameplayTag& Tag
)
{
    FTimerHandle* Handle =
        FinishHandles.Find(Tag);

    if (!Handle)
    {
        return;
    }

    GetWorldTimerManager().ClearTimer(
        *Handle
    );

    FinishHandles.Remove(Tag);
}

// =====================================================
// TIMER FINISHED
// =====================================================

void AGlobalTimerManager::HandleTimerFinished(
    FGameplayTag Tag
)
{
    if (!HasAuthority())
    {
        return;
    }

    const FGlobalTimerData* Timer =
        FindTimer(Tag);

    if (!Timer || Timer->bPaused)
    {
        FinishHandles.Remove(Tag);
        return;
    }

    // The World Timer may fire a tiny fraction before
    // our server-time calculation reaches Duration.
    // If that happens, schedule the tiny remaining amount.
    const float Remaining =
        GetRemainingTime(Tag);

    if (Remaining > KINDA_SMALL_NUMBER)
    {
        ScheduleFinish(Tag);
        return;
    }

    // Callback already fired, so we only remove our stored handle.
    FinishHandles.Remove(Tag);

    MulticastTimerFinished(Tag);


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
    float Duration
)
{
    if (!HasAuthority())
    {
        return false;
    }

    if (!Tag.IsValid() ||
        Duration <= 0.0f)
    {
        return false;
    }

    // If this Tag already had a timer, its old callback
    // cannot be allowed to fire later.
    ClearFinishHandle(Tag);

    FGlobalTimerData* Timer =
        FindTimer(Tag);

    if (!Timer)
    {
        FGlobalTimerData NewTimer;
        NewTimer.Tag = Tag;

        Timers.Add(NewTimer);

        Timer = &Timers.Last();
    }

    Timer->Duration = Duration;
    Timer->StartServerTime = GetServerTime();
    Timer->ElapsedBeforePause = 0.0f;
    Timer->bPaused = false;

    ForceNetUpdate();

    ScheduleFinish(Tag);

    return true;
}

// =====================================================
// PAUSE
// =====================================================

bool AGlobalTimerManager::PauseTimer(
    const FGameplayTag& Tag
)
{
    if (!HasAuthority())
    {
        return false;
    }

    FGlobalTimerData* Timer =
        FindTimer(Tag);

    if (!Timer || Timer->bPaused)
    {
        return false;
    }

    const float Elapsed =
        CalculateElapsed(*Timer);

    if (Elapsed >= Timer->Duration)
    {
        return false;
    }

    Timer->ElapsedBeforePause = Elapsed;
    Timer->bPaused = true;

    // A paused timer must not fire its finish event.
    ClearFinishHandle(Tag);

    ForceNetUpdate();

    return true;
}

// =====================================================
// RESUME
// =====================================================

bool AGlobalTimerManager::ResumeTimer(
    const FGameplayTag& Tag
)
{
    if (!HasAuthority())
    {
        return false;
    }

    FGlobalTimerData* Timer =
        FindTimer(Tag);

    if (!Timer || !Timer->bPaused)
    {
        return false;
    }

    if (Timer->ElapsedBeforePause >=
        Timer->Duration)
    {
        return false;
    }

    // ElapsedBeforePause remains saved.
    // From now on we measure the new running section.
    Timer->StartServerTime = GetServerTime();
    Timer->bPaused = false;

    ForceNetUpdate();

    // Schedule only the time that is still missing.
    ScheduleFinish(Tag);

    return true;
}

// =====================================================
// RESTART
// =====================================================

bool AGlobalTimerManager::RestartTimer(
    const FGameplayTag& Tag
)
{
    if (!HasAuthority())
    {
        return false;
    }

    FGlobalTimerData* Timer =
        FindTimer(Tag);

    if (!Timer)
    {
        return false;
    }

    ClearFinishHandle(Tag);

    Timer->StartServerTime = GetServerTime();
    Timer->ElapsedBeforePause = 0.0f;
    Timer->bPaused = false;

    ForceNetUpdate();

    // Full duration again.
    ScheduleFinish(Tag);

    return true;
}

// =====================================================
// REMOVE
// =====================================================

bool AGlobalTimerManager::RemoveTimer(
    const FGameplayTag& Tag
)
{
    if (!HasAuthority())
    {
        return false;
    }

    // A removed timer must never fire later.
    ClearFinishHandle(Tag);

    const int32 Removed =
        Timers.RemoveAll(
            [&Tag](const FGlobalTimerData& Timer)
            {
                return Timer.Tag == Tag;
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
    const FGameplayTag& Tag
) const
{
    return FindTimer(Tag) != nullptr;
}

// =====================================================
// ACTIVE
// =====================================================

bool AGlobalTimerManager::IsTimerActive(
    const FGameplayTag& Tag
) const
{
    const FGlobalTimerData* Timer =
        FindTimer(Tag);

    if (!Timer || Timer->bPaused)
    {
        return false;
    }

    return GetRemainingTime(Tag) > 0.0f;
}

// =====================================================
// REMAINING
// =====================================================

float AGlobalTimerManager::GetRemainingTime(
    const FGameplayTag& Tag
) const
{
    const FGlobalTimerData* Timer =
        FindTimer(Tag);

    if (!Timer)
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
    const FGameplayTag& Tag
) const
{
    const FGlobalTimerData* Timer =
        FindTimer(Tag);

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
    const FGameplayTag& Tag
) const
{
    const FGlobalTimerData* Timer =
        FindTimer(Tag);

    if (!Timer ||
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
    const FGameplayTag& Tag
) const
{
    const FGlobalTimerData* Timer =
        FindTimer(Tag);

    return Timer
        ? Timer->Duration
        : 0.0f;
}
