// Copyright (c) 2026 Blackout Street Project. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "BlackoutAbilitySystemComponent.generated.h"

/**
 * Project-specific ASC.
 * Owns ability batching, prediction, and weapon ability helpers
 * following the GASShooter patterns adapted for UE5.
 */
UCLASS()
class BLACKOUTSTREET_API UBlackoutAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()

public:
	UBlackoutAbilitySystemComponent();

	/** Convenience: try to activate ability by tag */
	UFUNCTION(BlueprintCallable, Category = "Abilities")
	bool TryActivateAbilityByTag(const FGameplayTag& AbilityTag, bool bAllowRemoteActivation = true);

	/** Cancel all abilities with the given tag */
	UFUNCTION(BlueprintCallable, Category = "Abilities")
	void CancelAbilitiesWithTag(const FGameplayTag& AbilityTag);
};
