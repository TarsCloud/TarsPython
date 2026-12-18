#!/usr/bin/env python
"""Build a single executable and its Tars deployment archive."""

import argparse
from datetime import datetime
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tarfile
from tempfile import TemporaryDirectory


def create_tar(entry, name, excludes):
    root = entry.parent
    spec = root / (name + ".spec")
    binary = name + (".exe" if os.name == "nt" else "")
    target = root / binary
    archive = root / (name + ".tgz")
    if not entry.is_file():
        raise ValueError(f"Entry file not found: {entry}")
    if not name or name in (".", "..") or "/" in name or "\\" in name or name.startswith("-"):
        raise ValueError("Service name must be a single filename")
    if spec.is_file() and excludes:
        raise ValueError(f"Set excludes in {spec.name} when using a spec file")
    for path in (target, archive):
        if path.is_symlink() or (path.exists() and (not path.is_file() or path.samefile(entry))):
            raise ValueError(f"Invalid output path: {path}")
    if target.exists() and not os.access(target, os.X_OK):
        raise ValueError(f"Refusing to replace a non-executable file: {target}")

    # Isolate PyInstaller outputs so a failed build cannot package an older binary.
    with TemporaryDirectory(dir=str(root)) as tmp:
        stage = Path(tmp)
        cmd = [sys.executable, "-m", "PyInstaller", "--distpath", str(stage / "dist"),
               "--workpath", str(stage / "build")]
        if spec.is_file():
            cmd.append(str(spec))
        else:
            cmd.extend(["--onefile", "--name", name, "--specpath", str(stage)])
            for module in ["PyQt5", "matplotlib", *excludes]:
                cmd.extend(["--exclude-module", module])
            cmd.append(str(entry))
        subprocess.run(cmd, cwd=str(root), check=True)

        built = stage / "dist" / binary
        if not built.is_file() or built.is_symlink():
            raise ValueError(f"Expected a one-file executable named {binary}")
        package = stage / archive.name
        with tarfile.open(package, "w:gz") as tar:
            tar.add(built, arcname=f"{name}/{binary}")
        if archive.exists():
            stamp = datetime.now().strftime("%Y%m%d%H%M%S%f")
            shutil.copy2(archive, root / f"{name}.{stamp}.tgz")
        built.replace(target)
        package.replace(archive)
    print(archive)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("entry", type=Path, help="Python entry point, e.g. HelloServer.py")
    parser.add_argument("--app", help="Application name (accepted for compatibility)")
    parser.add_argument("--rename", help="Service name, defaulting to the entry file stem")
    parser.add_argument("--excludes", "--exclude", action="append", default=[],
                        help="Module to exclude, repeat for multiple modules")
    args = parser.parse_args()
    try:
        create_tar(args.entry.absolute(), args.rename or args.entry.stem, args.excludes)
    except (ValueError, OSError, subprocess.CalledProcessError, tarfile.TarError) as error:
        parser.exit(1, f"Packaging failed: {error}\n")


if __name__ == "__main__":
    main()
