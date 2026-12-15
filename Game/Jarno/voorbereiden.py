"""Maak een aparte speelkopie en gebruik die opnieuw zolang de invoer gelijk blijft."""
import hashlib
import json
import os
from pathlib import Path
import shutil
import stat
import sys
import tempfile


def inventory(folder):
    # Vermijd het ophalen van bestanden die alleen in de cloud staan.
    pending = [folder]
    while pending:
        path = pending.pop()
        info = path.lstat()
        flags = getattr(info, "st_file_attributes", 0)
        if flags & (0x1000 | 0x40000 | 0x400000):
            raise ValueError(f"{path.name} staat alleen online. Kies een volledig lokaal project.")
        if getattr(info, "st_reparse_tag", 0) in (0xA0000003, 0xA000000C) or path.is_symlink():
            raise ValueError(f"De map bevat een koppeling bij {path.name}. Kies een gewone projectmap.")
        if stat.S_ISDIR(info.st_mode):
            pending.extend(sorted(path.iterdir(), reverse=True))
        elif stat.S_ISREG(info.st_mode):
            yield path, info


def prepare(source, template, home):
    source = source.resolve(strict=True)
    template = template.resolve(strict=True)
    if source.suffix.lower() != ".uproject":
        raise ValueError("Kies het .uproject-bestand van je eigen game.")
    descriptor = template / "MyProject.uproject"
    required = json.loads(descriptor.read_text(encoding="utf-8-sig"))["EngineAssociation"]
    version = json.loads(source.read_text(encoding="utf-8-sig")).get("EngineAssociation", "")
    if version and version[0].isdigit() and version != required:
        raise ValueError(f"Dit project gebruikt Unreal {version}. Kies je project voor {required}.")
    home = home.resolve()
    if home in source.parents or home.is_relative_to(source.parent):
        raise ValueError("Kies je originele project buiten de map met SPPR-speelkopieen.")
    home.mkdir(parents=True, exist_ok=True)
    signature = hashlib.sha256(os.fsencode(str(source)))
    files = []
    for base, folder in [(template, descriptor), (template, template / "Source"),
                         (source.parent, source.parent / "Config"), (source.parent, source.parent / "Content")]:
        for path, info in inventory(folder):
            rel = path.relative_to(base)
            if base == template and path.suffix not in (".uproject", ".h", ".cpp", ".cs"):
                continue
            signature.update(os.fsencode(rel) + b"\0")
            if base == template:
                signature.update(hashlib.sha256(path.read_bytes()).digest())
            else:
                signature.update(f"{info.st_size} {info.st_mtime_ns}\n".encode())
            files.append((path, rel, info.st_size))

    key = signature.hexdigest()[:16]
    dest = home / key
    if dest.exists():
        for _, rel, length in files:
            target = dest / "MyProject" / rel
            if not target.is_file() or target.stat().st_size != length:
                raise ValueError(f"{rel.name} ontbreekt of is gewijzigd in de speelkopie.")
        return key
    size = sum(n for _, _, n in files)
    space = shutil.disk_usage(home).free
    if size > space:
        raise ValueError(f"Er is te weinig ruimte voor de kopie van {size / 2**30:.1f} GB.")
    if space - size < 3 * 2**30:
        print("Let op, na het kopieren is minder dan 3 GB over voor de Unreal-build.", file=sys.stderr)
    # Publiceer pas als alle bestanden naar een lege map zijn gekopieerd.
    with tempfile.TemporaryDirectory(dir=home, prefix="kopie-") as tmp:
        stage = Path(tmp) / key
        for path, rel, length in files:
            target = stage / "MyProject" / rel
            target.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(path, target)
            if target.stat().st_size != length:
                raise ValueError(f"{rel.name} veranderde tijdens de kopie. Sluit Unreal en probeer opnieuw.")
        stage.rename(dest)
    return key


if __name__ == "__main__":
    try:
        print(prepare(*(Path(arg) for arg in sys.argv[1:])))
    except (OSError, ValueError) as error:
        raise SystemExit(f"Kopieren mislukt. {error}") from None
