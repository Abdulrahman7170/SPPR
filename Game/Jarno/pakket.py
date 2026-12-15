"""Maak na de Vue-build de kleine Windows-ZIP zonder projectspecifieke assets."""
import argparse
from pathlib import Path
import zipfile


ROOT = Path(__file__).resolve().parents[2]
SITE = ROOT / "Full-stack/coin-collector-website"


def package(output):
    files = {}
    for name in ("START HIER.cmd", "LEESMIJ.txt"):
        files[name] = ROOT / "Game/Jarno" / name
    for name in (
        "Game/Build-Origineel.ps1", "Game/Start-Game.cmd", "Game/MyProject/MyProject.uproject",
        "Game/Jarno/Start.ps1", "Game/Jarno/voorbereiden.py", "Game/Jarno/proefronde.py",
        "Game/Jarno/website.py", "Software/tools/CoinCollectorLauncher.cs",
        "Software/tools/register-protocol.ps1",
    ):
        files[f"Bestanden/{name}"] = ROOT / name
    for path in (ROOT / "Game/MyProject/Source").rglob("*"):
        if path.is_file() and path.suffix in {".cs", ".h", ".cpp"}:
            files["Bestanden/" + path.relative_to(ROOT).as_posix()] = path

    site = SITE / "dist"
    if not (site / "index.html").is_file() or not any(
        b"https://sppr-api.onrender.com" in js.read_bytes() for js in (site / "assets").glob("*.js")
    ):
        raise ValueError("Bouw de Vue-site met de gedeelde API voordat je de ZIP maakt.")
    for path in site.rglob("*"):
        if path.is_file() and path.suffix in {
            ".html", ".js", ".css", ".woff2", ".ttf", ".woff", ".eot", ".svg", ".jpg", ".ico", ".png"
        }:
            files["Bestanden/Website/" + path.relative_to(site).as_posix()] = path
    for dep in ("@fortawesome/fontawesome-free", "line-awesome", "vue", "vue-router", "tailwindcss",
                "@vue/runtime-core", "@vue/runtime-dom", "@vue/shared", "@vue/reactivity"):
        for license_file in (SITE / "node_modules" / dep).glob("LICENSE*"):
            files[f"Bestanden/Licenties/{dep.replace('/', '-')}/{license_file.name}"] = license_file

    data = {}
    for name, path in files.items():
        raw = path.read_bytes()
        if path.suffix in (".cmd", ".ps1", ".txt"):
            raw = raw.replace(b"\r\n", b"\n").replace(b"\n", b"\r\n")
        data[name] = raw
    with zipfile.ZipFile(output, "x", compression=zipfile.ZIP_DEFLATED) as archive:
        for name, raw in sorted(data.items()):
            archive.writestr(name, raw)
    with zipfile.ZipFile(output) as archive:
        if archive.testzip() or any(archive.read(k) != v for k, v in data.items()):
            raise ValueError("Controle van de ZIP is mislukt.")
    print(output, len(data), "bestanden", output.stat().st_size, "bytes")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("output", type=Path)
    package(parser.parse_args().output)
