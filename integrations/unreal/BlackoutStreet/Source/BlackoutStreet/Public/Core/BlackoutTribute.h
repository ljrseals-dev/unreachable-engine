// Copyright (c) 2026 Blackout Street Project. All rights reserved.

#pragma once

#include "CoreMinimal.h"

/**
 * Earnest Seals tribute strings.
 *
 * Mirrors Hammer/include (weapon_spec.h, hammer_director.h, substation_spec.h).
 * Hammer is authoritative: edit there, regenerate contracts/blackout_contracts.json,
 * then update this file. `python tools/check_parity.py` fails if they drift.
 */
namespace BlackoutTribute
{
	inline constexpr const TCHAR* WeaponName        = TEXT("Seals-9 Service Rifle");
	inline constexpr const TCHAR* WeaponDescription = TEXT("Standard issue. Named in honor of Officer E. Seals.");
	inline constexpr const TCHAR* SubstationName    = TEXT("E. Seals Memorial Substation");
	inline constexpr const TCHAR* ObjectiveTag      = TEXT("Beale Substation 02");

	inline constexpr const TCHAR* DispatcherApproach    = TEXT("All units, approaching the E. Seals Memorial Substation. Grid unstable.");
	inline constexpr const TCHAR* DispatcherActiveFight = TEXT("Contacts engaged near the substation. Hold the line.");
	inline constexpr const TCHAR* DispatcherPowerCut    = TEXT("Warning: Power grid failure. Switching to emergency backups.");
	inline constexpr const TCHAR* DispatcherDarkPhase   = TEXT("Grid is dark. Secure the substation panel. Watch your corners.");
	inline constexpr const TCHAR* DispatcherResolved    = TEXT("Substation secured. Seals would be proud.");
}
