#include "VehicleCommandSender.h"
#include "config/WifiConfig.h"
#include "drivers/radio/EspNowDriver.h"
#include <Arduino.h>

static LinkPhyMode outgoingLinkMode = LinkPhyMode::Standard;
static ServoCalibration outgoingServoCalibration = defaultServoCalibration();
static uint16_t nextSequenceNumber = 0;
static unsigned long lastSentAtMs = 0;

void setOutgoingLinkMode(LinkPhyMode mode) {
    outgoingLinkMode = mode;
}

void setOutgoingServoCalibration(const ServoCalibration& calibration) {
    outgoingServoCalibration = sanitizedServoCalibration(calibration);
}

void sendVehicleCommand(VehicleData command) {
    command.protocolVersion = LINK_PROTOCOL_VERSION;
    command.sequenceNumber = nextSequenceNumber++;
    command.linkMode = linkModeToWire(outgoingLinkMode);
    command.servoTrimMicros = static_cast<int16_t>(outgoingServoCalibration.trimMicros);
    command.servoLeftTravelMicros = static_cast<int16_t>(outgoingServoCalibration.leftTravelMicros);
    command.servoRightTravelMicros = static_cast<int16_t>(outgoingServoCalibration.rightTravelMicros);
    command.servoDirectionReversed = outgoingServoCalibration.isDirectionReversed ? 1 : 0;
    command.txTimestampMicros = micros();
    if (!sendFrame(RECEIVER_MAC, reinterpret_cast<const uint8_t*>(&command), sizeof(command))) return;
    lastSentAtMs = millis();
}

unsigned long millisSinceLastVehicleCommand() {
    return millis() - lastSentAtMs;
}
