// Copyright (c) 2026 Blackout Street Project. All rights reserved.

#include "Core/BlackoutStreetGameMode.h"
#include "Character/BlackoutCharacter.h"
#include "Core/BlackoutPlayerController.h"

ABlackoutStreetGameMode::ABlackoutStreetGameMode()
{
	// Defaults set in constructor; can be overridden in Blueprint
	DefaultPawnClass = ABlackoutCharacter::StaticClass();
	PlayerControllerClass = ABlackoutPlayerController::StaticClass();
}

void ABlackoutStreetGameMode::BeginPlay()
{
	Super::BeginPlay();
}
