#include "GlobalTimerBlueprintLibrary.h"

#include "GlobalTimerManager.h"

#include "Engine/Engine.h"
#include "Engine/World.h"

// =====================================================
// GET SUBSYSTEM
// =====================================================

UGlobalTimerSubsystem*
UGlobalTimerBlueprintLibrary::GetTimerSubsystem(
    UObject* WorldContextObject
)
{
    if (!GEngine || !WorldContextObject)
    {
        return nullptr;
    }

    UWorld* World =
        GEngine->GetWorldFromContextObject(
            WorldContextObject,
            EGetWorldErrorMode::ReturnNull
        );

    if (!World)
    {
        return nullptr;
    }

    return World->GetSubsystem<
        UGlobalTimerSubsystem
    >();
}

// =====================================================
// GET MANAGER
// =====================================================

AGlobalTimerManager*
UGlobalTimerBlueprintLibrary::GetManager(
    UObject* WorldContextObject
)
{
    UGlobalTimerSubsystem* Subsystem =
        GetTimerSubsystem(
            WorldContextObject
        );

    return Subsystem
        ? Subsystem->GetManager()
        : nullptr;
}

// =====================================================
// START
// =====================================================

bool UGlobalTimerBlueprintLibrary::StartTimer(
    UObject* WorldContextObject,
    FGameplayTag Tag,
    float Duration
)
{
    if (AGlobalTimerManager* Manager =
        GetManager(WorldContextObject))
    {
        return Manager->StartTimer(
            Tag,
            Duration
        );
    }

    return false;
}

// =====================================================
// PAUSE
// =====================================================

bool UGlobalTimerBlueprintLibrary::PauseTimer(
    UObject* WorldContextObject,
    FGameplayTag Tag
)
{
    if (AGlobalTimerManager* Manager =
        GetManager(WorldContextObject))
    {
        return Manager->PauseTimer(Tag);
    }

    return false;
}

// =====================================================
// RESUME
// =====================================================

bool UGlobalTimerBlueprintLibrary::ResumeTimer(
    UObject* WorldContextObject,
    FGameplayTag Tag
)
{
    if (AGlobalTimerManager* Manager =
        GetManager(WorldContextObject))
    {
        return Manager->ResumeTimer(Tag);
    }

    return false;
}

// =====================================================
// RESTART
// =====================================================

bool UGlobalTimerBlueprintLibrary::RestartTimer(
    UObject* WorldContextObject,
    FGameplayTag Tag
)
{
    if (AGlobalTimerManager* Manager =
        GetManager(WorldContextObject))
    {
        return Manager->RestartTimer(Tag);
    }

    return false;
}

// =====================================================
// REMOVE
// =====================================================

bool UGlobalTimerBlueprintLibrary::RemoveTimer(
    UObject* WorldContextObject,
    FGameplayTag Tag
)
{
    if (AGlobalTimerManager* Manager =
        GetManager(WorldContextObject))
    {
        return Manager->RemoveTimer(Tag);
    }

    return false;
}

// =====================================================
// EXISTS
// =====================================================

bool UGlobalTimerBlueprintLibrary::TimerExists(
    UObject* WorldContextObject,
    FGameplayTag Tag
)
{
    if (const AGlobalTimerManager* Manager =
        GetManager(WorldContextObject))
    {
        return Manager->TimerExists(Tag);
    }

    return false;
}

// =====================================================
// ACTIVE
// =====================================================

bool UGlobalTimerBlueprintLibrary::IsTimerActive(
    UObject* WorldContextObject,
    FGameplayTag Tag
)
{
    if (const AGlobalTimerManager* Manager =
        GetManager(WorldContextObject))
    {
        return Manager->IsTimerActive(Tag);
    }

    return false;
}

// =====================================================
// REMAINING
// =====================================================

float UGlobalTimerBlueprintLibrary::GetRemainingTime(
    UObject* WorldContextObject,
    FGameplayTag Tag
)
{
    if (const AGlobalTimerManager* Manager =
        GetManager(WorldContextObject))
    {
        return Manager->GetRemainingTime(Tag);
    }

    return 0.0f;
}

// =====================================================
// ELAPSED
// =====================================================

float UGlobalTimerBlueprintLibrary::GetElapsedTime(
    UObject* WorldContextObject,
    FGameplayTag Tag
)
{
    if (const AGlobalTimerManager* Manager =
        GetManager(WorldContextObject))
    {
        return Manager->GetElapsedTime(Tag);
    }

    return 0.0f;
}

// =====================================================
// PROGRESS
// =====================================================

float UGlobalTimerBlueprintLibrary::GetProgress(
    UObject* WorldContextObject,
    FGameplayTag Tag
)
{
    if (const AGlobalTimerManager* Manager =
        GetManager(WorldContextObject))
    {
        return Manager->GetProgress(Tag);
    }

    return 0.0f;
}

// =====================================================
// DURATION
// =====================================================

float UGlobalTimerBlueprintLibrary::GetDuration(
    UObject* WorldContextObject,
    FGameplayTag Tag
)
{
    if (const AGlobalTimerManager* Manager =
        GetManager(WorldContextObject))
    {
        return Manager->GetDuration(Tag);
    }

    return 0.0f;
}

// =====================================================
// TIMER EVENTS
// =====================================================

UGlobalTimerSubsystem*
UGlobalTimerBlueprintLibrary::GetTimerEvents(
    UObject* WorldContextObject
)
{
    return GetTimerSubsystem(
        WorldContextObject
    );
}
