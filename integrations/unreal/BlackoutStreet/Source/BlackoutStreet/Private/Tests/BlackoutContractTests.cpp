// Copyright (c) 2026 Blackout Street Project. All rights reserved.
//
// Runtime counterpart of tools/check_parity.py: asserts the compiled UE5 defaults
// still match the Hammer contracts. NOT yet compiled or run in this repository's
// CI (no Unreal Engine available there); first run inside UE 5.5 is Phase 1 exit work.
//
//   UnrealEditor-Cmd.exe BlackoutStreet.uproject -ExecCmds="Automation RunTests BlackoutStreet.Contracts" -unattended -nop4 -nullrhi

#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "AbilitySystem/BlackoutAttributeSet.h"
#include "Character/BlackoutCharacter.h"
#include "Core/BlackoutTribute.h"
#include "Director/BlackoutDirector.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Weapons/BlackoutWeaponDataAsset.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FBlackoutTributeContractTest,
	"BlackoutStreet.Contracts.Tribute",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FBlackoutTributeContractTest::RunTest(const FString& Parameters)
{
	TestEqual(TEXT("Approach line"),
		ABlackoutDirector::GetDispatcherMessageForPhase(EBlackoutPhase::PreFight, false),
		FString(BlackoutTribute::DispatcherApproach));
	TestEqual(TEXT("ActiveFight line"),
		ABlackoutDirector::GetDispatcherMessageForPhase(EBlackoutPhase::PreFight, true),
		FString(BlackoutTribute::DispatcherActiveFight));
	TestEqual(TEXT("PowerCut line"),
		ABlackoutDirector::GetDispatcherMessageForPhase(EBlackoutPhase::PowerCut),
		FString(BlackoutTribute::DispatcherPowerCut));
	TestEqual(TEXT("DarkPhase line"),
		ABlackoutDirector::GetDispatcherMessageForPhase(EBlackoutPhase::DarkPhase),
		FString(BlackoutTribute::DispatcherDarkPhase));
	TestEqual(TEXT("Resolve line"),
		ABlackoutDirector::GetDispatcherMessageForPhase(EBlackoutPhase::Resolve),
		FString(BlackoutTribute::DispatcherResolved));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FBlackoutWeaponContractTest,
	"BlackoutStreet.Contracts.Weapon",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FBlackoutWeaponContractTest::RunTest(const FString& Parameters)
{
	const UBlackoutWeaponDataAsset* Weapon = GetDefault<UBlackoutWeaponDataAsset>();
	TestEqual(TEXT("Seals-9 name"), Weapon->DisplayName.ToString(), FString(BlackoutTribute::WeaponName));
	TestEqual(TEXT("Seals-9 description"), Weapon->Description.ToString(), FString(BlackoutTribute::WeaponDescription));
	TestEqual(TEXT("Magazine size"), Weapon->MagazineSize, 30);
	TestEqual(TEXT("Starting reserve"), Weapon->StartingReserveAmmo, 90);
	TestEqual(TEXT("Recoil pitch"), (float)Weapon->RecoilPitchYaw.X, 0.5f);
	TestEqual(TEXT("Recoil yaw"), (float)Weapon->RecoilPitchYaw.Y, 0.2f);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FBlackoutCoreContractTest,
	"BlackoutStreet.Contracts.AttributesAndMovement",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ProductFilter)

bool FBlackoutCoreContractTest::RunTest(const FString& Parameters)
{
	const UBlackoutAttributeSet* Attr = GetDefault<UBlackoutAttributeSet>();
	TestEqual(TEXT("MaxHealth"), Attr->GetMaxHealth(), 100.f);
	TestEqual(TEXT("MaxStamina"), Attr->GetMaxStamina(), 100.f);
	TestEqual(TEXT("Ammo"), Attr->GetAmmo(), 30.f);
	TestEqual(TEXT("ReserveAmmo"), Attr->GetReserveAmmo(), 90.f);

	const UCharacterMovementComponent* Move = GetDefault<ABlackoutCharacter>()->GetCharacterMovement();
	TestEqual(TEXT("MaxWalkSpeed"), Move->MaxWalkSpeed, 420.f);
	TestEqual(TEXT("MaxAcceleration"), Move->MaxAcceleration, 2048.f);
	TestEqual(TEXT("GroundFriction"), Move->GroundFriction, 8.f);
	TestEqual(TEXT("AirControl"), Move->AirControl, 0.35f);
	TestEqual(TEXT("JumpZVelocity"), Move->JumpZVelocity, 350.f);
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
