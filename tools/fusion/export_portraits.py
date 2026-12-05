"""Export verified static Fusion almanac portraits through the existing sprite codec.

First export: --bindings work/fusion/art-inventory04.manifest.json
Reproduce later: --bindings assets/fusion/almanac/portraits/bindings.json
The portable output does not require a Board or a live gameplay actor.
"""

import argparse
import hashlib
import json
import math
import pathlib
import re
import shutil
import struct
import sys
import tempfile

sys.dont_write_bytecode = True
import export_animation


def read_json(path):
    return json.loads(path.read_text(encoding="utf-8-sig"))


def write_json(path, value):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(value, ensure_ascii=False, indent=2, sort_keys=True, allow_nan=False) + "\n", encoding="utf-8", newline="\n")


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def portable(value):
    path = pathlib.PurePosixPath(value)
    return not path.is_absolute() and not pathlib.PureWindowsPath(value).drive and "\\" not in value


def load_bindings(path):
    data = read_json(path)
    if data.get("schema") == 1 and "entries" in data:
        result = data
    else:
        entries = []
        for plant in data["plants"]:
            entries.append({"group": "plants", "id": plant["seedType"], "prefab": plant["preview"]["prefab"],
                "spriteRendererFileId": None, "unsupportedReason": None, "sourceBinding": plant["preview"]})
        for zombie in data["zombies"]:
            card = zombie["cardPortrait"]
            selected = card["selected"] if card else None
            reason = None if selected else "composite_source_card_not_converted" if card else "source_almanac_card_absent"
            entries.append({"group": "zombies", "id": zombie["theZombieType"],
                "prefab": card["sourcePrefab"] if selected else None,
                "spriteRendererFileId": selected["renderer"]["fileId"] if selected else None,
                "unsupportedReason": reason, "sourceBinding": {"runtime": zombie["runtime"],
                    "cardComponentId": card["cardComponentId"] if card else None,
                    "cardGameObjectId": card["cardGameObjectId"] if card else None,
                    "spriteGuid": selected["renderer"]["spriteGuid"] if selected else None}})
        result = {"schema": 1, "sourceBinarySha256": data["sourceBinarySha256"], "entries": entries}
    seen = set()
    for row in result["entries"]:
        key = row["group"], row["id"]
        if row["group"] not in ("plants", "zombies") or type(row["id"]) is not int or not 0 <= row["id"] < 65535 or key in seen:
            raise ValueError("invalid/duplicate source portrait identity: " + str(key))
        if row["prefab"] is not None and (not portable(row["prefab"]) or ".." in pathlib.PurePosixPath(row["prefab"]).parts):
            raise ValueError("portrait source prefab must stay inside original Assets")
        seen.add(key)
    result["entries"] = sorted(result["entries"], key=lambda row: (row["group"], row["id"]))
    return result


def guid_index(assets):
    # Read only metadata headers once. Reusing this lookup avoids hundreds of
    # recursive GUID searches in the individual source conversion calls.
    result = {}
    for meta in sorted(assets.rglob("*.meta")):
        with meta.open(encoding="utf-8-sig") as file:
            header = file.read(256)
        match = re.search(r"^guid: ([0-9a-f]{32})$", header, re.M)
        if match:
            if match[1] in result:
                raise ValueError("ambiguous original GUID: " + match[1])
            result[match[1]] = meta.with_suffix("")
    return result


def check_package(package, folder, assets, source_hashes):
    if package["schema"] != 1 or not package["static"] or package["clips"] or package["controller"]["states"] or len(package["sprites"]) != 1:
        raise ValueError("portrait must be exactly one static source sprite")
    if package["unusedSpriteBonesExplicitlyAllowed"] or package["nonRenderingComponents"] or package["deferredComponents"]:
        raise ValueError("portrait cannot silently retain ignored rendering/gameplay components")
    for source in package["sources"]:
        relative = source["path"]
        if not portable(relative) or ".." in pathlib.PurePosixPath(relative).parts:
            raise ValueError("invalid source provenance path")
        if relative not in source_hashes:
            source_hashes[relative] = digest(assets / relative)
        if source_hashes[relative] != source["sha256"]:
            raise ValueError("source provenance SHA mismatch: " + relative)
    bounds = package["visualBounds"]
    if not all(math.isfinite(v) for v in bounds.values()) or bounds["minX"] >= bounds["maxX"] or bounds["minY"] >= bounds["maxY"]:
        raise ValueError("invalid actual transformed portrait bounds")
    nodes = package["nodes"]
    if len({node["path"] for node in nodes}) != len(nodes):
        raise ValueError("duplicate portrait Transform path")
    for index, node in enumerate(nodes):
        current = index
        visited = set()
        while current >= 0:
            if current >= len(nodes) or current in visited or not nodes[current]["active"]:
                raise ValueError("invalid/inactive selected portrait ancestry")
            visited.add(current)
            current = nodes[current]["parent"]
        q = node["rotation"]
        if q["x"] or q["y"] or not all(math.isfinite(v) for field in ("position", "scale", "rotation") for v in node[field].values()):
            raise ValueError("unsupported/nonfinite visible portrait Transform")
    for item in package["spriteVariants"].values():
        if item["hasBoneMetadata"] or not portable(item["texture"]):
            raise ValueError("portrait has unsupported bones or a nonportable texture")
        texture = (folder / item["texture"]).resolve()
        original_png_hashes = {row["sha256"] for row in package["sources"] if row["path"].lower().endswith(".png")}
        if digest(texture) not in original_png_hashes:
            raise ValueError("portrait PNG bytes differ from original source provenance")
        with texture.open("rb") as file:
            header = file.read(24)
        if header[:8] != b"\x89PNG\r\n\x1a\n":
            raise ValueError("portrait texture is not PNG")
        width, height = struct.unpack(">II", header[16:24])
        rect = item["textureRect"]
        if rect["width"] <= 0 or rect["height"] <= 0 or rect["x"] < -0.001 or rect["yTop"] < -0.001 or rect["x"] + rect["width"] > width+0.001 or rect["yTop"] + rect["height"] > height+0.001:
            raise ValueError("portrait sprite rectangle is outside the actual PNG")
        mesh = item["mesh"]
        if not mesh["indices"] or len(mesh["indices"]) % 3 or any(type(i) is not int or i < 0 or i >= len(mesh["vertices"]) for i in mesh["indices"]):
            raise ValueError("invalid portrait source triangle indices")
        if any(not all(math.isfinite(vertex[k]) for k in ("x", "y", "z", "u", "v")) or not -0.001 <= vertex["u"] <= 1.001 or not -0.001 <= vertex["v"] <= 1.001 for vertex in mesh["vertices"]):
            raise ValueError("invalid portrait vertex/UV")
    if not package["sprites"][0]["enabled"]:
        raise ValueError("selected UI portrait renderer is disabled")


def export(source, bindings_path, output, scratch):
    assets = source / "assetripper/extracted/AssetRipper_export_20261112_215914/ExportedProject/Assets"
    bindings = load_bindings(bindings_path)
    if digest(source / "GameAssembly.dll") != bindings["sourceBinarySha256"]:
        raise ValueError("portrait bindings refer to another original GameAssembly")
    if output == assets or assets in output.parents:
        raise ValueError("refusing to write portrait outputs inside original source Assets")
    original_almanac = {"plants": ("LawnStrings.json", "plants", "seedType"), "zombies": ("ZombieStrings.json", "zombies", "theZombieType")}
    for group, (filename, field, id_field) in original_almanac.items():
        expected = {row[id_field] for row in read_json(assets / "Resources" / filename)[field]}
        actual = {row["id"] for row in bindings["entries"] if row["group"] == group}
        if actual != expected:
            raise ValueError("portrait bindings differ from the complete original " + group + " almanac ID set")
    guids = guid_index(assets)
    output.mkdir(parents=True, exist_ok=True)
    (output / "textures").mkdir(exist_ok=True)
    scratch.mkdir(parents=True, exist_ok=True)
    manifest = {"schema": 1, "staticOnly": True, "sourceBinarySha256": bindings["sourceBinarySha256"],
        "animationSchema": 1, "groups": {"plants": {}, "zombies": {}}, "textures": {},
        "validation": "Source conversion/structure only. Native UI rendering is verified separately."}
    source_hashes = {}
    with tempfile.TemporaryDirectory(prefix="portrait-export05-", dir=scratch) as temporary:
        stage = pathlib.Path(temporary).resolve()
        if scratch.resolve() not in stage.parents:
            raise ValueError("portrait scratch path escaped its owned directory")
        for number, binding in enumerate(bindings["entries"]):
            group, ident = binding["group"], binding["id"]
            record = {"id": ident, "status": "unsupported", "publicAccepted": False,
                "package": None, "packageSha256": None, "reason": binding["unsupportedReason"]}
            manifest["groups"][group][str(ident)] = record
            if binding["unsupportedReason"]:
                continue
            relative = pathlib.PurePosixPath(group) / str(ident)
            staged = stage / relative
            export_animation.export(assets, binding["prefab"], staged, guid_lookup=guids,
                sprite_renderer_file_id=binding["spriteRendererFileId"])
            package = read_json(staged / "animation.json")
            check_package(package, staged, assets, source_hashes)
            texture_paths = {}
            for image in sorted((staged / "textures").glob("*.png")):
                sha = digest(image)
                destination = output / "textures" / (sha + ".png")
                if destination.exists():
                    if digest(destination) != sha:
                        raise ValueError("existing shared portrait texture SHA mismatch")
                else:
                    shutil.copyfile(image, destination)
                shared = "../../textures/" + destination.name
                texture_paths["textures/" + image.name] = shared
                manifest["textures"]["textures/" + destination.name] = {"sha256": sha, "bytes": image.stat().st_size}
            for sprite in list(package["spriteVariants"].values()) + package["sprites"]:
                sprite["texture"] = texture_paths[sprite["texture"]]
            package_path = output / relative / "animation.json"
            write_json(package_path, package)
            check_package(package, package_path.parent, assets, source_hashes)
            record.update(status="ready", publicAccepted=True, package=(relative / "animation.json").as_posix(),
                packageSha256=digest(package_path), reason=None, visualBounds=package["visualBounds"],
                sourcePrefab=binding["prefab"], sourceSpriteRendererFileId=binding["spriteRendererFileId"])
            if number % 50 == 0:
                print("portrait export", number, group, ident, flush=True)
    manifest["counts"] = {group: {"total": len(records), "ready": sum(r["publicAccepted"] for r in records.values()),
        "unsupported": sum(not r["publicAccepted"] for r in records.values())} for group, records in manifest["groups"].items()}
    manifest["textureCount"] = len(manifest["textures"])
    manifest["textureBytes"] = sum(row["bytes"] for row in manifest["textures"].values())
    write_json(output / "bindings.json", bindings)
    write_json(output / "manifest.json", manifest)
    validate(output, assets)
    return manifest


def validate(output, assets, assets41=None):
    manifest = read_json(output / "manifest.json")
    bindings = load_bindings(output / "bindings.json")
    expected_files = {"manifest.json", "bindings.json"}
    source_hashes = {}
    for group, records in manifest["groups"].items():
        expected_ids = {str(row["id"]) for row in bindings["entries"] if row["group"] == group}
        if set(records) != expected_ids:
            raise ValueError("portrait manifest dropped or reassigned a source ID")
        for key, record in records.items():
            binding = next(row for row in bindings["entries"] if row["group"] == group and row["id"] == record["id"])
            if str(record["id"]) != key or not 0 <= record["id"] < 65535:
                raise ValueError("noncanonical portrait ID")
            if record["status"] != "ready":
                if record["publicAccepted"] or record["package"] is not None or not record["reason"]:
                    raise ValueError("unsupported portrait was exposed as accepted")
                continue
            relative = record["package"]
            if not record["publicAccepted"] or not portable(relative) or ".." in pathlib.PurePosixPath(relative).parts:
                raise ValueError("invalid ready portrait package")
            package_path = output / relative
            if digest(package_path) != record["packageSha256"]:
                raise ValueError("portrait package SHA mismatch")
            package = read_json(package_path)
            if package["sourcePrefab"] != binding["prefab"] or binding["unsupportedReason"] is not None:
                raise ValueError("portrait package source does not match its verified binding")
            if binding["spriteRendererFileId"] is not None:
                if package.get("uiPortraitExtraction", {}).get("spriteRendererFileId") != binding["spriteRendererFileId"] or package["sprites"][0]["guid"] != binding["sourceBinding"]["spriteGuid"]:
                    raise ValueError("zombie portrait selected the wrong original renderer/sprite")
            source41 = binding.get("sourceVersion") == "4.1"
            if source41 != (record.get("sourceVersion") == "4.1") or source41 and assets41 is None:
                raise ValueError("portrait source version/assets differ")
            cache = source_hashes.setdefault("4.1" if source41 else "reference231", {})
            check_package(package, package_path.parent, assets41 if source41 else assets, cache)
            for item in package["spriteVariants"].values():
                resolved = (package_path.parent / item["texture"]).resolve()
                if output.resolve() not in resolved.parents:
                    raise ValueError("portrait texture reference escaped the approved package root")
            expected_files.add(relative)
    for relative, data in manifest["textures"].items():
        if not portable(relative) or ".." in pathlib.PurePosixPath(relative).parts or digest(output / relative) != data["sha256"]:
            raise ValueError("invalid shared portrait texture reference/SHA")
        expected_files.add(relative)
    actual_files = {path.relative_to(output).as_posix() for path in output.rglob("*") if path.is_file()}
    if actual_files != expected_files:
        raise ValueError("portrait root contains missing/unexpected files")
    if sum(len(records) for records in manifest["groups"].values()) != len(bindings["entries"]):
        raise ValueError("portrait manifest dropped source bindings")


def materialize_primary_inputs(output, baseline, manifest, copy):
    """Keep exact retained cards and only texture proofs actually consumed by ready cards."""
    output, baseline = output.resolve(), baseline.resolve()
    textures = {}
    proofs = {(p["sha256"], p["bytes"]): p for p in manifest["textures"].values()}
    for group in manifest["groups"].values():
        for record in group.values():
            if record["status"] != "ready":
                continue
            relative = record["package"]
            if not portable(relative) or ".." in pathlib.PurePosixPath(relative).parts:
                raise ValueError("retained portrait package escapes")
            package_path = output / relative
            if not package_path.exists():
                source = baseline / relative
                if digest(source) != record["packageSha256"]:
                    raise ValueError("retained portrait package SHA differs")
                copy(source, relative)
            package = read_json(package_path)
            for sprite in list(package["spriteVariants"].values()) + package["sprites"]:
                texture = (package_path.parent / sprite["texture"]).resolve()
                if output not in texture.parents:
                    raise ValueError("retained portrait texture escapes")
                path = texture.relative_to(output).as_posix()
                proof = manifest["textures"].get(path)
                if proof is None:
                    # The native exporter already accepts exact byte aliases of
                    # a primary texture proof; retained cards use short names.
                    source = texture if texture.exists() else baseline / path
                    proof = proofs.get((digest(source), source.stat().st_size))
                    if proof is None:
                        raise ValueError("retained portrait texture lacks its original proof: " + path)
                if not texture.exists():
                    source = baseline / path
                    if digest(source) != proof["sha256"] or source.stat().st_size != proof["bytes"]:
                        raise ValueError("retained portrait texture SHA/bytes differs")
                    copy(source, path)
                textures[path] = proof
    manifest["textures"] = textures
    manifest["textureCount"] = len(textures)
    manifest["textureBytes"] = sum(proof["bytes"] for proof in textures.values())


def validate_source41_zombie_fallback(package, package_path, kind, source_row, assets41, source_hashes, native_profile):
    """Full runtime model preview, independently of the strict static-card codec."""
    candidates=source_row["assets"]["loader"]["exportedCandidates"]
    if len(candidates)!=1 or package["sourcePrefab"]!=candidates[0]["path"] or digest(assets41/candidates[0]["path"])!=candidates[0]["sha256"]:
        raise ValueError("source41 Zombie preview loader identity differs")
    # Use the same immutable own-model identity as NativeZombieVisuals::EnsurePreview.
    # Its per-kind ValidateNpcPackage41 proof still runs in the native bake.
    if (native_profile is None or package_path.parent.name != native_profile["package"] or
            package["sourcePrefab"] != native_profile["prefab"] or digest(package_path) != native_profile["sha256"] or
            len(package.get("sourceUnboundBindings", [])) != native_profile["unbound"]):
        raise ValueError("source41 Zombie native model identity differs: " + str(kind))
    if (package["schema"] != 1 or package["omittedInactiveNodes"] or not package["sprites"] or
            (package["ignoredBindings"] and not native_profile["sourceBindingsDeferred"])):
        raise ValueError("source41 Zombie fallback is incomplete")
    if native_profile.get("snow"):
        audit = package["sourceUnboundHierarchyProof"]["startupHierarchyAudit"]["audit"]
        if (audit["schema"] != 2 or audit["sourceKind"] != kind or
                audit["sourcePrefab"] != package["sourcePrefab"] or
                audit["source41SnowStartup"]["profile"] != "source41-Snow3-fixed-health-ui-and-data-only-classification" or
                package["sourceUnboundBindings"][0]["path"] != "Zombie_body/FlagHand"):
            raise ValueError("source41 Snow startup identity differs")
    for item in package["sources"]:
        relative=item["path"]
        if not portable(relative) or ".." in pathlib.PurePosixPath(relative).parts:
            raise ValueError("source41 Zombie fallback provenance escapes")
        if relative not in source_hashes:source_hashes[relative]=digest(assets41/relative)
        if source_hashes[relative]!=item["sha256"]:raise ValueError("source41 Zombie fallback source SHA differs")
    pngs={r["sha256"]for r in package["sources"]if r["path"].lower().endswith(".png")}
    for sprite in package["spriteVariants"].values():
        relative=sprite["texture"]
        if not portable(relative) or ".." in pathlib.PurePosixPath(relative).parts or digest(package_path.parent/relative)not in pngs:
            raise ValueError("source41 Zombie fallback texture source differs")
    if not all(math.isfinite(v)for v in package["visualBounds"].values()):raise ValueError("source41 Zombie fallback bounds invalid")


def merge_admitted41(repo, assets41, catalog41, output, pilot_root=None, resume_verified=False):
    """Prepare an overlay of exact static previews for the admitted native cohort."""
    repo, assets41, output = map(lambda p: pathlib.Path(p).resolve(), (repo, assets41, output))
    pilot = pathlib.Path(pilot_root).resolve() if pilot_root else repo / "assets/fusion/pilot"
    baseline = repo / "assets/fusion/almanac/portraits"
    if output == baseline or baseline in output.parents or assets41 == output or assets41 in output.parents:
        raise ValueError("merged portraits require an independent output directory")
    if output.exists() and any(output.iterdir()):
        if not resume_verified or (output / "manifest.json").exists() or (output / "bindings.json").exists():
            raise ValueError("merged portrait overlay must be fresh or an explicitly resumed incomplete preparation")
    cohort_path = repo / "assets/fusion/catalog/FusionSource41CohortData.inc"
    cohort = cohort_path.read_text(encoding="utf-8-sig")
    def block(text, name):
        return text.split(name + "[] = {", 1)[1].split("\n};", 1)[0]
    plants = [int(v) for v in re.findall(r"^\s*\{(\d+),", block(cohort, "kFusionSource41FirstAlmanac"), re.M)]
    zombies = [int(v) for v in re.findall(r"^\s*\{(\d+),", block(cohort, "kFusionSource41FirstZombieAlmanac"), re.M)]
    visual_path = repo / "Lawn/Fusion/FusionNativeVisual.cpp"
    visual = visual_path.read_text(encoding="utf-8-sig")
    constants = {name: int(value) for name, value in re.findall(r"\b(k\w+)\s*=\s*(\d+)\b", visual)}
    mapping = {}
    for key, runtime, preview in re.findall(r'PlantPackage\{\s*(\w+),\s*"([^"]+)",\s*"([^"]+)"(?:,\s*(?:true|false))?\s*\}', visual):
        kind = int(key) if key.isdecimal() else constants[key]
        if kind in mapping:
            raise ValueError("duplicate native PlantPackage identity")
        mapping[kind] = runtime, preview
    catalog = {row["id"]: row for row in read_json(pathlib.Path(catalog41))}
    manifest, bindings = read_json(baseline / "manifest.json"), load_bindings(baseline / "bindings.json")
    bound = {(row["group"], row["id"]): row for row in bindings["entries"]}
    reference = (repo / "assets/fusion/catalog/FusionCatalogData.inc").read_text(encoding="utf-8-sig")
    orders = {}
    # Match CatalogRegistry: retain the reference prefix, then append each new
    # source almanac record once in its sorted source order. Actor-only IDs and
    # historical admission append arrays are not the current book enumeration.
    for group, table, source_ids in (("plants", "kFusionPlantAlmanac", plants),
                                     ("zombies", "kFusionZombieAlmanac", zombies)):
        legacy = [int(v) for v in re.findall(r"^\s*\{(\d+),", block(reference, table), re.M)]
        if source_ids != sorted(set(source_ids)) or len(set(legacy)) != len(legacy):
            raise ValueError("native portrait catalog IDs are not unique/sorted")
        legacy_ids = set(legacy)
        orders[group] = legacy + [kind for kind in source_ids if kind not in legacy_ids]
        baseline_ids = set(manifest["groups"][group])
        if len(set(orders[group])) != len(orders[group]) or not set(map(str, legacy)).issubset(baseline_ids) or not baseline_ids.issubset(set(map(str, orders[group]))):
            raise ValueError("legacy portrait dense prefix or source IDs differ")
    native_profiles_path = repo / "Lawn/Fusion/FusionSourceNpc41Visual.h"
    native_profiles = {}
    profile_pattern = r'^\s*\{(\d+),"([^"\n]+)","([^"\n]+)","([0-9a-f]{64})",(\d+)(?:,(true|false))?(?:,(true|false))?\},?\s*$'
    for match in re.finditer(profile_pattern, native_profiles_path.read_text(encoding="utf-8-sig"), re.M):
        kind = int(match[1])
        if kind in native_profiles:
            raise ValueError("duplicate native Zombie model identity")
        native_profiles[kind] = {"package": match[2], "prefab": match[3], "sha256": match[4],
                                 "unbound": int(match[5]), "sourceBindingsDeferred": match[7] == "true"}
    zombie_visual = (repo / "Lawn/Fusion/FusionNativeZombieVisual.cpp").read_text(encoding="utf-8-sig")
    snow_validation = zombie_visual.split("void ValidateSnowPackage41(", 1)[1].split("struct ZombiePreviewModel", 1)[0]
    snow_hashes = re.findall(r'"([0-9a-f]{64})"', snow_validation)
    snow_prefabs = re.findall(r'"(Resources/[^"\n]+\.prefab)"',
                              zombie_visual.split("const char* SnowPrefab41(", 1)[1].split("const char* PackageName", 1)[0])
    if len(snow_hashes) != 3 or len(snow_prefabs) != 3:
        raise ValueError("native Snow model table shape differs")
    for kind, sha, prefab in zip((55, 84, 85), snow_hashes, snow_prefabs):
        if kind in native_profiles:
            raise ValueError("duplicate native Snow model identity")
        native_profiles[kind] = {"package": "zombie-source41-" + str(kind), "prefab": prefab,
                                 "sha256": sha, "unbound": 1, "sourceBindingsDeferred": False, "snow": True}
    zombie_catalog = {row["id"]: row for row in read_json(pathlib.Path(catalog41).with_name("zombies.json"))}
    retained_path = repo / "tools/fusion/reference/retained-npc-visuals-4.1.json"
    retained = {row["kind"]: row for row in read_json(retained_path)["entries"]} if retained_path.exists() else {}
    source_hashes, copies, models = {}, [], []
    # Check every NPC input before the expensive static-preview preparation.
    for kind in zombies:
        if kind in retained:
            continue
        package_path = pilot / ("zombie-source41-" + str(kind)) / "animation.json"
        validate_source41_zombie_fallback(read_json(package_path), package_path, kind,
                                         zombie_catalog[kind], assets41, source_hashes, native_profiles.get(kind))
    output.mkdir(parents=True, exist_ok=True)
    copied_paths = set()
    def copied(source, relative):
        destination = output / relative
        destination.parent.mkdir(parents=True, exist_ok=True)
        source_sha = digest(source)
        if destination.exists():
            if (not resume_verified and relative not in copied_paths) or not destination.is_file() or digest(destination) != source_sha:
                raise ValueError("resumed portrait bytes differ: " + relative)
        else:
            shutil.copyfile(source, destination)
        if source_sha != digest(destination):
            raise ValueError("portrait copy bytes changed")
        copies.append({"source": str(source), "destination": "assets/fusion/almanac/portraits/" + relative,
                       "sha256": source_sha, "bytes": destination.stat().st_size})
        copied_paths.add(relative)
    for kind in plants:
        if kind not in mapping or kind not in catalog:
            raise ValueError("admitted plant has no actual native/source preview binding: " + str(kind))
        package_path = pilot / mapping[kind][1] / "animation.json"
        package = read_json(package_path)
        loader = catalog[kind]["assets"]["loader"]["preview"]
        if package["sourcePrefab"] != loader["prefab"] or digest(assets41 / loader["prefab"]) != loader["sha256"]:
            raise ValueError("admitted preview source loader identity differs")
        if package["ignoredBindings"] or package["omittedInactiveNodes"]:
            raise ValueError("admitted preview has omitted nodes or curves")
        check_package(package, package_path.parent, assets41, source_hashes)
        relative = "plants/" + str(kind) + "/animation.json"
        textures = {item["texture"] for item in package["spriteVariants"].values()} | {item["texture"] for item in package["sprites"]}
        redirects = {}
        for texture in sorted(textures):
            if not portable(texture) or ".." in pathlib.PurePosixPath(texture).parts:
                raise ValueError("admitted preview texture must be local")
            source = package_path.parent / texture
            sha = digest(source)
            target = "textures/" + sha + ".png"
            copied(source, target)
            manifest["textures"][target] = {"sha256": sha, "bytes": source.stat().st_size}
            redirects[texture] = "../../" + target
        for sprite in list(package["spriteVariants"].values()) + package["sprites"]:
            sprite["texture"] = redirects[sprite["texture"]]
        data = (json.dumps(package, ensure_ascii=False, indent=2, sort_keys=True, allow_nan=False) + "\n").encode("utf-8")
        destination = output / relative
        destination.parent.mkdir(parents=True, exist_ok=True)
        if destination.exists():
            if not resume_verified or destination.read_bytes() != data:
                raise ValueError("resumed derived portrait package differs")
        else:
            destination.write_bytes(data)
        manifest["groups"]["plants"][str(kind)] = {"id": kind, "status": "ready", "publicAccepted": True,
            "package": relative, "packageSha256": digest(destination), "reason": None,
            "visualBounds": package["visualBounds"], "sourcePrefab": loader["prefab"], "sourceSpriteRendererFileId": None,
            "sourceVersion": "4.1"}
        bound["plants", kind] = {"group": "plants", "id": kind, "prefab": loader["prefab"],
            "spriteRendererFileId": None, "unsupportedReason": None, "sourceVersion": "4.1", "sourceBinding": loader}
        models.append({"kind": kind, "package": mapping[kind][1], "sha256": digest(package_path)})
    for kind in zombies:
        if kind in retained:
            row=retained[kind]
            old_model=repo/"assets/fusion/pilot"/row["package"]/"animation.json"
            if not portable(row["package"]) or ".." in pathlib.PurePosixPath(row["package"]).parts or digest(old_model)!=row["modelSha256"]:
                raise ValueError("retained native NPC preview identity differs")
            if str(kind)not in manifest["groups"]["zombies"]:
                proof={"sourcePrefab":read_json(old_model)["sourcePrefab"],"model":"pilot/"+row["package"]+"/animation.json","modelSha256":row["modelSha256"]}
                manifest["groups"]["zombies"][str(kind)]={"id":kind,"status":"unsupported","publicAccepted":False,"package":None,"packageSha256":None,"reason":"retained_native_model_preview","sourceVersion":"reference231","sourceModelFallback":proof}
                bound["zombies",kind]={"group":"zombies","id":kind,"prefab":None,"spriteRendererFileId":None,"unsupportedReason":"retained_native_model_preview","sourceVersion":"reference231","sourceBinding":proof}
            continue
        package_path = pilot / ("zombie-source41-" + str(kind)) / "animation.json"
        package = read_json(package_path)
        validate_source41_zombie_fallback(package,package_path,kind,zombie_catalog[kind],assets41,source_hashes,native_profiles.get(kind))
        proof = {"sourcePrefab": package["sourcePrefab"], "model": "pilot/zombie-source41-" + str(kind) + "/animation.json", "modelSha256": digest(package_path)}
        manifest["groups"]["zombies"][str(kind)] = {"id": kind, "status": "unsupported", "publicAccepted": False,
            "package": None, "packageSha256": None, "reason": "admitted_source41_model_preview", "sourceVersion": "4.1", "sourceModelFallback": proof}
        bound["zombies", kind] = {"group": "zombies", "id": kind, "prefab": None, "spriteRendererFileId": None,
            "unsupportedReason": "admitted_source41_model_preview", "sourceVersion": "4.1", "sourceBinding": proof}
    for group in orders:
        if set(map(str, orders[group])) != set(manifest["groups"][group]):
            raise ValueError("merged portrait catalog coverage differs")
    bindings["entries"] = [bound[group, kind] for group in ("plants", "zombies") for kind in orders[group]]
    manifest["catalogOrder"] = orders
    manifest["source41Projection"] = {"cohortSha256": digest(cohort_path), "nativePackageTableSha256": digest(visual_path),
        "sourceCatalogSha256": digest(pathlib.Path(catalog41)), "plants": models, "zombies": zombies}
    manifest["source41Projection"]["nativeNpcModelTableSha256"] = digest(native_profiles_path)
    manifest["source41Projection"]["retainedNativeVisuals"]=[retained[k] for k in zombies if k in retained]
    manifest["counts"] = {group: {"total": len(rows), "ready": sum(r["publicAccepted"] for r in rows.values()),
        "unsupported": sum(not r["publicAccepted"] for r in rows.values())} for group, rows in manifest["groups"].items()}
    materialize_primary_inputs(output, baseline, manifest, copied)
    write_json(output / "bindings.json", bindings)
    write_json(output / "manifest.json", manifest)
    return {"manifest": manifest, "copies": copies, "verifiedSourceFiles": len(source_hashes)}


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source", type=pathlib.Path)
    parser.add_argument("--merge-admitted41", action="store_true")
    parser.add_argument("--resume-verified", action="store_true", help="Reuse only identical files from an incomplete merge preparation")
    parser.add_argument("--repo", type=pathlib.Path, default=pathlib.Path(__file__).resolve().parents[2])
    parser.add_argument("--assets41", type=pathlib.Path)
    parser.add_argument("--catalog41", type=pathlib.Path)
    parser.add_argument("--pilot-root", type=pathlib.Path)
    parser.add_argument("--bindings", type=pathlib.Path, default=pathlib.Path("work/fusion/art-inventory04.manifest.json"))
    parser.add_argument("--output", type=pathlib.Path, default=pathlib.Path("assets/fusion/almanac/portraits"))
    parser.add_argument("--scratch", type=pathlib.Path, default=pathlib.Path("work/fusion/portrait-export05.stage"))
    parser.add_argument("--validate-only", action="store_true")
    args = parser.parse_args()
    if args.merge_admitted41:
        if not args.assets41 or not args.catalog41:
            parser.error("--merge-admitted41 requires --assets41 and --catalog41")
        result = merge_admitted41(args.repo, args.assets41, args.catalog41, args.output, args.pilot_root, args.resume_verified)
        print(json.dumps({"status": "Prepared; native rebake pending", "counts": result["manifest"]["counts"], "verifiedSourceFiles": result["verifiedSourceFiles"]}))
        sys.exit(0)
    if args.source is None:
        parser.error("--source is required for legacy source export/validation")
    source, output = args.source.resolve(), args.output.resolve()
    if args.validate_only:
        validate(output, source / "assetripper/extracted/AssetRipper_export_20261112_215914/ExportedProject/Assets", args.assets41)
        print("portrait validation Passed")
    else:
        result = export(source, args.bindings.resolve(), output, args.scratch.resolve())
        print(json.dumps({"status": "Passed", "counts": result["counts"], "textures": result["textureCount"], "bytes": result["textureBytes"]}, sort_keys=True))
