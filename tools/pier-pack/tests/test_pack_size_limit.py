"""Exercise pack-size configuration and reader boundaries with the real C++ code."""
import json
import os
import shutil
import subprocess
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
SRC = ROOT / "packages" / "pier-dimensions" / "src" / "pack"
DIM_INC = ROOT / "packages" / "pier-dimensions" / "include"
SUPPORT_INC = ROOT / "packages" / "pier-support" / "include"
STUBS = HERE / "stubs"


def nlohmann_include():
    candidates = []
    global_dir = os.environ.get("XMAKE_GLOBALDIR")
    if global_dir:
        candidates.append(Path(global_dir))
    local_app_data = os.environ.get("LOCALAPPDATA")
    if local_app_data:
        candidates.append(Path(local_app_data) / ".xmake")
    candidates.append(Path.home() / ".xmake")

    for root in candidates:
        package_dir = root / "packages" / "n" / "nlohmann_json"
        if package_dir.is_dir():
            for header in package_dir.rglob("json.hpp"):
                if header.parent.name == "nlohmann":
                    include = header.parent.parent
                    if (include / "nlohmann" / "json.hpp").is_file():
                        return include

    # xmake writes the resolved include directories here for this workspace.
    database = ROOT / "compile_commands.json"
    if database.is_file():
        try:
            entries = json.loads(database.read_text(encoding="utf-8"))
        except (OSError, json.JSONDecodeError):
            entries = []
        for entry in entries:
            args = entry.get("arguments", [])
            for index, arg in enumerate(args):
                if arg == "-I" and index + 1 < len(args):
                    path = Path(args[index + 1])
                elif arg.startswith("-I") and len(arg) > 2:
                    path = Path(arg[2:])
                elif arg.startswith("/I") and len(arg) > 2:
                    path = Path(arg[2:])
                else:
                    continue
                if (path / "nlohmann" / "json.hpp").is_file():
                    return path
    return None


def main():
    compiler = shutil.which("g++")
    if not compiler:
        print("test_pack_size_limit: skipped, no g++")
        return 0

    json_include = nlohmann_include()
    if not json_include:
        print("test_pack_size_limit: skipped, xmake nlohmann_json headers unavailable")
        return 0

    exe = Path(os.getenv("TEMP", "/tmp")) / "pier_pack_size_check"
    driver = ROOT / "tools" / "pier-pack" / "cpp_check" / "size_limit_main.cpp"
    sources = [
        driver,
        ROOT / "packages" / "pier-support" / "src" / "Config.cpp",
        SRC / "Sha256.cpp",
        SRC / "PackReader.cpp",
    ]
    cmd = [
        compiler,
        "-std=c++20",
        "-O2",
        "-Wall",
        "-Wextra",
        "-I" + str(STUBS),
        "-I" + str(SUPPORT_INC),
        "-I" + str(DIM_INC),
        "-I" + str(json_include),
        *map(str, sources),
        "-o",
        str(exe),
    ]
    subprocess.run(cmd, check=True)
    result = subprocess.run([str(exe)], capture_output=True, text=True)
    if result.returncode:
        raise AssertionError("size-limit test driver failed: " + result.stderr)
    print(result.stdout.strip())
    print("test_pack_size_limit: ok")
    return 0


if __name__ == "__main__":
    sys.exit(main())
