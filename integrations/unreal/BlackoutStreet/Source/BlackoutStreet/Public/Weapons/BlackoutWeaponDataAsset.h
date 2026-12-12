// Copyright (c) 2026 Blackout Street Project. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "Core/BlackoutTribute.h"
#include "BlackoutWeaponDataAsset.generated.h"

UENUM(BlueprintType)
enum class EBlackoutFireMode : uint8
{
	Hitscan		UMETA(DisplayName = "Hitscan"),
	Projectile	UMETA(DisplayName = "Projectile")
};

/**
 * Data-driven weapon definition.
 * All numeric and ability references live here, not hard-coded.
 */
UCLASS(BlueprintType)
class BLACKOUTSTREET_API UBlackoutWeaponDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	FText DisplayName = FText::FromString(BlackoutTribute::WeaponName);

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	FText Description = FText::FromString(BlackoutTribute::WeaponDescription);

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	EBlackoutFireMode FireMode = EBlackoutFireMode::Hitscan;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	float Damage = 25.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	float FireRate = 10.f;			// rounds per second

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	int32 MagazineSize = 30;

	/** Reserve rounds at spawn (Hammer: MaxAmmo 120 - ClipSize 30). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	int32 StartingReserveAmmo = 90;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	float ReloadTime = 2.2f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	float Range = 10000.f;

	// Recoil
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Recoil")
	FVector2D RecoilPitchYaw = FVector2D(0.5f, 0.2f);

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Recoil")
	float RecoilRecoverySpeed = 8.f;

	// ADS
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ADS")
	float ADSFOV = 65.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "ADS")
	float ADSSpeed = 12.f;

	// Spread
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Spread")
	float BaseSpread = 1.5f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Spread")
	float ADSSpreadMultiplier = 0.25f;

	// Ability tags / classes (granted when weapon is equipped)
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Abilities")
	FGameplayTag FireAbilityTag;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Abilities")
	FGameplayTag ReloadAbilityTag;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Abilities")
	TSubclassOf<class UGameplayAbility> FireAbilityClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Abilities")
	TSubclassOf<class UGameplayAbility> ReloadAbilityClass;

	// Projectile class if FireMode == Projectile
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Projectile", meta = (EditCondition = "FireMode == EBlackoutFireMode::Projectile"))
	TSubclassOf<class AActor> ProjectileClass;

	virtual FPrimaryAssetId GetPrimaryAssetId() const override
	{
		return FPrimaryAssetId("WeaponData", GetFName());
	}
};
