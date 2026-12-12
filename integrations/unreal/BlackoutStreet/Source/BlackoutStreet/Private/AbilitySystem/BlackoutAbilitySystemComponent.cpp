// Copyright (c) 2026 Blackout Street Project. All rights reserved.

#include "AbilitySystem/BlackoutAbilitySystemComponent.h"
#include "GameplayTagContainer.h"

UBlackoutAbilitySystemComponent::UBlackoutAbilitySystemComponent()
{
	// Mixed replication for prediction of local player abilities
	SetReplicationMode(EGameplayEffectReplicationMode::Mixed);
}

bool UBlackoutAbilitySystemComponent::TryActivateAbilityByTag(const FGameplayTag& AbilityTag, bool bAllowRemoteActivation)
{
	FGameplayTagContainer TagContainer;
	TagContainer.AddTag(AbilityTag);
	return TryActivateAbilitiesByTag(TagContainer, bAllowRemoteActivation);
}

void UBlackoutAbilitySystemComponent::CancelAbilitiesWithTag(const FGameplayTag& AbilityTag)
{
	FGameplayTagContainer TagContainer;
	TagContainer.AddTag(AbilityTag);
	CancelAbilities(&TagContainer);
}
