#!/usr/bin/env python3
"""Verify that the UE5 sources still match the Hammer contracts.

Reads contracts/blackout_contracts.json (generated from Hammer) and checks the
literal values in the UE5 C++ sources, the .ini files and the tribute header.
Needs only the Python standard library; no Unreal Engine required.

Exit code 0 = parity holds, 1 = at least one mismatch.
"""
import json
import math
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
UE = ROOT / "BlackoutStreet"
SRC = UE / "Source" / "BlackoutStreet"

errors: list[str] = []
checked = 0


def read(rel: Path) -> str:
    p = rel if rel.is_absolute() else UE / rel
    if not p.exists():
        errors.append(f"missing file: {p.relative_to(ROOT)}")
        return ""
    return p.read_text(encoding="utf-8")


def expect(label: str, actual, wanted) -> None:
    global checked
    checked += 1
    if isinstance(wanted, (int, float)) and isinstance(actual, (int, float)):
        ok = math.isclose(float(actual), float(wanted), rel_tol=1e-5, abs_tol=1e-6)
    else:
        ok = actual == wanted
    if not ok:
        if isinstance(wanted, bool):
            errors.append(f"rule violated: {label}")
        else:
            errors.append(f"{label}: UE5 has {actual!r}, Hammer contract says {wanted!r}")


def num(pattern: str, text: str, label: str):
    m = re.search(pattern, text)
    if not m:
        errors.append(f"{label}: pattern not found ({pattern})")
        return None
    return float(m.group(1))


def cpp_string(name: str, text: str):
    m = re.search(rf'{name}\s*=\s*TEXT\("((?:[^"\\]|\\.)*)"\)', text)
    return m.group(1) if m else None


def main() -> int:
    contracts = json.loads((ROOT / "contracts" / "blackout_contracts.json").read_text())

    # ---- tribute strings ----------------------------------------------------
    tribute_h = read(SRC / "Public/Core/BlackoutTribute.h")
    t = contracts["tribute"]
    pairs = {
        "WeaponName": t["weapon_name"],
        "WeaponDescription": t["weapon_description"],
        "SubstationName": t["substation_name"],
        "ObjectiveTag": t["objective_tag"],
        "DispatcherApproach": t["dispatcher"]["Approach"],
        "DispatcherActiveFight": t["dispatcher"]["ActiveFight"],
        "DispatcherPowerCut": t["dispatcher"]["PowerCut"],
        "DispatcherDarkPhase": t["dispatcher"]["DarkPhase"],
        "DispatcherResolved": t["dispatcher"]["Resolved"],
    }
    for name, wanted in pairs.items():
        got = cpp_string(name, tribute_h)
        if got is None:
            errors.append(f"BlackoutTribute::{name} not found")
        else:
            expect(f"tribute {name}", got, wanted)

    # ---- attributes ---------------------------------------------------------
    attr = read(SRC / "Private/AbilitySystem/BlackoutAttributeSet.cpp")
    a = contracts["attributes"]
    w = contracts["weapon"]
    for label, pat, wanted in [
        ("MaxHealth", r"InitMaxHealth\(([\d.]+)f?\)", a["max_health"]),
        ("Health", r"InitHealth\(([\d.]+)f?\)", a["max_health"]),
        ("MaxStamina", r"InitMaxStamina\(([\d.]+)f?\)", a["max_stamina"]),
        ("Ammo (clip)", r"InitAmmo\(([\d.]+)f?\)", w["clip_size"]),
        ("ReserveAmmo", r"InitReserveAmmo\(([\d.]+)f?\)", w["starting_reserve"]),
    ]:
        v = num(pat, attr, label)
        if v is not None:
            expect(f"attribute {label}", v, wanted)

    # ---- weapon data asset --------------------------------------------------
    wda = read(SRC / "Public/Weapons/BlackoutWeaponDataAsset.h")
    for label, pat, wanted in [
        ("MagazineSize", r"int32 MagazineSize\s*=\s*([\d.]+)", w["clip_size"]),
        ("StartingReserveAmmo", r"int32 StartingReserveAmmo\s*=\s*([\d.]+)", w["starting_reserve"]),
        ("RecoilPitch", r"RecoilPitchYaw\s*=\s*FVector2D\(([\d.]+)f?,", w["recoil_pitch"]),
        ("RecoilYaw", r"RecoilPitchYaw\s*=\s*FVector2D\([\d.]+f?,\s*([\d.]+)f?\)", w["recoil_yaw"]),
    ]:
        v = num(pat, wda, label)
        if v is not None:
            expect(f"weapon {label}", v, wanted)
    for field, token in [("DisplayName", "WeaponName"), ("Description", "WeaponDescription")]:
        checked_here = re.search(rf"FText {field}\s*=\s*FText::FromString\(BlackoutTribute::{token}\)", wda)
        expect(f"weapon {field} defaults to BlackoutTribute::{token}", bool(checked_here), True)

    # ---- movement -----------------------------------------------------------
    char_cpp = read(SRC / "Private/Character/BlackoutCharacter.cpp")
    m = contracts["movement"]
    for label, pat, wanted in [
        ("MaxWalkSpeed", r"MaxWalkSpeed\s*=\s*([\d.]+)f?", m["max_walk_speed"]),
        ("MaxAcceleration", r"MaxAcceleration\s*=\s*([\d.]+)f?", m["ground_acceleration"]),
        ("GroundFriction", r"GroundFriction\s*=\s*([\d.]+)f?", m["ground_friction"]),
        ("AirControl", r"\bAirControl\s*=\s*([\d.]+)f?", m["air_control"]),
        ("JumpZVelocity", r"JumpZVelocity\s*=\s*([\d.]+)f?", m["jump_z_velocity"]),
    ]:
        v = num(pat, char_cpp, label)
        if v is not None:
            expect(f"movement {label}", v, wanted)

    # ---- director: phases, timing, dispatcher routing ----------------------
    d_h = read(SRC / "Public/Director/BlackoutDirector.h")
    enum = re.search(r"enum class EBlackoutPhase[^{]*\{(.*?)\};", d_h, re.S)
    ue_phases = set(re.findall(r"^\s*(\w+)\s+UMETA", enum.group(1), re.M)) if enum else set()
    mapped = set(contracts["director"]["ue_phase_map"].values())
    expect("EBlackoutPhase values == contract UE phase names", ue_phases, mapped)

    timing = contracts["director"]["timing_seconds"]
    for label, pat, key in [
        ("PreFightDuration", r"float PreFightDuration\s*=\s*([\d.]+)f?", "PreFight"),
        ("PowerCutDuration", r"float PowerCutDuration\s*=\s*([\d.]+)f?", "PowerCut"),
        ("DarkPhaseDuration", r"float DarkPhaseDuration\s*=\s*([\d.]+)f?", "DarkPhase"),
    ]:
        v = num(pat, d_h, label)
        if v is not None:
            expect(f"director {label}", v, timing[key])

    d_cpp = read(SRC / "Private/Director/BlackoutDirector.cpp")
    routes = {
        "DispatcherApproach": "Approach", "DispatcherActiveFight": "ActiveFight",
        "DispatcherPowerCut": "PowerCut", "DispatcherDarkPhase": "DarkPhase",
        "DispatcherResolved": "Resolved",
    }
    for const in routes:
        expect(f"director routes BlackoutTribute::{const}", f"BlackoutTribute::{const}" in d_cpp, True)

    # ---- gameplay tags used in C++ are declared in ini ---------------------
    tags_ini = read(Path("Config/DefaultGameplayTags.ini"))
    declared = set(re.findall(r'Tag="([^"]+)"', tags_ini))
    used = set(re.findall(r'FName\("((?:State|Ability)\.[\w.]+)"\)', d_cpp + read(SRC / "Private/Weapons/BlackoutWeapon.cpp")))
    for tag in sorted(used):
        expect(f"gameplay tag '{tag}' declared in DefaultGameplayTags.ini", tag in declared, True)

    # ---- known-bad config guard --------------------------------------------
    game_ini = read(Path("Config/DefaultGame.ini"))
    expect("AbilitySystemGlobalsClassName must not point at the ASC",
           bool(re.search(r"^AbilitySystemGlobalsClassName\s*=", game_ini, re.M)), False)

    for e in errors:
        print(f"PARITY FAIL  {e}")
    print(f"{checked} parity checks, {len(errors)} failure(s)")
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main())
