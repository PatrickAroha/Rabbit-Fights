#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "GlobalTimerTypes.generated.h"

USTRUCT(BlueprintType)
struct AROHAMULTIPLAYERTIMER_API FGlobalTimerData
{
    GENERATED_BODY()

public:
    UPROPERTY(BlueprintReadOnly, Category = "Global Timer")
    FGameplayTag Tag;

    UPROPERTY(BlueprintReadOnly, Category = "Global Timer")
    float Duration = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Global Timer")
    double StartServerTime = 0.0;

    UPROPERTY(BlueprintReadOnly, Category = "Global Timer")
    float ElapsedBeforePause = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Global Timer")
    bool bPaused = false;

    // INDEX_NONE identifies the original, non-instanced timer.
    UPROPERTY(BlueprintReadOnly, Category = "Global Timer")
    int32 InstanceId = INDEX_NONE;

    UPROPERTY(BlueprintReadOnly, Category = "Global Timer")
    bool bInfinite = false;
};

// Native server-side key for finish handles. No UObject references required.
struct FGlobalTimerKey
{
    FGameplayTag Tag;
    int32 InstanceId = INDEX_NONE;

    bool operator==(const FGlobalTimerKey& Other) const
    {
        return Tag == Other.Tag && InstanceId == Other.InstanceId;
    }

    friend uint32 GetTypeHash(const FGlobalTimerKey& Key)
    {
        return HashCombine(GetTypeHash(Key.Tag), GetTypeHash(Key.InstanceId));
    }
};
