#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "GameplayTagContainer.h"
#include "GlobalTimerSubsystem.generated.h"

class AGlobalTimerManager;


// Fires whenever any Global Timer finishes.
// TimerTag tells the Blueprint which timer ended.
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(
    FOnGlobalTimerFinished,
    FGameplayTag,
    TimerTag
);


// Fires on the server when an instanced timer finishes.
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(
    FOnGlobalInstancedTimerFinished,
    FGameplayTag, TimerTag,
    int32, InstanceId
);

UCLASS(BlueprintType)
class AROHAMULTIPLAYERTIMER_API UGlobalTimerSubsystem
    : public UWorldSubsystem
{
    GENERATED_BODY()

public:
    virtual void OnWorldBeginPlay(
        UWorld& InWorld
    ) override;

    void RegisterManager(
        AGlobalTimerManager* NewManager
    );

    AGlobalTimerManager* GetManager() const;

    void BroadcastTimerFinished(
        const FGameplayTag& Tag
    );

    void BroadcastInstancedTimerFinished(const FGameplayTag& Tag, int32 InstanceId);

    // Generic Blueprint Event Dispatcher for non-instanced timers.
    UPROPERTY(
        BlueprintAssignable,
        Category = "Global Timer|Events"
    )
    FOnGlobalTimerFinished OnTimerFinished;

    UPROPERTY(BlueprintAssignable, Category = "Global Timer|Events")
    FOnGlobalInstancedTimerFinished OnInstancedTimerFinished;

private:
    UPROPERTY(Transient)
    TObjectPtr<AGlobalTimerManager> Manager = nullptr;
};
