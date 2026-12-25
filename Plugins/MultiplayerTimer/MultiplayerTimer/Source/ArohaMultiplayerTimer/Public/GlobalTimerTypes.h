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
};
