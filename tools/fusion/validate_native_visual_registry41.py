"""Check the finite native visual registries before launching the engine.

Every initializer must be a supported literal row. Legacy/source overlap is an
error, including byte-identical duplicates. Plant/projectile ID spaces differ.
"""
from __future__ import annotations

import argparse
import json
from pathlib import Path
import re


def parse_registry(source: str, struct: str, name: str) -> list[tuple[int, tuple[str, ...]]]:
    declaration = f"const {struct} {name}[] = {{"
    if source.count(declaration) != 1:
        raise ValueError(f"missing or repeated registry declaration: {name}")
    body = source.split(declaration, 1)[1].split("\n};", 1)[0]
    body = re.sub(r"/\*[\s\S]*?\*/|//[^\n]*", "", body)
    row_pattern = re.compile(r"(?:" + struct + r"\s*)?\{([^{}]*)\}\s*,?")
    constants = {}
    for declaration in re.findall(r"\bconstexpr\s+uint16_t\s+([^;]+);", source):
        parts = [re.fullmatch(r"\s*(\w+)\s*=\s*(\d+)\s*", item) for item in declaration.split(",")]
        if all(parts):
            constants.update({part[1]: int(part[2]) for part in parts})
    rows = []
    cursor = 0
    for row in row_pattern.finditer(body):
        if body[cursor:row.start()].strip():
            raise ValueError(f"unsupported initializer syntax in {name}")
        fields = [part.strip() for part in row.group(1).split(",")]
        minimum = 3 if struct == "PlantPackage" else 4
        if len(fields) not in (minimum, minimum + 1):
            raise ValueError(f"wrong field count in {name}: {row.group(0)}")
        kind = int(fields[0]) if re.fullmatch(r"\d+", fields[0]) else constants.get(fields[0])
        if kind is None or not 0 <= kind <= 65535:
            raise ValueError(f"invalid uint16 kind in {name}: {fields[0]}")
        for field in fields[1:3]:
            if not re.fullmatch(r'"[^"\\]*"', field):
                raise ValueError(f"nonliteral package/name field in {name}: {field}")
        if struct == "ProjectilePackage" and not re.fullmatch(r"-?\d+(?:\.\d+)?(?:[eE][+-]?\d+)?f", fields[3]):
            raise ValueError(f"nonliteral spin field in {name}: {fields[3]}")
        if len(fields) > minimum and fields[-1] not in ("true", "false"):
            raise ValueError(f"nonliteral cosmetic flag in {name}: {fields[-1]}")
        rows.append((kind, tuple(fields[1:])))
        cursor = row.end()
    if body[cursor:].strip() or not rows:
        raise ValueError(f"unsupported or empty registry: {name}")
    return rows


def parse_registries(source: str) -> dict[str, list[tuple[int, tuple[str, ...]]]]:
    return {name: parse_registry(source, struct, name) for struct, name in
            (("PlantPackage", "plantPackages"), ("ProjectilePackage", "projectilePackages"))}


def validate_unique(name: str, rows: list[tuple[int, tuple[str, ...]]]) -> None:
    seen = {}
    for kind, fields in rows:
        if kind in seen:
            raise ValueError(f"duplicate {name} visual binding kind={kind}: {seen[kind][0]} versus {fields[0]}")
        seen[kind] = fields


def self_test() -> int:
    checks = 0
    def source(plants: str, projectiles: str) -> str:
        return ("const PlantPackage plantPackages[] = {\n" + plants + "\n};\n" +
                "const ProjectilePackage projectilePackages[] = {\n" + projectiles + "\n};\n")
    plant = 'PlantPackage{250,"plant-source41-250","portrait-source41-250"},'
    projectile = 'ProjectilePackage{250,"projectile-source41-250","idle",0.0f},'
    for name, rows in parse_registries(source(plant, projectile)).items():
        validate_unique(name, rows)
        checks += 1
    declaration = "constexpr uint16_t kOther=249, kNamed=250;\n"
    named = plant.replace("{250,", "{kNamed,")
    for name, rows in parse_registries(declaration + source(named, projectile)).items():
        validate_unique(name, rows)
    checks += 1
    try:
        for name, rows in parse_registries(declaration + source(plant + named, projectile)).items():
            validate_unique(name, rows)
    except ValueError as error:
        if "duplicate" not in str(error):
            raise
        checks += 1
    else:
        raise AssertionError("named/numeric duplicate was accepted")
    # Same numeric ID across the two namespaces is legitimate; within either
    # namespace all duplicates remain errors, irrespective of revision/name.
    for plants, projectiles in [
        (plant + plant, projectile),
        (plant + 'PlantPackage{250,"batch269-250","portrait269-250"},', projectile),
        (plant, projectile + projectile),
        (plant, projectile + 'ProjectilePackage{250,"projectile-batch-250","idle",0.0f},'),
    ]:
        try:
            for name, rows in parse_registries(source(plants, projectiles)).items():
                validate_unique(name, rows)
        except ValueError as error:
            if "duplicate" not in str(error):
                raise
            checks += 1
        else:
            raise AssertionError("duplicate initializer was accepted")
    for malformed in [
        'PlantPackage{-1,"bad","bad"},',
        'PlantPackage{65536,"bad","bad"},',
        'PlantPackage{1,DynamicName,"bad"},',
        'PlantPackage{1,"bad"},',
        'UnknownFactory(1),',
    ]:
        try:
            parse_registries(source(malformed, projectile))
        except ValueError:
            checks += 1
        else:
            raise AssertionError("unsupported initializer was accepted")
    return checks


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source", type=Path, default=Path(__file__).resolve().parents[2] / "Lawn/Fusion/FusionNativeVisual.cpp")
    parser.add_argument("--self-test", action="store_true")
    args = parser.parse_args()
    checks = self_test() if args.self_test else 0
    try:
        registries = parse_registries(args.source.read_text(encoding="utf-8-sig"))
        for name, rows in registries.items():
            validate_unique(name, rows)
    except ValueError as error:
        print(f"FAIL native visual registry: {error}")
        return 1
    print(json.dumps({"result": "Passed", "selfChecks": checks,
                      **{name: len(rows) for name, rows in registries.items()}}, sort_keys=True))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
