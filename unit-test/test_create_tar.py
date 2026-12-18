import os
from pathlib import Path
import subprocess
import sys
import tarfile
import tempfile
import unittest
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "lib/python/script"))
import create_tar


class PackagingTest(unittest.TestCase):
    def setUp(self):
        work = tempfile.TemporaryDirectory(prefix="tars project ")
        self.addCleanup(work.cleanup)
        self.root = Path(work.name).resolve()
        self.entry = self.root / "main.py"
        self.entry.write_text("print('hello')")
        self.binary = "HelloServer.exe" if os.name == "nt" else "HelloServer"
        self.archive = self.root / "HelloServer.tgz"

    def fake_build(self, cmd, cwd, check):
        self.assertTrue(check)
        self.assertEqual(Path(cwd), self.root)
        dist = Path(cmd[cmd.index("--distpath") + 1])
        dist.mkdir()
        binary = dist / self.binary
        binary.write_bytes(b"hello")
        binary.chmod(0o755)

    def test_archive_and_previous_version(self):
        self.archive.write_bytes(b"previous")
        with patch.object(subprocess, "run", side_effect=self.fake_build) as run:
            with patch.object(sys, "argv", ["create_tar.py", str(self.entry),
                                            "--rename", "HelloServer",
                                            "--exclude", "first", "--excludes", "second"]):
                create_tar.main()
        cmd = run.call_args[0][0]
        self.assertEqual(cmd[-5:], ["--exclude-module", "first", "--exclude-module",
                                    "second", str(self.entry)])
        self.assertEqual(next(self.root.glob("HelloServer.*.tgz")).read_bytes(), b"previous")
        with tarfile.open(self.archive) as tar:
            self.assertEqual(tar.getnames(), ["HelloServer/" + self.binary])
            self.assertEqual(tar.extractfile(tar.getmembers()[0]).read(), b"hello")

    def test_failed_build_preserves_outputs(self):
        self.archive.write_bytes(b"previous")
        target = self.root / self.binary
        target.write_bytes(b"old")
        target.chmod(0o755)
        for failure in (None, subprocess.CalledProcessError(1, "PyInstaller")):
            with patch.object(subprocess, "run", side_effect=failure):
                with self.assertRaises((ValueError, subprocess.CalledProcessError)):
                    create_tar.create_tar(self.entry, "HelloServer", [])
            self.assertEqual(target.read_bytes(), b"old")
            self.assertEqual(self.archive.read_bytes(), b"previous")

    def test_spec_uses_its_own_options(self):
        spec = self.root / "HelloServer.spec"
        spec.touch()
        with patch.object(subprocess, "run", side_effect=self.fake_build) as run:
            create_tar.create_tar(self.entry, "HelloServer", [])
            cmd = run.call_args[0][0]
            self.assertIn(str(spec), cmd)
            self.assertNotIn("--exclude-module", cmd)
            with self.assertRaises(ValueError):
                create_tar.create_tar(self.entry, "HelloServer", ["first"])

    def test_rejects_path_and_directory_collision(self):
        (self.root / self.binary).mkdir()
        with patch.object(subprocess, "run") as run:
            for name in ("../outside", "HelloServer", ".."):
                with self.assertRaises(ValueError):
                    create_tar.create_tar(self.entry, name, [])
            run.assert_not_called()
