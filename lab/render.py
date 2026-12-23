from pathlib import Path
import subprocess as sp
import sys
import tempfile
import shutil

lab = Path(__file__).resolve().parent
build = lab.parent / "build"
build.mkdir(exist_ok=True)
with tempfile.TemporaryDirectory(dir=build) as temp:
    for source in ("sound.js", "export.py", "air.js", "compare.js", "air.py"):
        exe = "node" if source.endswith(".js") else sys.executable
        sp.run([exe, str(lab / source)], cwd=temp, check=True)
    for f in Path(temp).iterdir():
        if f.suffix in (".mp3", ".zip", ".wav"):
            shutil.copyfile(f, build / f.name)
