#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "GameplayTagContainer.h"
#include "GlobalTimerSubsystem.h"
#include "GlobalTimerBlueprintLibrary.generated.h"

class AGlobalTimerManager;


UCLASS()
class AROHAMULTIPLAYERTIMER_API UGlobalTimerBlueprintLibrary
    : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()

public:

    // ==============================
    // CONTROL - SERVER
    // ==============================

    UFUNCTION(
        BlueprintCallable,
        Category = "Global Timer",
        meta = (
            WorldContext = "WorldContextObject",
            DisplayName = "Start Timer"
        )
    )
    static bool StartTimer(
        UObject* WorldContextObject,
        FGameplayTag Tag,
        float Duration
    );


    UFUNCTION(
        BlueprintCallable,
        Category = "Global Timer",
        meta = (
            WorldContext = "WorldContextObject",
            DisplayName = "Pause Timer"
        )
    )
    static bool PauseTimer(
        UObject* WorldContextObject,
        FGameplayTag Tag
    );


    UFUNCTION(
        BlueprintCallable,
        Category = "Global Timer",
        meta = (
            WorldContext = "WorldContextObject",
            DisplayName = "Resume Timer"
        )
    )
    static bool ResumeTimer(
        UObject* WorldContextObject,
        FGameplayTag Tag
    );


    UFUNCTION(
        BlueprintCallable,
        Category = "Global Timer",
        meta = (
            WorldContext = "WorldContextObject",
            DisplayName = "Restart Timer"
        )
    )
    static bool RestartTimer(
        UObject* WorldContextObject,
        FGameplayTag Tag
    );


    UFUNCTION(
        BlueprintCallable,
        Category = "Global Timer",
        meta = (
            WorldContext = "WorldContextObject",
            DisplayName = "Remove Timer"
        )
    )
    static bool RemoveTimer(
        UObject* WorldContextObject,
        FGameplayTag Tag
    );


    // ==============================
    // QUERIES - SERVER OR CLIENT
    // ==============================

    UFUNCTION(
        BlueprintPure,
        Category = "Global Timer",
        meta = (
            WorldContext = "WorldContextObject",
            DisplayName = "Timer Exists"
        )
    )
    static bool TimerExists(
        UObject* WorldContextObject,
        FGameplayTag Tag
    );


    UFUNCTION(
        BlueprintPure,
        Category = "Global Timer",
        meta = (
            WorldContext = "WorldContextObject",
            DisplayName = "Is Timer Active"
        )
    )
    static bool IsTimerActive(
        UObject* WorldContextObject,
        FGameplayTag Tag
    );


    UFUNCTION(
        BlueprintPure,
        Category = "Global Timer",
        meta = (
            WorldContext = "WorldContextObject",
            DisplayName = "Get Remaining Time"
        )
    )
    static float GetRemainingTime(
        UObject* WorldContextObject,
        FGameplayTag Tag
    );


    UFUNCTION(
        BlueprintPure,
        Category = "Global Timer",
        meta = (
            WorldContext = "WorldContextObject",
            DisplayName = "Get Elapsed Time"
        )
    )
    static float GetElapsedTime(
        UObject* WorldContextObject,
        FGameplayTag Tag
    );


    UFUNCTION(
        BlueprintPure,
        Category = "Global Timer",
        meta = (
            WorldContext = "WorldContextObject",
            DisplayName = "Get Progress"
        )
    )
    static float GetProgress(
        UObject* WorldContextObject,
        FGameplayTag Tag
    );


    UFUNCTION(
        BlueprintPure,
        Category = "Global Timer",
        meta = (
            WorldContext = "WorldContextObject",
            DisplayName = "Get Duration"
        )
    )
    static float GetDuration(
        UObject* WorldContextObject,
        FGameplayTag Tag
    );


    // ==============================
    // EVENTS
    // ==============================

    // Returns the per-World object that owns
    // the On Timer Finished Event Dispatcher.
    UFUNCTION(
        BlueprintPure,
        Category = "Global Timer|Events",
        meta = (
            WorldContext = "WorldContextObject",
            DisplayName = "Get Timer Events"
        )
    )
    static UGlobalTimerSubsystem* GetTimerEvents(
        UObject* WorldContextObject
    );


    // ==============================
    // INFINITE TIMER
    // ==============================

    // Starts a count-up timer without a duration or finish callback (server only).
    UFUNCTION(BlueprintCallable, Category = "Global Timer|Infinite",
        meta = (WorldContext = "WorldContextObject", DisplayName = "Start Infinite Timer"))
    static bool StartInfiniteTimer(UObject* WorldContextObject, FGameplayTag Tag);

    UFUNCTION(BlueprintPure, Category = "Global Timer|Infinite",
        meta = (WorldContext = "WorldContextObject", DisplayName = "Is Infinite Timer"))
    static bool IsInfiniteTimer(UObject* WorldContextObject, FGameplayTag Tag);

    // ==============================
    // INSTANCED TIMERS
    // ==============================

    // Instance ID must be non-negative and stable for the lifetime of the timer.
    // A separate finish event includes both the tag and the instance ID.

    UFUNCTION(BlueprintCallable, Category = "Global Timer|Instanced",
        meta = (WorldContext = "WorldContextObject", DisplayName = "Start Instanced Timer"))
    static bool StartInstancedTimer(UObject* WorldContextObject, FGameplayTag Tag, int32 InstanceId, float Duration);

    UFUNCTION(BlueprintCallable, Category = "Global Timer|Instanced",
        meta = (WorldContext = "WorldContextObject", DisplayName = "Pause Instanced Timer"))
    static bool PauseInstancedTimer(UObject* WorldContextObject, FGameplayTag Tag, int32 InstanceId);

    UFUNCTION(BlueprintCallable, Category = "Global Timer|Instanced",
        meta = (WorldContext = "WorldContextObject", DisplayName = "Resume Instanced Timer"))
    static bool ResumeInstancedTimer(UObject* WorldContextObject, FGameplayTag Tag, int32 InstanceId);

    UFUNCTION(BlueprintCallable, Category = "Global Timer|Instanced",
        meta = (WorldContext = "WorldContextObject", DisplayName = "Restart Instanced Timer"))
    static bool RestartInstancedTimer(UObject* WorldContextObject, FGameplayTag Tag, int32 InstanceId);

    UFUNCTION(BlueprintCallable, Category = "Global Timer|Instanced",
        meta = (WorldContext = "WorldContextObject", DisplayName = "Remove Instanced Timer"))
    static bool RemoveInstancedTimer(UObject* WorldContextObject, FGameplayTag Tag, int32 InstanceId);

    UFUNCTION(BlueprintPure, Category = "Global Timer|Instanced",
        meta = (WorldContext = "WorldContextObject", DisplayName = "Instanced Timer Exists"))
    static bool InstancedTimerExists(UObject* WorldContextObject, FGameplayTag Tag, int32 InstanceId);

    UFUNCTION(BlueprintPure, Category = "Global Timer|Instanced",
        meta = (WorldContext = "WorldContextObject", DisplayName = "Is Instanced Timer Active"))
    static bool IsInstancedTimerActive(UObject* WorldContextObject, FGameplayTag Tag, int32 InstanceId);

    UFUNCTION(BlueprintPure, Category = "Global Timer|Instanced",
        meta = (WorldContext = "WorldContextObject", DisplayName = "Get Instanced Remaining Time"))
    static float GetInstancedRemainingTime(UObject* WorldContextObject, FGameplayTag Tag, int32 InstanceId);

    UFUNCTION(BlueprintPure, Category = "Global Timer|Instanced",
        meta = (WorldContext = "WorldContextObject", DisplayName = "Get Instanced Elapsed Time"))
    static float GetInstancedElapsedTime(UObject* WorldContextObject, FGameplayTag Tag, int32 InstanceId);

    UFUNCTION(BlueprintPure, Category = "Global Timer|Instanced",
        meta = (WorldContext = "WorldContextObject", DisplayName = "Get Instanced Progress"))
    static float GetInstancedProgress(UObject* WorldContextObject, FGameplayTag Tag, int32 InstanceId);

    UFUNCTION(BlueprintPure, Category = "Global Timer|Instanced",
        meta = (WorldContext = "WorldContextObject", DisplayName = "Get Instanced Duration"))
    static float GetInstancedDuration(UObject* WorldContextObject, FGameplayTag Tag, int32 InstanceId);

private:
    static UGlobalTimerSubsystem* GetTimerSubsystem(
        UObject* WorldContextObject
    );

    static AGlobalTimerManager* GetManager(
        UObject* WorldContextObject
    );
};
