// Copyright (c) 2026 Blackout Street Project. All rights reserved.

#include "Core/BlackoutPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"

ABlackoutPlayerController::ABlackoutPlayerController()
{
	bShowMouseCursor = false;
	bEnableClickEvents = false;
	bEnableMouseOverEvents = false;
}

void ABlackoutPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		if (DefaultMappingContext)
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}
}

void ABlackoutPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	// Binding is completed in the Character or via Blueprint glue
	// so that Ability System can own the actual ability activation.
}
