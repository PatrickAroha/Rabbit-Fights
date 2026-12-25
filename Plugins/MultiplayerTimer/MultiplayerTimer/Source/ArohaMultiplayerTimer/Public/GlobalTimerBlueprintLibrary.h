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


private:
    static UGlobalTimerSubsystem* GetTimerSubsystem(
        UObject* WorldContextObject
    );

    static AGlobalTimerManager* GetManager(
        UObject* WorldContextObject
    );
};
