#include "TransmitterModeScreens.h"
#include "app/AutoSleepMode.h"
#include "app/CarBatterySelector.h"
#include "app/ConfigsMode.h"
#include "app/DriveModeSelector.h"
#include "app/FaultsMode.h"
#include "app/FirmwareUpdateMode.h"
#include "app/GearingSelector.h"
#include "app/InfoMode.h"
#include "app/LinkMode.h"
#include "app/RebootMode.h"
#include "app/SafetyMode.h"
#include "app/ScreenCleanMode.h"
#include "app/SettingsResetMode.h"
#include "app/SleepTimeSelector.h"
#include "app/VersionMode.h"
#include "app/WifiPingMode.h"

SettingScreen* getSettingScreenFor(TransmitterOperatingMode mode) {
    switch (mode) {
        case TransmitterOperatingMode::WifiPing: return &wifiPingMode;
        case TransmitterOperatingMode::Safety: return &safetyMode;
        case TransmitterOperatingMode::LinkMode: return &linkMode;
        case TransmitterOperatingMode::DriveModeSelect: return &driveModeSelector;
        case TransmitterOperatingMode::Gearing: return &gearingSelector;
        case TransmitterOperatingMode::CarBattery: return &carBatterySelector;
        case TransmitterOperatingMode::AutoSleep: return &autoSleepMode;
        case TransmitterOperatingMode::SleepTime: return &sleepTimeSelector;
        case TransmitterOperatingMode::Info: return &infoMode;
        case TransmitterOperatingMode::Configs: return &configsMode;
        case TransmitterOperatingMode::Faults: return &faultsMode;
        case TransmitterOperatingMode::ScreenClean: return &screenCleanMode;
        case TransmitterOperatingMode::SettingsReset: return &settingsResetMode;
        case TransmitterOperatingMode::FirmwareUpdate: return &firmwareUpdateMode;
        case TransmitterOperatingMode::Version: return &versionMode;
        case TransmitterOperatingMode::Reboot: return &rebootMode;
        default: return nullptr;
    }
}

const Calibration* getCalibrationFor(TransmitterOperatingMode mode) {
    static constexpr Calibration STICKS = Calibration::Sticks;
    static constexpr Calibration SERVO_ALIGNMENT = Calibration::ServoAlignment;
    static constexpr Calibration STEERING_FEEL = Calibration::SteeringFeel;
    static constexpr Calibration THROTTLE_TEST = Calibration::ThrottleTest;
    static constexpr Calibration THROTTLE_FEEL = Calibration::ThrottleFeel;
    static constexpr Calibration STEERING_CURVE = Calibration::SteeringCurve;
    static constexpr Calibration THROTTLE_CURVE = Calibration::ThrottleCurve;
    switch (mode) {
        case TransmitterOperatingMode::StickCalibration: return &STICKS;
        case TransmitterOperatingMode::ServoAlignment: return &SERVO_ALIGNMENT;
        case TransmitterOperatingMode::SteeringFeel: return &STEERING_FEEL;
        case TransmitterOperatingMode::ThrottleTest: return &THROTTLE_TEST;
        case TransmitterOperatingMode::ThrottleFeel: return &THROTTLE_FEEL;
        case TransmitterOperatingMode::SteeringCurve: return &STEERING_CURVE;
        case TransmitterOperatingMode::ThrottleCurve: return &THROTTLE_CURVE;
        default: return nullptr;
    }
}
