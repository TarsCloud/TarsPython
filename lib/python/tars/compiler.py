"""Console entry points for TarsPython IDL generation."""
import os
from pathlib import Path
import subprocess
import sys


def main():
    scripts = Path(__file__).resolve().parent / "scripts"
    if not (scripts / "install-tarsc.sh").exists():
        # Running directly from the source tree.
        scripts = Path(__file__).resolve().parents[3] / "tarscpp" / "scripts"
    if os.name == "nt":
        cmd = ["powershell.exe", "-NoProfile", "-NonInteractive", "-File",
               str(scripts / "install-tarsc.ps1"), "-Resolve"]
    else:
        cmd = ["sh", str(scripts / "install-tarsc.sh"), "--resolve"]
    result = subprocess.run(cmd, stdout=subprocess.PIPE, universal_newlines=True)
    if result.returncode:
        return result.returncode
    tool = result.stdout.rstrip()
    if not os.path.isabs(tool):
        raise SystemExit("Expected absolute tarsc path")
    return subprocess.call([tool, "--compat=tars2py"] + sys.argv[1:])


if __name__ == "__main__":
    sys.exit(main())
