# Hammer ↔ UE5 parity

`tools/check_parity.py` reads `contracts/blackout_contracts.json` and checks literals in the UE5 source. Each row below is one enforced rule.

| Contract field | UE5 location | Rule |
|----------------|--------------|------|
| `tribute.*` (9 strings) | `Public/Core/BlackoutTribute.h` | exact string equality |
| `attributes.max_health`, `max_stamina` | `BlackoutAttributeSet.cpp` `InitHealth/InitMaxHealth/InitMaxStamina` | equal |
| `weapon.clip_size` | `InitAmmo`, `UBlackoutWeaponDataAsset::MagazineSize` | equal |
| `weapon.starting_reserve` | `InitReserveAmmo`, `StartingReserveAmmo` | equal |
| `weapon.recoil_pitch/yaw` | `RecoilPitchYaw` default | equal |
| weapon name/description | `DisplayName`, `Description` defaults | must read from `BlackoutTribute::` |
| `movement.*` (5 shared fields) | `ABlackoutCharacter` constructor | equal |
| `director.ue_phase_map` values | `enum class EBlackoutPhase` | same set of names |
| `director.timing_seconds` | `PreFightDuration`, `PowerCutDuration`, `DarkPhaseDuration` | equal |
| dispatcher lines | `BlackoutDirector.cpp` | each `BlackoutTribute::Dispatcher*` is referenced |
| gameplay tags in C++ | `Config/DefaultGameplayTags.ini` | every `State.*`/`Ability.*` tag used is declared |
| `AbilitySystemGlobalsClassName` | `Config/DefaultGame.ini` | must not be set to the ASC class |

## Not covered (by design)

- `MaxSprintSpeed` is Hammer-only until UE5 has a sprint ability.
- Perception radii and archetypes have no UE5 counterpart yet (Phase 3).
- Runtime behaviour. The static check proves the literals agree; `BlackoutStreet.Contracts.*` automation tests prove the compiled defaults agree, once someone runs them in UE.
