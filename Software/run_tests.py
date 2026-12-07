"""Voer alle tests uit en bewaar de uitslag naast de code."""

from datetime import datetime
import importlib.util
import subprocess
import sys

from run import PROJECT_DIR, ensure_dependencies


def main():
    ensure_dependencies(__file__)
    if any(importlib.util.find_spec(name) is None for name in ("pytest", "httpx", "jsonschema")):
        subprocess.check_call([
            sys.executable, "-m", "pip", "install", "-r",
            str(PROJECT_DIR / "requirements-dev.txt"),
        ])

    report = PROJECT_DIR / "testresultaat.txt"
    try:
        commit = subprocess.check_output(
            ["git", "rev-parse", "HEAD"], cwd=PROJECT_DIR,
            text=True, stderr=subprocess.DEVNULL,
        ).strip()
        dirty = subprocess.check_output(
            ["git", "status", "--porcelain"], cwd=PROJECT_DIR, text=True,
        ).strip()
        if dirty:
            commit += " (met lokale wijzigingen)"
    except (OSError, subprocess.CalledProcessError):
        commit = "onbekend (bijvoorbeeld een gedownloade ZIP)"

    with report.open("w", encoding="utf-8") as output:
        header = (
            f"Testuitvoering: {datetime.now().astimezone().isoformat(timespec='seconds')}\n"
            f"Git-commit: {commit}\nPython: {sys.version.split()[0]}\n"
            "Commando: python -m pytest tests -q --color=no\n\n"
        )
        print(header, end="", flush=True)
        output.write(header)
        process = subprocess.Popen(
            [sys.executable, "-m", "pytest", "tests", "-q", "--color=no"],
            cwd=PROJECT_DIR, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
            text=True, encoding="utf-8", errors="replace",
        )
        for line in process.stdout:
            print(line, end="", flush=True)
            output.write(line)
        result = process.wait()
        summary = "Tests geslaagd." if result == 0 else f"Tests niet geslaagd (exitcode {result})."
        output.write(f"\n{summary}\n")
        print(f"\n{summary}\nResultaat opgeslagen in: {report}")
    return result


if __name__ == "__main__":
    raise SystemExit(main())
