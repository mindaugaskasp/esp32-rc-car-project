"""PlatformIO pre-build step: stamps the firmware with the release it was built from.

Reads the nearest vMAJOR.MINOR.PATCH tag from git and hands it to
src/comm/FirmwareVersion.cpp alone, so a new commit recompiles one file, not the tree.
"""
import re
import subprocess

Import("env")  # noqa: F821 - injected by PlatformIO

MOST_REPORTABLE_CHANGES = 255
DESCRIBE_PATTERN = re.compile(r"v(\d+)\.(\d+)\.(\d+)-(\d+)-g[0-9a-f]+")


def git_output(project_dir, arguments):
    try:
        return subprocess.check_output(["git"] + arguments, cwd=project_dir, stderr=subprocess.DEVNULL, text=True).strip()
    except (OSError, subprocess.CalledProcessError):
        return None


def version_defines(project_dir):
    description = git_output(project_dir, ["describe", "--tags", "--long", "--match", "v[0-9]*"])
    # Untracked files count as uncommitted work, which "git describe --dirty" does not see.
    uncommitted = git_output(project_dir, ["status", "--porcelain"])
    match = DESCRIBE_PATTERN.fullmatch(description or "")
    if not match or uncommitted is None:
        return [("FIRMWARE_VERSION_MAJOR", 0), ("FIRMWARE_VERSION_MINOR", 0), ("FIRMWARE_VERSION_PATCH", 0),
                ("FIRMWARE_VERSION_CHANGES_SINCE_RELEASE", MOST_REPORTABLE_CHANGES)]
    changes = min(int(match.group(4)) + (1 if uncommitted else 0), MOST_REPORTABLE_CHANGES)
    return [("FIRMWARE_VERSION_MAJOR", int(match.group(1))), ("FIRMWARE_VERSION_MINOR", int(match.group(2))),
            ("FIRMWARE_VERSION_PATCH", int(match.group(3))), ("FIRMWARE_VERSION_CHANGES_SINCE_RELEASE", changes)]


DEFINES = version_defines(env["PROJECT_DIR"])  # noqa: F821
print("Firmware version: %s" % ", ".join("%s=%d" % define for define in DEFINES))


def stamp_version(env, node):
    return env.Object(node, CPPDEFINES=list(env["CPPDEFINES"]) + DEFINES)


env.AddBuildMiddleware(stamp_version, "*/comm/FirmwareVersion.cpp")  # noqa: F821
