// Copyright (c) 2026 Blackout Street Project. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "BlackoutStreetGameMode.generated.h"

/**
 * Primary GameMode for the Blackout Street vertical slice.
 * Owns default pawn, HUD, and player controller classes.
 * Designed for future multiplayer (server-authoritative).
 */
UCLASS()
class BLACKOUTSTREET_API ABlackoutStreetGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ABlackoutStreetGameMode();

protected:
	virtual void BeginPlay() override;
};
