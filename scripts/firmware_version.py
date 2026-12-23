"""PlatformIO pre-build step: stamps the firmware with the release it was built from.

Reads the nearest vMAJOR.MINOR.PATCH tag from git and hands it to
src/comm/FirmwareVersion.cpp alone, so a new commit recompiles one file, not the tree.
"""
import re
import subprocess

Import("env")  # noqa: F821 - injected by PlatformIO

MOST_REPORTABLE_CHANGES = 255
DESCRIBE_PATTERN = re.compile(r"v(\d+)\.(\d+)\.(\d+)-(\d+)-g[0-9a-f]+(-dirty)?")


def describe_checkout(project_dir):
    command = ["git", "describe", "--tags", "--long", "--dirty", "--match", "v[0-9]*"]
    try:
        return subprocess.check_output(command, cwd=project_dir, stderr=subprocess.DEVNULL, text=True).strip()
    except (OSError, subprocess.CalledProcessError):
        return ""


def version_defines(description):
    match = DESCRIBE_PATTERN.fullmatch(description)
    if not match:
        return [("FIRMWARE_VERSION_MAJOR", 0), ("FIRMWARE_VERSION_MINOR", 0), ("FIRMWARE_VERSION_PATCH", 0),
                ("FIRMWARE_VERSION_CHANGES_SINCE_RELEASE", MOST_REPORTABLE_CHANGES)]
    commits_since_tag = int(match.group(4))
    uncommitted_work = 1 if match.group(5) else 0
    changes = min(commits_since_tag + uncommitted_work, MOST_REPORTABLE_CHANGES)
    return [("FIRMWARE_VERSION_MAJOR", int(match.group(1))), ("FIRMWARE_VERSION_MINOR", int(match.group(2))),
            ("FIRMWARE_VERSION_PATCH", int(match.group(3))), ("FIRMWARE_VERSION_CHANGES_SINCE_RELEASE", changes)]


DEFINES = version_defines(describe_checkout(env["PROJECT_DIR"]))  # noqa: F821
print("Firmware version: %s" % ", ".join("%s=%d" % define for define in DEFINES))


def stamp_version(env, node):
    return env.Object(node, CPPDEFINES=list(env["CPPDEFINES"]) + DEFINES)


env.AddBuildMiddleware(stamp_version, "*/comm/FirmwareVersion.cpp")  # noqa: F821
