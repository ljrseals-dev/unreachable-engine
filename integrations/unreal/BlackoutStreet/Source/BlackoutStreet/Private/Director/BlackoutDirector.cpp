// Copyright (c) 2026 Blackout Street Project. All rights reserved.

#include "Director/BlackoutDirector.h"
#include "Net/UnrealNetwork.h"
#include "GameplayTagsManager.h"
#include "Core/BlackoutTribute.h"

ABlackoutDirector::ABlackoutDirector()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;
	bAlwaysRelevant = true;
}

void ABlackoutDirector::BeginPlay()
{
	Super::BeginPlay();
	LastAppliedPhase = CurrentPhase;
	ApplyPhaseEffects(CurrentPhase);
}

void ABlackoutDirector::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ABlackoutDirector, CurrentPhase);
	DOREPLIFETIME(ABlackoutDirector, bContactsEngaged);
}

FString ABlackoutDirector::GetDispatcherMessageForPhase(EBlackoutPhase Phase, bool bInContactsEngaged)
{
	switch (Phase)
	{
	case EBlackoutPhase::PreFight:
		return bInContactsEngaged ? BlackoutTribute::DispatcherActiveFight : BlackoutTribute::DispatcherApproach;
	case EBlackoutPhase::PowerCut:   return BlackoutTribute::DispatcherPowerCut;
	case EBlackoutPhase::DarkPhase:  return BlackoutTribute::DispatcherDarkPhase;
	case EBlackoutPhase::Resolve:    return BlackoutTribute::DispatcherResolved;
	}
	return FString();
}

void ABlackoutDirector::SetContactsEngaged(bool bEngaged)
{
	if (!HasAuthority()) return;
	bContactsEngaged = bEngaged;
}

void ABlackoutDirector::AdvancePhase()
{
	if (!HasAuthority()) return;

	EBlackoutPhase Next = CurrentPhase;
	switch (CurrentPhase)
	{
	case EBlackoutPhase::PreFight:   Next = EBlackoutPhase::PowerCut;  break;
	case EBlackoutPhase::PowerCut:   Next = EBlackoutPhase::DarkPhase; break;
	case EBlackoutPhase::DarkPhase:  Next = EBlackoutPhase::Resolve;   break;
	case EBlackoutPhase::Resolve:    return; // terminal
	}
	SetPhase(Next);
}

void ABlackoutDirector::SetPhase(EBlackoutPhase NewPhase)
{
	if (!HasAuthority()) return;
	if (NewPhase == CurrentPhase) return;

	const EBlackoutPhase Old = CurrentPhase;
	CurrentPhase = NewPhase;
	LastAppliedPhase = NewPhase;
	ApplyPhaseEffects(NewPhase);
	OnPhaseChanged.Broadcast(Old, NewPhase);
}

void ABlackoutDirector::OnRep_CurrentPhase()
{
	const EBlackoutPhase Old = LastAppliedPhase;
	LastAppliedPhase = CurrentPhase;
	ApplyPhaseEffects(CurrentPhase);
	// Clients also receive the broadcast for local systems
	OnPhaseChanged.Broadcast(Old, CurrentPhase);
}

void ABlackoutDirector::ApplyPhaseEffects(EBlackoutPhase Phase)
{
	// Tag mapping (actual tags defined in DefaultGameplayTags.ini or data)
	switch (Phase)
	{
	case EBlackoutPhase::PreFight:
		CurrentLightingTag = FGameplayTag::RequestGameplayTag(FName("State.Lighting.Normal"), false);
		break;
	case EBlackoutPhase::PowerCut:
		CurrentLightingTag = FGameplayTag::RequestGameplayTag(FName("State.Lighting.PowerCut"), false);
		break;
	case EBlackoutPhase::DarkPhase:
		CurrentLightingTag = FGameplayTag::RequestGameplayTag(FName("State.Lighting.Dark"), false);
		break;
	case EBlackoutPhase::Resolve:
		CurrentLightingTag = FGameplayTag::RequestGameplayTag(FName("State.Lighting.Resolve"), false);
		break;
	}

	// Concrete light/sign/post-process changes are performed by
	// subscribed actors listening to OnPhaseChanged or the tag.
}
