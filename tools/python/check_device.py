#!/usr/bin/env python3
"""Validate the public iHanoip device profile without touching a device."""

import json
from pathlib import Path

PROFILE = Path(__file__).resolve().parents[2] / "device/hanoip/device.json"

def main() -> int:
    if not PROFILE.is_file():
        print(f"Missing device profile: {PROFILE}")
        return 1

    try:
        data = json.loads(PROFILE.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError) as exc:
        print(f"Invalid device profile: {exc}")
        return 1

    target = data.get("target", {})
    print(f"Loaded device profile: {PROFILE}")
    print(f"Device: {target.get('manufacturer', 'Unknown')} {target.get('model', 'Unknown')}")
    print(f"Codename: {target.get('codename', 'Unknown')}")
    print(f"GPU target: {target.get('gpu', 'Unspecified')}")
    print("Validation: JSON syntax OK (hardware support is not implied)")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
