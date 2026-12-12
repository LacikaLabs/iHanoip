#!/usr/bin/env python3
"""Validate the Motorola hanoip product metadata; performs no device I/O."""
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
PROFILE = ROOT / "device/motorola/hanoip/product.json"

def main() -> int:
    try:
        data = json.loads(PROFILE.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError) as exc:
        print(f"FAIL: cannot read product profile: {exc}")
        return 1

    required = {
        "codename": "hanoip",
        "vendor": "motorola",
        "product": "ihanoip_hanoip",
        "model": "XT2135-2",
        "gpu": "Adreno 618",
    }
    errors = [f"{key}: expected {value!r}, got {data.get(key)!r}"
              for key, value in required.items() if data.get(key) != value]
    display = data.get("display", {})
    if display.get("width") != 1080 or display.get("height") != 2460:
        errors.append("display dimensions do not match the current profile")
    if data.get("framebuffer") is not None:
        errors.append("unverified framebuffer must remain null")
    if errors:
        print("FAIL: " + "; ".join(errors))
        return 1
    print("PASS: Motorola hanoip product metadata")
    print("NOTE: metadata validation does not establish driver or boot support")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
