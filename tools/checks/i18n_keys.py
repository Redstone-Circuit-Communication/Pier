# -*- coding: utf-8 -*-
"""i18n-keys: the shipped JSON catalogs name real keys with matching placeholders.

The language files are flat JSON objects. A key absent from a translation falls back to
English; an unknown key is never used. Placeholder counts are checked here because a
translation with a different count fails at the log call that needs the message.
"""
import json
import pathlib
import sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
BUILTIN = ROOT / "lang/en_US.json"
LANGS = ROOT / "lang"


def unique_object(pairs):
    out = {}
    for key, value in pairs:
        if key in out:
            raise ValueError(f"duplicate JSON key {key!r}")
        out[key] = value
    return out


def read_catalog(path):
    data = json.loads(path.read_text(encoding="utf-8"), object_pairs_hook=unique_object)
    if not isinstance(data, dict):
        raise ValueError("the catalog root must be a JSON object")
    for key, value in data.items():
        if not isinstance(value, str):
            raise ValueError(f"{key!r} must map to a string")
    return data


def main():
    if not BUILTIN.exists():
        print("    · lang/en_US.json is missing, nothing to check against")
        return 1
    try:
        builtin = read_catalog(BUILTIN)
    except (OSError, UnicodeError, ValueError, json.JSONDecodeError) as exc:
        print(f"    ✗ lang/en_US.json could not be read: {exc}")
        return 1
    placeholders = {key: value.count("{}") for key, value in builtin.items()}
    print(f"    · {len(placeholders)} key(s) in lang/en_US.json")

    problems = []
    files = sorted(LANGS.glob("*.json")) if LANGS.is_dir() else []
    for required in ("en_US.json", "zh_CN.json"):
        if not (LANGS / required).is_file():
            problems.append(f"lang/{required} is missing; the build copies this file next to the dll")
    for path in files:
        try:
            catalog = read_catalog(path)
        except (OSError, UnicodeError, ValueError, json.JSONDecodeError) as exc:
            problems.append(f"{path.name} could not be read: {exc}")
            continue
        for key, value in catalog.items():
            if key not in placeholders:
                problems.append(f"{path.name} names '{key}', which the code no longer has")
            elif value.count("{}") != placeholders[key]:
                problems.append(
                    f"{path.name} '{key}' has {value.count('{}')} placeholder(s) "
                    f"against {placeholders[key]} in English; it would print [bad translation]"
                )
        print(f"    · {path.name}: {len(catalog)} key(s)")
        missing = sorted(set(placeholders) - set(catalog))
        if missing and path.name == "en_US.json":
            problems.append(
                f"en_US.json is missing {len(missing)} key(s) "
                f"({', '.join(missing[:3])}...); it has to carry every key"
            )
        elif missing:
            print(f"    · {path.name} has not translated {len(missing)} key(s) yet, "
                  "which fall back to English")
    for problem in problems:
        print(f"    ✗ {problem}")
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
