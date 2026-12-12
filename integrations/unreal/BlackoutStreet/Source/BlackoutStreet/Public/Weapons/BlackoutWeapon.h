// Copyright (c) 2026 Blackout Street Project. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayAbilitySpec.h"
#include "BlackoutWeapon.generated.h"

class USkeletalMeshComponent;
class UBlackoutWeaponDataAsset;
class ABlackoutCharacter;

/**
 * Base weapon actor. Logic lives in GAS abilities.
 * This actor holds mesh, data asset reference, and state helpers.
 * Supports both hitscan and projectile modes via data asset.
 */
UCLASS()
class BLACKOUTSTREET_API ABlackoutWeapon : public AActor
{
	GENERATED_BODY()

public:
	ABlackoutWeapon();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	void StartFire();

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	void StopFire();

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	void StartAim();

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	void StopAim();

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	void Reload();

	UFUNCTION(BlueprintPure, Category = "Weapon")
	bool IsFiring() const { return bIsFiring; }

	UFUNCTION(BlueprintPure, Category = "Weapon")
	bool IsAiming() const { return bIsAiming; }

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	TObjectPtr<UBlackoutWeaponDataAsset> WeaponData;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon")
	TObjectPtr<USkeletalMeshComponent> WeaponMesh;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(Replicated)
	bool bIsFiring = false;

	UPROPERTY(Replicated)
	bool bIsAiming = false;

	TWeakObjectPtr<ABlackoutCharacter> OwningCharacter;
};
