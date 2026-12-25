#!/usr/bin/env python3

import argparse
import re
from pathlib import Path


def generate_identifier(path: Path) -> str:
    name = path.with_suffix("").as_posix()
    name = re.sub(r"[^a-zA-Z0-9_]", "_", name)

    if not name or name[0].isdigit():
        name = "shader_" + name

    return name


def generate_literal(source: str) -> str:
    delimiter = "GLSL"
    index = 0

    while f'){delimiter}"' in source:
        index += 1
        delimiter = f"GLSL{index}"

    return f'R"{delimiter}({source}){delimiter}"'


def generate_header(source_dir: Path) -> str:
    lines = [
        "// Automatically generated. Do not edit.",
        "",
        "#ifndef GENERATED_SHADERS_HPP",
        "#define GENERATED_SHADERS_HPP",
        "",
        "namespace shaders {",
        "",
    ]

    identifiers = set()

    for path in sorted(source_dir.rglob("*.glsl")):
        relative_path = path.relative_to(source_dir)
        identifier = generate_identifier(relative_path)

        if identifier in identifiers:
            raise ValueError(
                f"Duplicate shader identifier: {identifier}"
            )

        identifiers.add(identifier)

        source = path.read_text(encoding="utf-8")
        literal = generate_literal(source)

        lines.extend([
            f"// {relative_path.as_posix()}",
            f"inline constexpr char {identifier}[] = {literal};",
            "",
        ])

    lines.extend([
        "} // namespace shaders",
        "",
        "#endif // GENERATED_SHADERS_HPP",
        "",
    ])

    return "\n".join(lines)


def write_if_changed(path: Path, content: str) -> bool:
    data = content.encode("utf-8")

    if path.exists() and path.read_bytes() == data:
        return False

    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(data)

    return True


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Generate C++ header from GLSL shaders"
    )

    parser.add_argument(
        "--source",
        required=True,
        type=Path,
        help="Directory containing GLSL files",
    )

    parser.add_argument(
        "--output",
        required=True,
        type=Path,
        help="Generated C++ header",
    )

    args = parser.parse_args()

    if not args.source.is_dir():
        parser.error(f"Invalid source directory: {args.source}")

    content = generate_header(args.source)

    if write_if_changed(args.output, content):
        print(f"Generated: {args.output}")
    else:
        print(f"Unchanged: {args.output}")


if __name__ == "__main__":
    main()