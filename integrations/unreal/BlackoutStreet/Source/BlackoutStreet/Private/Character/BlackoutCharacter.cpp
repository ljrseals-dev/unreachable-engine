// Copyright (c) 2026 Blackout Street Project. All rights reserved.

#include "Character/BlackoutCharacter.h"
#include "AbilitySystem/BlackoutAbilitySystemComponent.h"
#include "AbilitySystem/BlackoutAttributeSet.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Net/UnrealNetwork.h"
#include "Weapons/BlackoutWeapon.h"

ABlackoutCharacter::ABlackoutCharacter(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PrimaryActorTick.bCanEverTick = false;

	// Capsule
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);

	// First-person camera
	FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
	FirstPersonCamera->SetupAttachment(GetCapsuleComponent());
	FirstPersonCamera->SetRelativeLocation(FVector(0.f, 0.f, 64.f));
	FirstPersonCamera->bUsePawnControlRotation = true;

	// Movement – PBCharacterMovement philosophy (parameters only, not the component)
	UCharacterMovementComponent* MoveComp = GetCharacterMovement();
	MoveComp->MaxWalkSpeed = 420.f;                 // ~HL2 walk
	MoveComp->MaxAcceleration = 2048.f;
	MoveComp->BrakingDecelerationWalking = 2048.f;
	MoveComp->GroundFriction = 8.f;
	MoveComp->AirControl = 0.35f;
	MoveComp->AirControlBoostMultiplier = 2.f;
	MoveComp->AirControlBoostVelocityThreshold = 25.f;
	MoveComp->FallingLateralFriction = 0.f;
	MoveComp->JumpZVelocity = 350.f;
	MoveComp->bCanWalkOffLedges = true;
	MoveComp->bUseControllerDesiredRotation = false;
	MoveComp->bOrientRotationToMovement = false;
	bUseControllerRotationYaw = true;

	// Ability System
	AbilitySystemComponent = CreateDefaultSubobject<UBlackoutAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);

	AttributeSet = CreateDefaultSubobject<UBlackoutAttributeSet>(TEXT("AttributeSet"));
}

UAbilitySystemComponent* ABlackoutCharacter::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void ABlackoutCharacter::BeginPlay()
{
	Super::BeginPlay();
}

void ABlackoutCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	InitializeAbilitySystem();
}

void ABlackoutCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	InitializeAbilitySystem();
}

void ABlackoutCharacter::InitializeAbilitySystem()
{
	if (!AbilitySystemComponent)
	{
		return;
	}

	AbilitySystemComponent->InitAbilityActorInfo(this, this);

	if (HasAuthority())
	{
		// Grant default abilities
		for (const TSubclassOf<UGameplayAbility>& AbilityClass : DefaultAbilities)
		{
			if (AbilityClass)
			{
				FGameplayAbilitySpec Spec(AbilityClass, 1, INDEX_NONE, this);
				AbilitySystemComponent->GiveAbility(Spec);
			}
		}

		// Apply default effects
		for (const TSubclassOf<UGameplayEffect>& EffectClass : DefaultEffects)
		{
			if (EffectClass)
			{
				FGameplayEffectContextHandle Context = AbilitySystemComponent->MakeEffectContext();
				Context.AddSourceObject(this);
				FGameplayEffectSpecHandle SpecHandle = AbilitySystemComponent->MakeOutgoingSpec(EffectClass, 1.f, Context);
				if (SpecHandle.IsValid())
				{
					AbilitySystemComponent->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
				}
			}
		}
	}
}

void ABlackoutCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (MoveAction)   EIC->BindAction(MoveAction,   ETriggerEvent::Triggered, this, &ABlackoutCharacter::Move);
		if (LookAction)   EIC->BindAction(LookAction,   ETriggerEvent::Triggered, this, &ABlackoutCharacter::Look);
		if (JumpAction)
		{
			EIC->BindAction(JumpAction, ETriggerEvent::Started,   this, &ACharacter::Jump);
			EIC->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
		}
		if (FireAction)
		{
			EIC->BindAction(FireAction, ETriggerEvent::Started,   this, &ABlackoutCharacter::StartFire);
			EIC->BindAction(FireAction, ETriggerEvent::Completed, this, &ABlackoutCharacter::StopFire);
		}
		if (AimAction)
		{
			EIC->BindAction(AimAction, ETriggerEvent::Started,   this, &ABlackoutCharacter::StartAim);
			EIC->BindAction(AimAction, ETriggerEvent::Completed, this, &ABlackoutCharacter::StopAim);
		}
		if (ReloadAction)       EIC->BindAction(ReloadAction,       ETriggerEvent::Started, this, &ABlackoutCharacter::Reload);
		if (NightVisionAction)  EIC->BindAction(NightVisionAction,  ETriggerEvent::Started, this, &ABlackoutCharacter::ToggleNightVision);
	}
}

void ABlackoutCharacter::Move(const FInputActionValue& Value)
{
	const FVector2D MoveValue = Value.Get<FVector2D>();
	if (Controller)
	{
		const FRotator YawRotation(0.f, Controller->GetControlRotation().Yaw, 0.f);
		const FVector Forward = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		const FVector Right   = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
		AddMovementInput(Forward, MoveValue.Y);
		AddMovementInput(Right,   MoveValue.X);
	}
}

void ABlackoutCharacter::Look(const FInputActionValue& Value)
{
	const FVector2D LookValue = Value.Get<FVector2D>();
	AddControllerYawInput(LookValue.X);
	AddControllerPitchInput(LookValue.Y);
}

void ABlackoutCharacter::StartFire()
{
	if (CurrentWeapon)
	{
		CurrentWeapon->StartFire();
	}
}

void ABlackoutCharacter::StopFire()
{
	if (CurrentWeapon)
	{
		CurrentWeapon->StopFire();
	}
}

void ABlackoutCharacter::StartAim()
{
	if (CurrentWeapon)
	{
		CurrentWeapon->StartAim();
	}
}

void ABlackoutCharacter::StopAim()
{
	if (CurrentWeapon)
	{
		CurrentWeapon->StopAim();
	}
}

void ABlackoutCharacter::Reload()
{
	if (CurrentWeapon)
	{
		CurrentWeapon->Reload();
	}
}

void ABlackoutCharacter::ToggleNightVision()
{
	// Actual post-process toggle is driven by an ability + BlackoutDirector state.
	// This is the input entry point.
	bNightVisionActive = !bNightVisionActive;
	// TODO: Activate/cancel GA_NightVision ability
}

void ABlackoutCharacter::OnRep_CurrentWeapon()
{
	// Client-side weapon attachment / mesh swap
}

void ABlackoutCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ABlackoutCharacter, CurrentWeapon);
}
