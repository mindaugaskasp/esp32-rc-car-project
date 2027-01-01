#pragma once

#include "drivers/debug/FaultLogLogic.h"

// Faults of the remote, and of the car as its reports show them, across power cycles.
// Logging one only marks the history as changed; writing it to flash can hold up the loop,
// so the caller picks a quiet moment.
// Transmitter-only.

// Loads the history and notes a restart of this board that nobody asked for. The session
// is the usage log's: whether one has begun, and how long it had lasted before this boot.
void initFaultLog(bool isNewSession, uint16_t sessionMinutes);
void logFault(Fault fault, uint8_t detail);
bool hasUnsavedFaults();
bool isFaultSaveDue(); // not for a while after the last save
void saveFaults();
void clearFaults(); // also in flash
const FaultHistory& getFaultHistory();
