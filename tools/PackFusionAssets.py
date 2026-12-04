"""Lossless runtime packaging: gzip model documents and share identical PNGs.

Source files stay untouched. Requires the compact asset reader in the game.
"""
from __future__ import annotations

import argparse
import gzip
import hashlib
import json
import os
from pathlib import Path
import shutil
import tempfile


def check_executable(path: Path) -> None:
    data = path.read_bytes()
    if not data.startswith(b'MZ') or b'PvZCoop/FusionCompactAssetFormat/1' not in data:
        raise ValueError('This executable cannot load compact Fusion assets. Rebuild the game first.')


def sha256(path: Path) -> str:
    digest = hashlib.sha256()
    with path.open('rb') as stream:
        for block in iter(lambda: stream.read(1024 * 1024), b''):
            digest.update(block)
    return digest.hexdigest()


def pack(source: Path, output: Path) -> dict:
    if source.is_symlink() or getattr(source.lstat(), 'st_file_attributes', 0) & 0x400:
        raise ValueError('Linked source asset tree is not supported.')
    source = source.resolve(strict=True)
    output = output.resolve()
    if not source.is_dir() or output == source or source in output.parents:
        raise ValueError('Output must be outside the source asset directory.')
    if output.exists():
        raise FileExistsError(f'Choose a new output directory: {output}')
    if (source / 'compact-assets.json').exists() or (source / 'shared-textures').exists():
        raise ValueError('Input must be the original, unpacked asset tree.')
    files = []
    groups: dict[str, list[Path]] = {}
    texture_names: set[str] = set()
    portrait_names: set[str] = set()
    for directory, directories, names in os.walk(source, followlinks=False):
        base = Path(directory)
        for name in directories:
            path = base / name
            if name.casefold() in {'remote', 'languages'}:
                raise ValueError(f'Remote language content cannot be bundled: {path.relative_to(source)}')
            if path.is_symlink() or getattr(path.lstat(), 'st_file_attributes', 0) & 0x400:
                raise ValueError(f'Linked source directory: {base / name}')
        for name in names:
            path = base / name
            if path.is_symlink() or getattr(path.lstat(), 'st_file_attributes', 0) & 0x400:
                raise ValueError(f'Linked source file: {path}')
            relative = path.relative_to(source)
            if any(part.casefold() in {'remote', 'languages'} for part in relative.parts):
                raise ValueError(f'Remote language content cannot be bundled: {relative}')
            files.append((path, relative, path.stat().st_size))
            if relative.parts[:3] == ('almanac', 'portraits', 'textures') and len(relative.parts) == 4:
                portrait_names.add(name.casefold())
            if len(relative.parts) == 4 and relative.parts[0] == 'pilot' and relative.parts[2] == 'textures':
                texture_names.add(name.casefold())
            if (len(relative.parts) == 4 and relative.parts[0] == 'pilot'
                    and relative.parts[2] == 'textures' and path.suffix.lower() == '.png'):
                groups.setdefault(name.casefold(), []).append(path)
    # Windows filename comparison is case insensitive. A collision with
    # different bytes stays local; the reader always prefers the local file.
    shared: dict[Path, Path] = {}
    shared_hashes: dict[str, str] = {}
    candidates: dict[str, Path] = {}
    for index, paths in enumerate(groups.values(), 1):
        stem = paths[0].stem.casefold()
        related_stems = {stem, '_' + stem, stem + '_'}
        if stem.startswith('_'):
            related_stems.add(stem[1:])
        if stem.endswith('_'):
            related_stems.add(stem[:-1])
        # A shared folder must not introduce ImageLib alpha/decoder siblings
        # which were in separate source folders, nor hide an existing sibling.
        siblings = {base + extension for base in related_stems
                    for extension in ('.png', '.tga', '.jpg', '.gif', '.j2k', '.jp2')}
        siblings.discard(paths[0].name.casefold())
        if texture_names & siblings:
            continue
        sizes = {path.stat().st_size for path in paths}
        if len(sizes) != 1:
            continue
        hashes = {sha256(path) for path in paths}
        if len(hashes) != 1:
            continue
        canonical = paths[0]
        digest = hashes.pop()
        if len(paths) > 1:
            shared_hashes[canonical.name] = digest
            for path in paths:
                shared[path] = canonical
            candidates[digest] = canonical
        else:
            candidates.setdefault(digest, canonical)
        if index % 200 == 0:
            print(f'Checked texture groups {index}/{len(groups)}', flush=True)
    # Portrait exports use full SHA filenames for some of the very same PNGs
    # already pooled under pilot filenames. Preserve both logical identities.
    aliases: dict[str, str] = {}
    for path, relative, _ in files:
        if (len(relative.parts) != 4 or relative.parts[:3] != ('almanac', 'portraits', 'textures')
                or path.suffix != '.png' or len(path.stem) != 64
                or any(c not in '0123456789abcdef' for c in path.stem)):
            continue
        siblings = {'_' + path.name, path.stem + '_.png'} | {
            path.stem + extension for extension in ('.tga', '.jpg', '.gif', '.j2k', '.jp2')}
        if portrait_names & siblings:
            continue
        digest = sha256(path)
        if digest in candidates:
            canonical = candidates[digest]
            shared_hashes[canonical.name] = digest
            for original_path in groups[canonical.name.casefold()]:
                shared[original_path] = canonical
            shared[path] = canonical
            aliases[relative.as_posix()] = canonical.name
    output.mkdir(parents=True)
    before_bytes = sum(size for _, _, size in files)
    after_bytes = 0
    model_count = 0
    shared_copies = 0
    written: set[Path] = set()
    for index, (path, relative, size) in enumerate(files, 1):
        if path in shared:
            canonical = shared[path]
            target = output / 'shared-textures' / canonical.name
            # Keep source-relative directories for code which checks package
            # directories; the absent leaf resolves through the shared pool.
            (output / relative).parent.mkdir(parents=True, exist_ok=True)
            if target not in written:
                target.parent.mkdir(parents=True, exist_ok=True)
                shutil.copyfile(canonical, target)
                if sha256(target) != shared_hashes[canonical.name]:
                    raise ValueError(f'Texture copy verification failed: {relative}')
                written.add(target)
                after_bytes += target.stat().st_size
            else:
                shared_copies += 1
        elif len(relative.parts) == 3 and relative.parts[0] == 'pilot' and relative.name == 'animation.json':
            original = path.read_bytes()
            target = output / (str(relative) + '.gz')
            target.parent.mkdir(parents=True, exist_ok=True)
            encoded = gzip.compress(original, compresslevel=6, mtime=0)
            if gzip.decompress(encoded) != original:
                raise ValueError(f'Model round-trip verification failed: {relative}')
            target.write_bytes(encoded)
            after_bytes += len(encoded)
            model_count += 1
        else:
            target = output / relative
            target.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(path, target)
            after_bytes += size
        if index % 500 == 0:
            print(f'Packed files {index}/{len(files)}', flush=True)
    result = {
        'schema': 1,
        'sourceFiles': len(files),
        'sourceBytes': before_bytes,
        'packedBytes': after_bytes,
        'gzipModels': model_count,
        'sharedTextures': len(shared_hashes),
        'sharedTextureFiles': sorted(shared_hashes, key=str.casefold),
        'textureAliases': aliases,
        'removedDuplicateCopies': shared_copies,
        'quality': 'byte-exact models after decompression; original PNG bytes',
    }
    (output / 'compact-assets.json').write_text(json.dumps(result, indent=2) + '\n', encoding='utf-8')
    print(json.dumps(result), flush=True)
    return result


def self_test() -> None:
    with tempfile.TemporaryDirectory(prefix='pvz-compact-assets-') as name:
        root = Path(name)
        source = root / 'source'
        for package in ('a', 'b', 'c'):
            folder = source / 'pilot' / package / 'textures'
            folder.mkdir(parents=True)
            (folder.parent / 'animation.json').write_bytes(b'{\r\n  "original": true\r\n}\n')
            (folder / 'shared.png').write_bytes(b'identical-original-png-bytes')
            (folder / 'conflict.png').write_bytes(package.encode())
            (folder / 'alpha.png').write_bytes(b'same-alpha-base')
            if package == 'a':
                (folder / '_alpha.png').write_bytes(b'alpha-companion')
        (source / 'catalog').mkdir()
        (source / 'catalog' / 'data.json').write_bytes(b'plain metadata')
        portrait = source / 'almanac/portraits/textures' / (sha256(source/'pilot/a/textures/shared.png') + '.png')
        portrait.parent.mkdir(parents=True)
        shutil.copyfile(source/'pilot/a/textures/shared.png', portrait)
        unique = source/'pilot/a/textures/unique.png'
        unique.write_bytes(b'one pilot copy plus one portrait copy')
        promoted_portrait = portrait.parent / (sha256(unique) + '.png')
        shutil.copyfile(unique, promoted_portrait)
        result = pack(source, root / 'packed')
        assert result['removedDuplicateCopies'] == 4
        assert result['textureAliases'] == {portrait.relative_to(source).as_posix(): 'shared.png', promoted_portrait.relative_to(source).as_posix(): 'unique.png'}
        assert not (root/'packed'/portrait.relative_to(source)).exists()
        assert not (root/'packed/pilot/a/textures/unique.png').exists()
        assert (root/'packed/shared-textures/unique.png').read_bytes() == unique.read_bytes()
        assert result['gzipModels'] == 3
        assert (root / 'packed/shared-textures/shared.png').read_bytes() == b'identical-original-png-bytes'
        for package in ('a', 'b', 'c'):
            assert (source / 'pilot' / package / 'animation.json').is_file()
            assert gzip.decompress((root / 'packed/pilot' / package / 'animation.json.gz').read_bytes()) == (source / 'pilot' / package / 'animation.json').read_bytes()
            assert (root / 'packed/pilot' / package / 'textures/conflict.png').read_bytes() == package.encode()
            assert not (root / 'packed/pilot' / package / 'textures/shared.png').exists()
            assert (root / 'packed/pilot' / package / 'textures/alpha.png').read_bytes() == b'same-alpha-base'
        assert (root / 'packed/catalog/data.json').read_bytes() == b'plain metadata'
        try:
            pack(source, root / 'packed')
        except FileExistsError:
            pass
        else:
            raise AssertionError('Existing outputs must not be overwritten.')
        (source / 'remote').mkdir()
        (source / 'remote/language.json').write_bytes(b'private remote language content')
        try:
            pack(source, root / 'forbidden')
        except ValueError:
            assert not (root / 'forbidden').exists()
        else:
            raise AssertionError('Remote content must not be bundled.')
    print('Compact asset packer self-test passed.')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source', type=Path)
    parser.add_argument('--output', type=Path)
    parser.add_argument('--self-test', action='store_true')
    parser.add_argument('--executable', type=Path, help='Verify compact format support in the matching game executable.')
    args = parser.parse_args()
    if args.self_test:
        self_test()
    else:
        if args.executable is not None:
            check_executable(args.executable)
            if args.source is None and args.output is None:
                print('Compact executable compatibility check passed.')
                raise SystemExit(0)
        if args.source is None or args.output is None:
            parser.error('--source and --output are required')
        pack(args.source, args.output)
