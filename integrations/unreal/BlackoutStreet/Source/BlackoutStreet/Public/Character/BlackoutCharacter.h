// Copyright (c) 2026 Blackout Street Project. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "GameplayTagContainer.h"
#include "BlackoutCharacter.generated.h"

class UBlackoutAbilitySystemComponent;
class UBlackoutAttributeSet;
class UCameraComponent;
class USpringArmComponent;
class UInputAction;
class UInputMappingContext;
struct FInputActionValue;

/**
 * First-person character driven by GAS.
 * Owns AbilitySystemComponent and AttributeSet.
 * Movement parameters follow PBCharacterMovement philosophy
 * (copied into CharacterMovementComponent, not imported as component).
 */
UCLASS()
class BLACKOUTSTREET_API ABlackoutCharacter : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	ABlackoutCharacter(const FObjectInitializer& ObjectInitializer);

	//~ IAbilitySystemInterface
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	//~ End IAbilitySystemInterface

	UBlackoutAttributeSet* GetAttributeSet() const { return AttributeSet; }

	/** Current weapon (GAS-driven) */
	UFUNCTION(BlueprintCallable, Category = "Weapon")
	class ABlackoutWeapon* GetCurrentWeapon() const { return CurrentWeapon; }

	/** Night vision state (toggled by ability / input) */
	UFUNCTION(BlueprintCallable, Category = "Vision")
	bool IsNightVisionActive() const { return bNightVisionActive; }

protected:
	virtual void BeginPlay() override;
	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_PlayerState() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void StartFire();
	void StopFire();
	void StartAim();
	void StopAim();
	void Reload();
	void ToggleNightVision();

	/** Initialize ASC on server and client */
	void InitializeAbilitySystem();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<UCameraComponent> FirstPersonCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AbilitySystem")
	TObjectPtr<UBlackoutAbilitySystemComponent> AbilitySystemComponent;

	UPROPERTY()
	TObjectPtr<UBlackoutAttributeSet> AttributeSet;

	UPROPERTY(ReplicatedUsing = OnRep_CurrentWeapon)
	TObjectPtr<class ABlackoutWeapon> CurrentWeapon;

	UFUNCTION()
	void OnRep_CurrentWeapon();

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> FireAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> AimAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> ReloadAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> NightVisionAction;

	/** Starting abilities granted on possession */
	UPROPERTY(EditDefaultsOnly, Category = "AbilitySystem")
	TArray<TSubclassOf<class UGameplayAbility>> DefaultAbilities;

	/** Starting effects (e.g. regen, base attributes) */
	UPROPERTY(EditDefaultsOnly, Category = "AbilitySystem")
	TArray<TSubclassOf<class UGameplayEffect>> DefaultEffects;

	bool bNightVisionActive = false;

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
