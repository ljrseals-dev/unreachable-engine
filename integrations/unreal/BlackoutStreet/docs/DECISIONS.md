# Architecture Decision Records — Blackout Street

## ADR UE-001: Unreal Engine Version

**Status**: Accepted  
**Date**: 2026-12-10  

**Decision**: Pin to **Unreal Engine 5.5**.

**Rationale**:
- GASShooter reference is UE4.27; community ports exist up to 5.5+.
- PBCharacterMovement has explicit 5.5 support and pre-compiled binaries.
- UE 5.9 is current as of generation date but introduces broader changes (Unreal MCP expansion, web target, EULA updates). 5.5 is a stable production baseline for a vertical slice.
- EngineAssociation in `.uproject` is `"5.5"`.

**Consequences**:
- All C++ must compile against 5.5 APIs.
- Future upgrade path to 5.6–5.9 is documented but not automatic.

---

## ADR UE-002: Gameplay Core — GAS only

**Status**: Accepted  

**Decision**: Use **Gameplay Ability System** exclusively. Adopt patterns from `tranek/GASShooter`. Do **not** adopt ActionRoguelike’s attribute system.

**Rationale**:
- Master prompt one-core rule.
- Weapons, ammo, damage, stun, night-vision all map cleanly to Abilities + Effects + Attributes.
- Replication model is mature.

**Consequences**:
- Enemy AI attributes also live on GAS AttributeSets.
- Any borrowed AI ideas from ActionRoguelike are re-implemented on GAS.

---

## ADR UE-003: Movement — Parameter philosophy only

**Status**: Accepted  

**Decision**: Copy the **parameter philosophy** of Project Borealis `PBCharacterMovement` into the project’s own `UCharacterMovementComponent`. Do **not** import the PBCharacterMovement plugin component without a written compatibility check against GAS.

**Rationale**:
- Master prompt hard boundary.
- Avoids dual movement component conflicts and replication surprises.

**Initial parameters applied** (see `ABlackoutCharacter` constructor):
- MaxWalkSpeed 420
- MaxAcceleration 2048
- GroundFriction 8
- AirControl 0.35 + boost
- JumpZVelocity 350

---

## ADR UE-004: World Streaming

**Status**: Accepted (default)  

**Decision**: Prefer **Cesium for Unreal** for real-world city block streaming. ArcGIS export from video-prompt is the alternative, not both.

**Rationale**: Master prompt default. Licensing and attribution must be verified before any shipping build.

**Open**: User must supply Cesium ion token / asset IDs. No silent downloads.

---

## ADR UE-005: Event Authority

**Status**: Accepted  

**Decision**: Single authoritative `ABlackoutDirector` actor owns the phase timeline. All reactive systems (lights, signage, post-process, audio buses) subscribe via gameplay tags or `OnPhaseChanged` multicast.

**Phases**: PreFight → PowerCut → DarkPhase → Resolve.

---

## ADR UE-006: Replication from Day One

**Status**: Accepted  

**Decision**: Design ASC, attributes, weapons, and director for server-authoritative multiplayer even though the vertical slice ships single-player.

---

## ADR UE-007: No Hidden Network / Telemetry

**Status**: Accepted  

**Decision**: No telemetry. No silent model or map-tile downloads. All external data is user-configured.

---

## ADR UE-008: Determinism for Sweeps

**Status**: Accepted  

**Decision**: Seed AI spawn and weapon spread from a logged seed so Brute Genius parameter sweeps are reproducible.
