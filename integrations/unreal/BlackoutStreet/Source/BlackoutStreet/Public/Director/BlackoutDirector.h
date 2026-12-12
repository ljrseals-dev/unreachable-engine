// Copyright (c) 2026 Blackout Street Project. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayTagContainer.h"
#include "BlackoutDirector.generated.h"

UENUM(BlueprintType)
enum class EBlackoutPhase : uint8
{
	PreFight		UMETA(DisplayName = "Pre-Fight"),
	PowerCut		UMETA(DisplayName = "Power Cut"),
	DarkPhase		UMETA(DisplayName = "Dark Phase"),
	Resolve			UMETA(DisplayName = "Resolve")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnBlackoutPhaseChanged, EBlackoutPhase, OldPhase, EBlackoutPhase, NewPhase);

/**
 * Authoritative event timeline owner.
 * All lights, signage, post-process volumes, and audio buses
 * subscribe to its state via gameplay tags or the PhaseChanged dispatcher.
 */
UCLASS()
class BLACKOUTSTREET_API ABlackoutDirector : public AActor
{
	GENERATED_BODY()

public:
	ABlackoutDirector();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintCallable, Category = "Blackout")
	void AdvancePhase();

	UFUNCTION(BlueprintCallable, Category = "Blackout")
	void SetPhase(EBlackoutPhase NewPhase);

	UFUNCTION(BlueprintPure, Category = "Blackout")
	EBlackoutPhase GetCurrentPhase() const { return CurrentPhase; }

	/**
	 * Radio line for a phase (Earnest Seals tribute). Hammer has separate Approach and
	 * ActiveFight phases; both live in PreFight here, selected by bContactsEngaged.
	 */
	UFUNCTION(BlueprintPure, Category = "Blackout")
	static FString GetDispatcherMessageForPhase(EBlackoutPhase Phase, bool bInContactsEngaged = false);

	UFUNCTION(BlueprintPure, Category = "Blackout")
	FString GetDispatcherMessage() const { return GetDispatcherMessageForPhase(CurrentPhase, bContactsEngaged); }

	/** Server-only: flips the PreFight dispatcher line from Approach to ActiveFight. */
	UFUNCTION(BlueprintCallable, Category = "Blackout")
	void SetContactsEngaged(bool bEngaged);

	UPROPERTY(BlueprintAssignable, Category = "Blackout")
	FOnBlackoutPhaseChanged OnPhaseChanged;

	/** Gameplay tag that represents the current lighting state */
	UPROPERTY(BlueprintReadOnly, Category = "Blackout")
	FGameplayTag CurrentLightingTag;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(ReplicatedUsing = OnRep_CurrentPhase)
	EBlackoutPhase CurrentPhase = EBlackoutPhase::PreFight;

	UFUNCTION()
	void OnRep_CurrentPhase();

	UPROPERTY(Replicated)
	bool bContactsEngaged = false;

	/** Last phase this machine applied; lets clients report a real old->new transition. */
	EBlackoutPhase LastAppliedPhase = EBlackoutPhase::PreFight;

	void ApplyPhaseEffects(EBlackoutPhase Phase);

	/** Optional auto-advance timers (seconds). 0 = manual. */
	UPROPERTY(EditAnywhere, Category = "Blackout|Timing")
	float PreFightDuration = 30.f;

	UPROPERTY(EditAnywhere, Category = "Blackout|Timing")
	float PowerCutDuration = 4.f;		// dramatic cut + emergency lights

	UPROPERTY(EditAnywhere, Category = "Blackout|Timing")
	float DarkPhaseDuration = 120.f;
};
