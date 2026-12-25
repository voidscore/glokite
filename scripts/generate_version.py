#!/usr/bin/env python3

import argparse
import json
from pathlib import Path


def read_version(path: Path) -> dict:
    version = json.loads(path.read_text(encoding="utf-8"))

    if not isinstance(version, dict):
        raise ValueError("Version must be a JSON object")

    for key in ("major", "minor", "patch"):
        value = version.get(key)

        if type(value) is not int or not 0 <= value <= 2147483647:
            raise ValueError(f"Invalid version component: {key}")

    return version


def generate_header(version: dict) -> str:
    major = version["major"]
    minor = version["minor"]
    patch = version["patch"]

    return f"""// Automatically generated. Do not edit.

#ifndef VERSION_HPP
#define VERSION_HPP

namespace version {{

inline constexpr int major = {major};
inline constexpr int minor = {minor};
inline constexpr int patch = {patch};

inline constexpr char string[] = "{major}.{minor}.{patch}";

}} // namespace version

#endif // VERSION_HPP
"""


def write_if_changed(path: Path, content: str) -> bool:
    data = content.encode("utf-8")

    if path.exists() and path.read_bytes() == data:
        return False

    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(data)

    return True


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Generate C++ version header from JSON"
    )

    parser.add_argument(
        "--source",
        required=True,
        type=Path,
        help="JSON version file",
    )

    parser.add_argument(
        "--output",
        required=True,
        type=Path,
        help="Generated C++ header",
    )

    args = parser.parse_args()

    try:
        version = read_version(args.source)
        content = generate_header(version)

        if write_if_changed(args.output, content):
            print(f"Generated: {args.output}")
        else:
            print(f"Unchanged: {args.output}")

    except (OSError, ValueError) as error:
        parser.exit(1, f"Error: {error}\n")


if __name__ == "__main__":
    main()