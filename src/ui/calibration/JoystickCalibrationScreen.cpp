#include "JoystickCalibrationScreen.h"
#include "JoystickCalibrationLogic.h"
#include "app/persistence/SettingsStore.h"
#include "ui/ScreenUtils.h"
#include "drivers/debug/DebugLogger.h"
#include <Arduino.h>

static constexpr unsigned long RELEASE_MS = 2000;
static constexpr unsigned long CENTER_MS = 1500;

void JoystickCalibrationScreen::begin() {
    _state = State::Release;
    _stateEnteredAt = millis();
    _sumX = _sumY = 0;
    _sampleCount = 0;
    _minX = _minY = ADC_MAX_RAW;
    _maxX = _maxY = 0;
    _restMinX = _restMinY = ADC_MAX_RAW;
    _restMaxX = _restMaxY = 0;
    showRelease(2);
}

void JoystickCalibrationScreen::enterState(State next, unsigned long now) {
    _state = next;
    _stateEnteredAt = now;
}

void JoystickCalibrationScreen::updateRelease(unsigned long elapsed, unsigned long now) {
    showRelease(static_cast<int>((RELEASE_MS - min(elapsed, RELEASE_MS)) / 1000) + 1);
    if (elapsed >= RELEASE_MS) enterState(State::MeasureCenter, now);
}

// Capture resting jitter per axis (it drives the deadzone suggestion), but ignore
// implausible readings — a stray full-deflection sample from a bump or a glitch
// would otherwise dominate min/max and inflate the deadzone.
void JoystickCalibrationScreen::sampleRest(int raw, int& restMin, int& restMax) {
    if (!isPlausibleRestSample(raw)) return;
    if (raw < restMin) restMin = raw;
    if (raw > restMax) restMax = raw;
}

void JoystickCalibrationScreen::updateMeasureCenter(int rawX, int rawY, unsigned long elapsed,
                                                    unsigned long now) {
    _sumX += rawX; _sumY += rawY; _sampleCount++;
    sampleRest(rawX, _restMinX, _restMaxX);
    sampleRest(rawY, _restMinY, _restMaxY);
    showMeasuring(constrain(static_cast<int>(static_cast<long>(elapsed) * ADC_MAX_RAW / CENTER_MS),
                            0, ADC_MAX_RAW));
    if (elapsed < CENTER_MS) return;
    _centerX = computeCenterRaw(_sumX, _sampleCount);
    _centerY = computeCenterRaw(_sumY, _sampleCount);
    enterState(State::SweepX, now);
}

void JoystickCalibrationScreen::updateSweepX(int rawX, bool advance, unsigned long now) {
    if (rawX < _minX) _minX = rawX;
    if (rawX > _maxX) _maxX = rawX;
    showSweepX(rawX);
    if (advance) enterState(State::SweepY, now);
}

void JoystickCalibrationScreen::updateSweepY(int rawY, bool advance, unsigned long now) {
    if (rawY < _minY) _minY = rawY;
    if (rawY > _maxY) _maxY = rawY;
    showSweepY(rawY);
    if (!advance) return;
    enterState(State::Complete, now);
    saveResults();
    printResults();
    showResult();
}

VehicleData JoystickCalibrationScreen::update(int rawX, int rawY, NavigationGesture gesture) {
    const unsigned long now = millis();
    const unsigned long elapsed = now - _stateEnteredAt;
    const bool advance = gesture == NavigationGesture::Tap; // a tap advances the sweep step

    switch (_state) {
        case State::Release: updateRelease(elapsed, now); break;
        case State::MeasureCenter: updateMeasureCenter(rawX, rawY, elapsed, now); break;
        case State::SweepX: updateSweepX(rawX, advance, now); break;
        case State::SweepY: updateSweepY(rawY, advance, now); break;
        case State::Complete: showResult(); break;
    }
    return buildNeutralCommand();
}

bool JoystickCalibrationScreen::isComplete() const { return _state == State::Complete; }

void JoystickCalibrationScreen::showRelease(int secondsLeft) {
    ScreenDriver* driver = getScreenDriver();
    if (!driver) return;
    char instruction[24];
    snprintf(instruction, sizeof(instruction), "Release sticks: %ds", secondsLeft);
    drawCalibrationStep(*driver,"JOY CALIBRATION", 1, 3, instruction, -1);
}

void JoystickCalibrationScreen::showMeasuring(int progressRaw) {
    ScreenDriver* driver = getScreenDriver();
    if (driver) drawCalibrationStep(*driver,"JOY CALIBRATION", 1, 3, "Measuring center...", progressRaw);
}

void JoystickCalibrationScreen::showSweepX(int rawX) const {
    ScreenDriver* driver = getScreenDriver();
    if (!driver) return;
    char instruction[44];
    snprintf(instruction, sizeof(instruction), "Sweep X left<->right\nlo%d hi%d  Rtap:next", _minX, _maxX);
    drawCalibrationStep(*driver,"JOY CAL - X AXIS", 2, 3, instruction, rawX);
}

void JoystickCalibrationScreen::showSweepY(int rawY) const {
    ScreenDriver* driver = getScreenDriver();
    if (!driver) return;
    char instruction[44];
    snprintf(instruction, sizeof(instruction), "Sweep Y up<->down\nlo%d hi%d  Rtap:done", _minY, _maxY);
    drawCalibrationStep(*driver,"JOY CAL - Y AXIS", 3, 3, instruction, rawY);
}

// Result holds until throttle (CalibrationFlow) so the user can copy these into
// ControlConfig.h. Shows both centers, per-axis travel, and the inferred per-axis
// deadzones; the exact #define lines are also printed to serial by printResults().
void JoystickCalibrationScreen::showResult() const {
    ScreenDriver* driver = getScreenDriver();
    if (!driver || !driver->isReadyForFrame()) return;
    const int deadzoneX = computeSuggestedDeadzone(_centerX, _restMinX, _restMaxX);
    const int deadzoneY = computeSuggestedDeadzone(_centerY, _restMinY, _restMaxY);

    driver->clear();
    driver->setFont(ScreenFont::Small);
    driver->drawText(0, 7, "JOY CAL RESULT");
    driver->drawHorizontalLine(0, 10, ScreenDriver::W);

    char buffer[26];
    snprintf(buffer, sizeof(buffer), "Xc%d lo%d hi%d", _centerX, _minX, _maxX);
    driver->drawScrollingText(20, buffer);
    snprintf(buffer, sizeof(buffer), "Yc%d lo%d hi%d", _centerY, _minY, _maxY);
    driver->drawScrollingText(30, buffer);
    snprintf(buffer, sizeof(buffer), "Deadzone X%d Y%d", deadzoneX, deadzoneY);
    driver->drawScrollingText(40, buffer);

    driver->setFont(ScreenFont::Tiny);
    driver->drawText(0, 62, "Saved.  Rhold:back");
    driver->queueFrame();
}

// Saved, not printed for copying: commands leave the remote normalised onto the
// fixed wire scale, so the car needs no matching change and these values are the
// transmitter's alone. The expo/rate the Feel wizard owns is carried across
// untouched — recalibrating the axis must not silently undo a tuned curve.
void JoystickCalibrationScreen::saveResults() const {
    const AxisTuning& steering = getActiveSettings().steering;
    const AxisTuning& throttle = getActiveSettings().throttle;
    saveSteeringTuning(AxisTuning{_centerX, _minX, _maxX,
                                  computeSuggestedDeadzone(_centerX, _restMinX, _restMaxX),
                                  steering.expoPerMille, steering.ratePerMille});
    saveThrottleTuning(AxisTuning{_centerY, _minY, _maxY,
                                  computeSuggestedDeadzone(_centerY, _restMinY, _restMaxY),
                                  throttle.expoPerMille, throttle.ratePerMille});
}

void JoystickCalibrationScreen::printResults() const {
    const int deadzoneX = computeSuggestedDeadzone(_centerX, _restMinX, _restMaxX);
    const int deadzoneY = computeSuggestedDeadzone(_centerY, _restMinY, _restMaxY);
    debugLogger.logf("[JOY CAL] X center=%d rest[%d..%d] travel[%d..%d]",
                     _centerX, _restMinX, _restMaxX, _minX, _maxX);
    debugLogger.logf("[JOY CAL] Y center=%d rest[%d..%d] travel[%d..%d]",
                     _centerY, _restMinY, _restMaxY, _minY, _maxY);
    debugLogger.log("[JOY CAL] Saved to storage. Equivalent JoystickConfig.h defaults:");
    debugLogger.logf("[JOY CAL]   #define STEERING_CENTER_RAW %d", _centerX);
    debugLogger.logf("[JOY CAL]   #define THROTTLE_CENTER_RAW %d", _centerY);
    debugLogger.logf("[JOY CAL]   #define JOY_DEADZONE_X %d", deadzoneX);
    debugLogger.logf("[JOY CAL]   #define JOY_DEADZONE_Y %d", deadzoneY);
}
