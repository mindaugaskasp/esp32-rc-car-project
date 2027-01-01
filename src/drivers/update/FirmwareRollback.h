#pragma once

// Makes a wireless upload reversible. A newly uploaded firmware starts on probation:
// if the board resets before it has run for FIRMWARE_PROBATION_MS — a crash, a
// watchdog trip, a hang in setup — the bootloader returns to the previous firmware.
// Firmware flashed over USB is never on probation, so this does nothing for it.
//
// Call once, first thing in setup().
void startFirmwareProbation();

// True until this boot has run for FIRMWARE_PROBATION_MS, whichever way its firmware was
// uploaded.
bool isFirmwareOnProbation();
