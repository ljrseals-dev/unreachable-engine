// Copyright (c) 2026 Blackout Street Project. All rights reserved.

#include "Weapons/BlackoutWeapon.h"
#include "Character/BlackoutCharacter.h"
#include "AbilitySystem/BlackoutAbilitySystemComponent.h"
#include "Net/UnrealNetwork.h"
#include "Components/SkeletalMeshComponent.h"

ABlackoutWeapon::ABlackoutWeapon()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;

	WeaponMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("WeaponMesh"));
	SetRootComponent(WeaponMesh);
	WeaponMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void ABlackoutWeapon::BeginPlay()
{
	Super::BeginPlay();
	OwningCharacter = Cast<ABlackoutCharacter>(GetOwner());
}

void ABlackoutWeapon::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ABlackoutWeapon, bIsFiring);
	DOREPLIFETIME(ABlackoutWeapon, bIsAiming);
}

void ABlackoutWeapon::StartFire()
{
	if (!OwningCharacter.IsValid()) return;

	bIsFiring = true;
	// Activate fire ability via ASC (GA_WeaponFire or similar)
	if (UBlackoutAbilitySystemComponent* ASC = Cast<UBlackoutAbilitySystemComponent>(OwningCharacter->GetAbilitySystemComponent()))
	{
		// Tag-based activation; actual tag defined in data asset / ability
		// ASC->TryActivateAbilityByTag(FGameplayTag::RequestGameplayTag(FName("Ability.Weapon.Fire")));
	}
}

void ABlackoutWeapon::StopFire()
{
	bIsFiring = false;
	// Cancel sustained fire ability if any
}

void ABlackoutWeapon::StartAim()
{
	bIsAiming = true;
	// Activate ADS ability / apply ADS gameplay effect
}

void ABlackoutWeapon::StopAim()
{
	bIsAiming = false;
}

void ABlackoutWeapon::Reload()
{
	if (!OwningCharacter.IsValid()) return;
	// Activate reload ability
}
