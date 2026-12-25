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

    // Generic Blueprint Event Dispatcher.
    UPROPERTY(
        BlueprintAssignable,
        Category = "Global Timer|Events"
    )
    FOnGlobalTimerFinished OnTimerFinished;

private:
    UPROPERTY(Transient)
    TObjectPtr<AGlobalTimerManager> Manager = nullptr;
};
