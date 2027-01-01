#pragma once
#include "comm/FirmwareVersionLogic.h"

// The version this firmware was built from, stamped by scripts/firmware_version.py.
FirmwareVersion getBuiltFirmwareVersion();

// The first line of every boot: which board, which version, and why it started.
void logFirmwareStart(const char* boardName);
