#include "RabbitGameplayAbility.h"


void URabbitGameplayAbility::Tick(float DeltaTime)
{
	TickGA(DeltaTime);
}

ETickableTickType URabbitGameplayAbility::GetTickableTickType() const
{
	return HasAnyFlags(RF_ClassDefaultObject) ? ETickableTickType::Never : ETickableTickType::Conditional;
}

bool URabbitGameplayAbility::IsTickable() const
{
	return IsTickEnabled;
}

TStatId URabbitGameplayAbility::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(URabbitGameplayAbility, STATGROUP_Tickables);
}

void URabbitGameplayAbility::SetEnableTick(bool Enable)
{
	IsTickEnabled = Enable;
}

void URabbitGameplayAbility::OnRemoveAbility(const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilitySpec& Spec)
{
	SetEnableTick(false);
	Super::OnRemoveAbility(ActorInfo, Spec);
}

void URabbitGameplayAbility::EndAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility, bool bWasCancelled)
{
	SetEnableTick(false);
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

