#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayTagContainer.h"
#include "TimerManager.h"
#include "GlobalTimerTypes.h"
#include "GlobalTimerManager.generated.h"

UCLASS(NotBlueprintable, NotPlaceable)
class AROHAMULTIPLAYERTIMER_API AGlobalTimerManager : public AActor
{
    GENERATED_BODY()

public:
    AGlobalTimerManager();

    UFUNCTION(NetMulticast, Reliable)
    void MulticastTimerFinished(FGameplayTag Tag);
    
    virtual void BeginPlay() override;

    virtual void GetLifetimeReplicatedProps(
        TArray<FLifetimeProperty>& OutLifetimeProps
    ) const override;

    // ==============================
    // CONTROL - SERVER
    // ==============================

    bool StartTimer(
        const FGameplayTag& Tag,
        float Duration
    );

    bool PauseTimer(
        const FGameplayTag& Tag
    );

    bool ResumeTimer(
        const FGameplayTag& Tag
    );

    bool RestartTimer(
        const FGameplayTag& Tag
    );

    bool RemoveTimer(
        const FGameplayTag& Tag
    );

    // ==============================
    // QUERIES - SERVER OR CLIENT
    // ==============================

    bool TimerExists(
        const FGameplayTag& Tag
    ) const;

    bool IsTimerActive(
        const FGameplayTag& Tag
    ) const;

    float GetRemainingTime(
        const FGameplayTag& Tag
    ) const;

    float GetElapsedTime(
        const FGameplayTag& Tag
    ) const;

    float GetProgress(
        const FGameplayTag& Tag
    ) const;

    float GetDuration(
        const FGameplayTag& Tag
    ) const;

private:
    // Replicated timer state.
    UPROPERTY(Replicated)
    TArray<FGlobalTimerData> Timers;

    // Server-only finish callbacks.
    // One Gameplay Tag = one FTimerHandle.
    TMap<FGameplayTag, FTimerHandle> FinishHandles;

    FGlobalTimerData* FindTimer(
        const FGameplayTag& Tag
    );

    const FGlobalTimerData* FindTimer(
        const FGameplayTag& Tag
    ) const;

    double GetServerTime() const;

    float CalculateElapsed(
        const FGlobalTimerData& Timer
    ) const;

    // Schedules/cancels the callback responsible only
    // for knowing WHEN OnTimerFinished should fire.
    void ScheduleFinish(
        const FGameplayTag& Tag
    );

    void ClearFinishHandle(
        const FGameplayTag& Tag
    );

    void HandleTimerFinished(
        FGameplayTag Tag
    );
};
