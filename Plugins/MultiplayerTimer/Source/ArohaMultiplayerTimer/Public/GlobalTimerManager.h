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

    virtual void BeginPlay() override;

    virtual void GetLifetimeReplicatedProps(
        TArray<FLifetimeProperty>& OutLifetimeProps
    ) const override;

    // ==============================
    // CONTROL - SERVER
    // ==============================

    bool StartTimer(
        const FGameplayTag& Tag,
        float Duration,
        int32 InstanceId = INDEX_NONE
    );

    bool StartInfiniteTimer(const FGameplayTag& Tag, int32 InstanceId = INDEX_NONE);

    bool PauseTimer(
        const FGameplayTag& Tag,
        int32 InstanceId = INDEX_NONE
    );

    bool ResumeTimer(
        const FGameplayTag& Tag,
        int32 InstanceId = INDEX_NONE
    );

    bool RestartTimer(
        const FGameplayTag& Tag,
        int32 InstanceId = INDEX_NONE
    );

    bool RemoveTimer(
        const FGameplayTag& Tag,
        int32 InstanceId = INDEX_NONE
    );

    // ==============================
    // QUERIES - SERVER OR CLIENT
    // ==============================

    bool TimerExists(
        const FGameplayTag& Tag,
        int32 InstanceId = INDEX_NONE
    ) const;

    bool IsTimerActive(
        const FGameplayTag& Tag,
        int32 InstanceId = INDEX_NONE
    ) const;

    float GetRemainingTime(
        const FGameplayTag& Tag,
        int32 InstanceId = INDEX_NONE
    ) const;

    float GetElapsedTime(
        const FGameplayTag& Tag,
        int32 InstanceId = INDEX_NONE
    ) const;

    float GetProgress(
        const FGameplayTag& Tag,
        int32 InstanceId = INDEX_NONE
    ) const;

    float GetDuration(
        const FGameplayTag& Tag,
        int32 InstanceId = INDEX_NONE
    ) const;

    bool IsInfiniteTimer(const FGameplayTag& Tag, int32 InstanceId = INDEX_NONE) const;

private:
    // Replicated timer state.
    UPROPERTY(Replicated)
    TArray<FGlobalTimerData> Timers;

    // Server-only finish callbacks.
    // One (Gameplay Tag, Instance ID) pair = one FTimerHandle.
    TMap<FGlobalTimerKey, FTimerHandle> FinishHandles;

    FGlobalTimerData* FindTimer(
        const FGameplayTag& Tag,
        int32 InstanceId
    );

    const FGlobalTimerData* FindTimer(
        const FGameplayTag& Tag,
        int32 InstanceId
    ) const;

    bool StartTimerInternal(const FGameplayTag& Tag, float Duration,
                            int32 InstanceId, bool bInfinite);

    double GetServerTime() const;

    float CalculateElapsed(
        const FGlobalTimerData& Timer
    ) const;

    // Schedules/cancels the callback responsible only
    // for knowing WHEN OnTimerFinished should fire.
    void ScheduleFinish(
        const FGameplayTag& Tag,
        int32 InstanceId
    );

    void ClearFinishHandle(
        const FGameplayTag& Tag,
        int32 InstanceId
    );

    void HandleTimerFinished(
        FGameplayTag Tag,
        int32 InstanceId
    );
};
