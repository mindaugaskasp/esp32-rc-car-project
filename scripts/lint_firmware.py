#!/usr/bin/env python3
"""Runs clang-tidy over one firmware with the rules in .clang-tidy, and checks the two
rules it cannot express: no include may point up a layer, no file may pass 200 lines.

clang-tidy cannot build for the ESP32, so it gets the compiler settings PlatformIO would
use, with a 32-bit target it knows. Needs LLVM 22 or newer, which brought custom checks:
    brew install llvm
Usage: lint_firmware.py transmitter|receiver
"""
import concurrent.futures
import glob
import json
import os
import pathlib
import re
import shlex
import shutil
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
OLDEST_LLVM = 22
LONGEST_FILE = 200
FILES_PER_RUN = 4
# Each layer may include itself and the ones named here (CLAUDE.md, "Layers").
LAYERS_BELOW = {
    "config": set(),
    "drivers": {"config"},
    "comm": {"config", "drivers"},
    "ui": {"config", "drivers", "comm", "app/persistence"},
}


def find_clang_tidy():
    candidates = [os.environ.get("CLANG_TIDY"), shutil.which("clang-tidy")]
    candidates += sorted(glob.glob("/opt/homebrew/opt/llvm*/bin/clang-tidy"), reverse=True)
    for candidate in filter(None, candidates):
        version = subprocess.run([candidate, "--version"], capture_output=True, text=True).stdout
        major = re.search(r"version (\d+)", version)
        if major and int(major.group(1)) >= OLDEST_LLVM:
            return candidate
    return None


def find_pio():
    return shutil.which("pio") or str(pathlib.Path.home() / ".platformio/penv/bin/pio")


def read_build_commands(environment):
    """PlatformIO always writes the list to the project root, so it is moved away."""
    subprocess.run([find_pio(), "run", "-e", environment, "-t", "compiledb"],
                   cwd=ROOT, check=True, capture_output=True)
    written = ROOT / "compile_commands.json"
    commands = json.loads(written.read_text())
    written.unlink()
    return [command for command in commands if command["file"].startswith("src/")]


def toolchain_includes():
    toolchain = pathlib.Path.home() / ".platformio/packages/toolchain-xtensa-esp32s3/xtensa-esp32s3-elf"
    library = sorted(toolchain.glob("include/c++/*"))[-1]
    return [library, library / "xtensa-esp32s3-elf", toolchain / "sys-include", toolchain / "include"]


def adapt_for_clang(command):
    arguments = ["clang++", "--target=i686-none-elf", "-ffreestanding", "-nostdlibinc", "-D__XTENSA__", "-w"]
    for argument in shlex.split(command["command"])[1:]:
        if argument.startswith("-I"):
            folder = ROOT / argument[2:]
            arguments += ["-I", str(folder)] if folder.is_relative_to(ROOT / "src") else ["-isystem", str(folder)]
        elif argument.startswith(("-D", "-U", "-std")):
            arguments.append(argument)
    for folder in toolchain_includes():
        arguments += ["-isystem", str(folder)]
    file = str(ROOT / command["file"])
    return {"directory": str(ROOT), "file": file, "arguments": arguments + ["-c", file]}


def run_clang_tidy(clang_tidy, environment):
    commands = [adapt_for_clang(command) for command in read_build_commands(environment)]
    folder = ROOT / ".pio" / "lint" / environment
    folder.mkdir(parents=True, exist_ok=True)
    (folder / "compile_commands.json").write_text(json.dumps(commands))
    files = [command["file"] for command in commands]
    batches = [files[start:start + FILES_PER_RUN] for start in range(0, len(files), FILES_PER_RUN)]

    def check(batch):
        return subprocess.run([clang_tidy, "-p", str(folder), "--quiet", "--experimental-custom-checks", *batch],
                              cwd=ROOT, capture_output=True, text=True).stdout

    with concurrent.futures.ThreadPoolExecutor(os.cpu_count()) as pool:
        output = "".join(pool.map(check, batches))
    # A header is reported once for every file that includes it.
    found = re.findall(r"^(\S+:\d+:\d+: (?:warning|error): .*)$", output, re.M)
    return sorted({line.replace(f"{ROOT}/", "") for line in found})


def check_layers_and_lengths():
    problems = []
    for path in sorted((ROOT / "src").rglob("*")):
        if path.suffix not in (".h", ".cpp"):
            continue
        name = path.relative_to(ROOT)
        lines = path.read_text().splitlines()
        if len(lines) > LONGEST_FILE:
            problems.append(f"{name}:1: {len(lines)} lines, the limit is {LONGEST_FILE}")
        layer = name.parts[1]
        if layer not in LAYERS_BELOW:
            continue
        for number, line in enumerate(lines, 1):
            included = re.match(r'#include "((?:config|drivers|comm|ui|app)/\S*)"', line)
            allowed = tuple(f"{folder}/" for folder in LAYERS_BELOW[layer] | {layer})
            if included and not included.group(1).startswith(allowed):
                problems.append(f"{name}:{number}: {layer}/ must not include {included.group(1)}")
    return problems


def main():
    environment = sys.argv[1]
    problems = check_layers_and_lengths()
    clang_tidy = find_clang_tidy()
    if clang_tidy:
        problems += run_clang_tidy(clang_tidy, environment)
    else:
        print(f"clang-tidy {OLDEST_LLVM} or newer not found, its rules were SKIPPED (brew install llvm)")
    print("\n".join(problems) if problems else f"Code rules OK: {environment}.")
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
