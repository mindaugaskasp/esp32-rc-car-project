#pragma once

// Aggregate control-tuning header: the constants live in per-subsystem files, and
// this pulls them all in for the code that needs the whole set.
//
// Edit values in the focused file for the subsystem you are tuning:
//   JoystickConfig.h   — stick centers, deadzones, inversion, travel endpoints (X & Y)
//   ServoConfig.h      — steering-servo PWM range, smoothing, jitter deadband
//   EscConfig.h        — ESC output deadband, throttle-invert
//   DriveModeConfig.h  — selectable speed caps (Turtle ... Full Power)
//   BatteryConfig.h    — battery-sense divider values, sampling, smoothing
//   NavigationConfig.h — navigation-button tap / double-tap / long-press timing
//
// All remain #define (not constexpr) for native-test / Arduino parity — see CLAUDE.md.

#include "config/JoystickConfig.h"
#include "config/ServoConfig.h"
#include "config/EscConfig.h"
#include "config/DriveModeConfig.h"
#include "config/BatteryConfig.h"
#include "config/NavigationConfig.h"
