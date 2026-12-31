# Graph Report - esp32-rc-car-project  (2026-12-31)

## Corpus Check
- 298 files · ~252,232 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 213 file(s) not represented in the graph (top: .step 108, .stl 84, (none) 8)
- WARNING: 213 of 526 files seen (40%) have no supported extractor and are missing from this graph entirely. It may look complete while representing only part of the codebase.

## Summary
- 3443 nodes · 8035 edges · 143 communities (136 shown, 7 thin omitted)
- Extraction: 84% EXTRACTED · 16% INFERRED · 0% AMBIGUOUS · INFERRED: 1281 edges (avg confidence: 0.86)
- Token cost: 246,232 input · 0 output

## Graph Freshness
- Built from commit: `37ccd886`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- Runtime Settings Storage
- Joystick Calibration Wizard
- U8g2 Screen Driver
- Receiver Link Recovery
- test_esc_logic.cpp
- Remote And Car Diagrams
- steps
- Response Tuning Screen
- test_servo_logic.cpp
- TelemetryLink.h
- Channel Scan Scoring
- EspNowDriver.cpp
- DashboardMode
- Board Charger And Assembly
- Board MCU And Controls
- Home Screen Drawing
- Firmware Update Flow
- test_joystick_send_logic.cpp
- Shared Types And Mode Machine
- Screen Drawing Utilities
- test_home_state_logic.cpp
- Named sizes of the remote's printed parts
- Telemetry Link State
- Screen Driver Calls
- Channel Advertise And Sync
- Named sizes of the printed parts
- Vehicle Command Receiver
- VehicleData
- Battery Voltage Logic
- addplate.py
- Board Boost And Regulators
- Start Kick Throttle Tests
- Board Battery Protection
- Board MCU Support Parts
- test_servo_calibration_logic.cpp
- Calibration Flow
- Board Expansion Terminal
- WiFi Ping Mode
- Input Conditioning Tests
- Code Patterns & Project Guidelines
- Telemetry Data Fields
- RemoteLinkLog
- Radio Signal Monitor
- Link Quality Statistics
- stop_unless
- ServoCalibrationScreen.cpp
- Standstill Estimate
- ThrottleShapingState
- formatFirmwareVersion
- TransmitterOperatingMode
- ReceiverLinkRecovery
- CarBatterySelector.cpp
- unity
- Board 3V3 And Screen
- part
- Arming Logic
- CommandMailbox
- Firmware Update Request Logic
- test_drive_mode_logic.cpp
- Boot Screen
- test_menu_cursor_logic.cpp
- app.js
- Car Parts And Receiver
- User Journey And Navigation
- NavigationInput.cpp
- LogLine
- Board Power Path
- TelemetryLink.cpp
- Throttle Test Logic
- LinkModeController
- bambu.py
- bought_meshes.py
- motion.py
- FirmwareUpdateMode
- State
- Firmware Update Screen
- .show
- LinkPhyMode
- guides.py
- LED States And OTA Docs
- Remote Parts And Controls
- Board USB Input
- ModeSelectMenu
- Auto Reverse Sequence
- RebootMode.cpp
- SettingScreen
- steering_chapter.py
- byId
- Telemetry Report Window
- Gestures: Tap, Double tap, Hold
- Make workflow (test, check, build, upload)
- numpy
- Round Trip Stats Drain
- add
- ControlConfig.h
- SteppedSettingSelector
- StatusLedDriver (src/drivers/debug)
- State
- Esp32Pins.h
- markup.py
- math
- tables.py
- car_guide.py
- re
- geometry.py
- drawMesh
- drivetrain.py
- Corner
- mesh.py
- bought.py
- hardware.py
- clamp
- crash_scenes.py
- build.py
- crash.py
- ThreeMF
- placeLabels
- remote_guide.py
- json
- acc.py
- on_rear_hub
- TransmitterMenu.cpp
- weights.py
- isStep
- 3D-printed parts: print file, 3D model, assembly guide
- wireViewer
- LinkMode
- DriveTrainLogic.h
- PingStats
- goTo
- ControlConfig.h
- .show
- SettingsStore.h
- Project
- NavigationGestureState
- sys
- poseOfGroup
- firmware_version.py
- Item
- Removal

## God Nodes (most connected - your core abstractions)
1. `Remote main board assembly drawing (component placement)` - 88 edges
2. `Named sizes of the printed parts` - 69 edges
3. `byId()` - 54 edges
4. `Net GND` - 49 edges
5. `part()` - 45 edges
6. `ScreenDriver` - 45 edges
7. `TelemetryLink` - 43 edges
8. `NavigationGesture` - 42 edges
9. `getScreenDriver()` - 37 edges
10. `VehicleCommandReceiver` - 36 edges

## Surprising Connections (you probably didn't know these)
- `Controls: one-button gestures (Rtap, R2x, Rhold)` --semantically_similar_to--> `Gestures: Tap, Double tap, Hold`  [INFERRED] [semantically similar]
  README.md → docs/user-journey.md
- `Toggle switch` --conceptually_related_to--> `Navigation map (Boot -> Home -> Menu -> Radio/System)`  [AMBIGUOUS]
  parts.txt → docs/user-journey.md
- `Home screen (battery, signal, latency, car state)` --semantically_similar_to--> `Home screen (car state: SEARCHING, UPDATE, NOT ARMED, LINK LOST)`  [INFERRED] [semantically similar]
  README.md → docs/user-journey.md
- `Wireless flashing (OTA via board hotspot, rollback)` --semantically_similar_to--> `Firmware Update (OTA over board hotspot)`  [INFERRED] [semantically similar]
  README.md → docs/user-journey.md
- `test_displayed_percent_matches_the_cap()` --calls--> `driveModeMaxThrottlePercent()`  [INFERRED]
  test/test_drive_mode_logic/test_drive_mode_logic.cpp → src/drivers/controls/DriveModeLogic.h

## Import Cycles
- None detected.

## Hyperedges (group relationships)
- **Altitude-organised layer stack (drivers, comm, ui, app) gated by build_src_filter** — claude_l0_drivers, claude_l1_comm, claude_l2_ui, claude_l2_app, claude_build_src_filter [EXTRACTED 1.00]
- **Car power chain: LiPo feeds ESC, BEC powers servo and board** — docs_wiring_car_lipo_battery, docs_wiring_car_esc, docs_wiring_car_bec_5v, docs_wiring_car_steering_servo, docs_wiring_car_car_board, docs_wiring_car_voltage_sensor [EXTRACTED 1.00]
- **Operator controls wired to ESP32-S3 GPIOs (sticks, buttons, debug switch)** — hardware_remote_mainboard_fab_remote_mainboard_schematic_u1, hardware_remote_mainboard_fab_remote_mainboard_schematic_j7, hardware_remote_mainboard_fab_remote_mainboard_schematic_j8, hardware_remote_mainboard_fab_remote_mainboard_schematic_sw3, hardware_remote_mainboard_fab_remote_mainboard_schematic_sw4, hardware_remote_mainboard_fab_remote_mainboard_schematic_sw2 [EXTRACTED 1.00]
- **From power-on to driving screen flow** — docs_remote_screens_boot_screen, docs_remote_screens_home_no_car_screen, docs_remote_screens_home_car_linked_screen, docs_remote_screens_home_ready_screen [EXTRACTED 1.00]
- **Status LED state vocabulary shared by both boards** — docs_status_led_solid_white_booting, docs_status_led_red_blink_no_link, docs_status_led_green_blink_link_up, docs_status_led_magenta_blink_version_mismatch, docs_status_led_blue_blink_wifi_update, docs_status_led_off_no_light [EXTRACTED 1.00]
- **Link loss and recovery: failsafe, LED green-to-red, discovery channel re-link, pairing** — readme_failsafe, readme_pairing, docs_status_led_link_lost, docs_status_led_discovery_channel_relink, docs_user_journey_home_screen [INFERRED 0.85]
- **OTA firmware update flow: menu, hotspot, LED states, probation rollback, secrets** — readme_wireless_flashing, docs_user_journey_firmware_update, docs_status_led_firmware_update_indication, docs_user_journey_rollback, docs_user_journey_secrets [INFERRED 0.85]
- **Battery monitoring: voltage divider and NTC temperature sense into ADC pins** — hardware_remote_mainboard_fab_remote_mainboard_schematic_r7, hardware_remote_mainboard_fab_remote_mainboard_schematic_r8, hardware_remote_mainboard_fab_remote_mainboard_schematic_c6, hardware_remote_mainboard_fab_remote_mainboard_schematic_r6, hardware_remote_mainboard_fab_remote_mainboard_schematic_th1, hardware_remote_mainboard_fab_remote_mainboard_schematic_jp3, hardware_remote_mainboard_fab_remote_mainboard_schematic_j6, hardware_remote_mainboard_fab_remote_mainboard_schematic_u1 [INFERRED 0.85]
- **USB/battery power path: charge, source select, power switch, 3V3 and 5V rails** — hardware_remote_mainboard_fab_remote_mainboard_schematic_j1, hardware_remote_mainboard_fab_remote_mainboard_schematic_f1, hardware_remote_mainboard_fab_remote_mainboard_schematic_u3, hardware_remote_mainboard_fab_remote_mainboard_schematic_j2, hardware_remote_mainboard_fab_remote_mainboard_schematic_f2, hardware_remote_mainboard_fab_remote_mainboard_schematic_q2, hardware_remote_mainboard_fab_remote_mainboard_schematic_d1, hardware_remote_mainboard_fab_remote_mainboard_schematic_q1, hardware_remote_mainboard_fab_remote_mainboard_schematic_sw1, hardware_remote_mainboard_fab_remote_mainboard_schematic_q3, hardware_remote_mainboard_fab_remote_mainboard_schematic_u4, hardware_remote_mainboard_fab_remote_mainboard_schematic_u5 [INFERRED 0.85]

## Communities (143 total, 7 thin omitted)

### Community 0 - "Runtime Settings Storage"
Cohesion: 0.06
Nodes (53): settingsFieldCount(), dumpSettings(), endServoCalibrationPreview(), initSettingsStore(), loadStoredSettings(), previewServoCalibration(), readAllFields(), resetSettingsToDefaults() (+45 more)

### Community 1 - "Joystick Calibration Wizard"
Cohesion: 0.06
Nodes (36): computeCenterRaw(), isPlausibleRestSample(), suggestDeadzone(), JoystickCalibrationScreen, _centerX, _centerY, _maxX, _maxY (+28 more)

### Community 2 - "U8g2 Screen Driver"
Cohesion: 0.06
Nodes (28): Sh1106ScreenDriver, Ssd1306ScreenDriver, Ssd1309ScreenDriver, U8g2ScreenDriver::clear(), U8g2ScreenDriver::init(), U8g2ScreenDriver::queueFrame(), U8g2ScreenDriver::sendFrameNow(), U8g2ScreenDriver::sendQueuedFrameIfDue() (+20 more)

### Community 3 - "Receiver Link Recovery"
Cohesion: 0.10
Nodes (37): LinkChannelPhase, Discovery, Operational, LinkDiscoveryWindows, campAfterMs, discoveryMs, operationalMs, nextLinkChannelPhase() (+29 more)

### Community 4 - "test_esc_logic.cpp"
Cohesion: 0.17
Nodes (18): computeEscMicros(), isEscRequestChangeSignificant(), canonical(), expectedAboveCenter(), expectedBelowCenter(), test_a_change_of_the_deadband_or_more_is_acted_on(), test_a_change_smaller_than_the_deadband_is_ignored(), test_a_return_to_neutral_is_never_ignored() (+10 more)

### Community 5 - "Remote And Car Diagrams"
Cohesion: 0.07
Nodes (51): Remote screens and menu diagram, Boot screen, DEBUG switch on the handset, Drive Mode screen, Firmware Update screen, Remote handset layout, Home screen, car linked (NOT ARMED), Home screen, no car yet (SEARCHING) (+43 more)

### Community 6 - "steps"
Cohesion: 0.07
Nodes (26): concurrency, cancel-in-progress, group, environment, runs-on, steps, name, url (+18 more)

### Community 7 - "Response Tuning Screen"
Cohesion: 0.10
Nodes (26): activeSettings(), nextTuningParameter(), TuningAxis, Steering, Throttle, tuningAxisTitle(), TuningParameter, Deadzone (+18 more)

### Community 8 - "test_servo_logic.cpp"
Cohesion: 0.16
Nodes (13): computeServoMicros(), test_center_command_returns_neutral_without_trim(), test_each_side_scales_to_its_own_travel(), test_extreme_trim_saturates_at_pulse_range(), test_full_commands_reach_travel_stops(), test_just_left_of_center_below_center(), test_just_right_of_center_exceeds_center(), test_out_of_range_commands_clamp() (+5 more)

### Community 9 - "TelemetryLink.h"
Cohesion: 0.14
Nodes (10): VersionMode::begin(), currentCarVersionStatus(), VersionMode, _shownCarStatus, _shownCarVersion, builtFirmwareVersion(), CarVersionStatus, Known (+2 more)

### Community 10 - "Channel Scan Scoring"
Cohesion: 0.10
Nodes (31): accumulateChannelScores(), addNetworkToScores(), channelQualityName(), ChannelScores, apCount, score, strongestDisturbance, totalApCount (+23 more)

### Community 11 - "EspNowDriver.cpp"
Cohesion: 0.10
Nodes (18): wasResetUnplanned(), addPeer(), applyLinkPhyMode(), applyTransmitPowerLimit(), enableStandardAndLongRangeReception(), espNowErrorToString(), formatMac(), initEspNow() (+10 more)

### Community 12 - "DashboardMode"
Cohesion: 0.12
Nodes (15): DashboardMode, _carBatteryLow, _jitterMs, _lastRepaintAt, LINKED_REPAINT_INTERVAL_MS, LOSS_WINDOW_MS, _lossPercent, _lossWindowBase (+7 more)

### Community 13 - "Board Charger And Assembly"
Cohesion: 0.10
Nodes (35): Remote main board assembly drawing (component placement), U3 footprint placement (MCP73831-2-OT Li-ion charger), Unlabelled large button footprint (left, bottom edge), Unlabelled large button footprint (right, bottom edge), C1 4.7uF (charger input), C2 4.7uF (charger output), D2 CHG charge LED (red), D6 ON power LED (yellow-green) (+27 more)

### Community 14 - "Board MCU And Controls"
Cohesion: 0.09
Nodes (34): J7 footprint placement (LSTICK left joystick connector), J8 footprint placement (RSTICK right joystick connector), SW2 footprint placement (DEBUG slide switch), U1 footprint placement (ESP32-S3-WROOM-1U-N8 (MCU module)), U2 footprint placement (USBLC6-2SC6 USB ESD protection), C10 100nF (LSTICK_X filter), C11 100nF (LSTICK_Y filter), C12 100nF (RSTICK_X filter) (+26 more)

### Community 15 - "Home Screen Drawing"
Cohesion: 0.08
Nodes (30): chargeReminder(), DashboardData, carBatteryLow, carBatteryPercent, carBatteryVoltage, carSignalStrengthDbm, debugMode, hasCarBatteryReading (+22 more)

### Community 16 - "Firmware Update Flow"
Cohesion: 0.09
Nodes (36): showUploadProgress(), keepAliveDuringUpload(), runCarFirmwareUpdateUntilRestart(), appendSessionLog(), clearSessionLog(), dumpRetainedSessionLog(), dumpRetainedStatusLines(), initSessionLog() (+28 more)

### Community 17 - "test_joystick_send_logic.cpp"
Cohesion: 0.15
Nodes (21): afterJoystickSend(), isAxisAtRest(), isJoystickAtRest(), shouldSendJoystickSample(), test_crossing_from_forward_to_reverse_sends_immediately(), test_deflected_throttle_keeps_repeating_with_steering_centred(), test_first_sample_always_sends(), test_held_steering_sends_every_tick() (+13 more)

### Community 18 - "Shared Types And Mode Machine"
Cohesion: 0.15
Nodes (5): CommandRequest, EnterFirmwareUpdate, None, VersionScreen, WifiPingScreen

### Community 19 - "Screen Drawing Utilities"
Cohesion: 0.14
Nodes (18): getFlashUsedPercent(), getFreeHeapBytes(), getRamUsedPercent(), ScreenDriver, H, W, drawLinkFooter(), drawSignalBars() (+10 more)

### Community 20 - "test_home_state_logic.cpp"
Cohesion: 0.09
Nodes (27): signalBarCount(), BatteryToCharge, batteryToCharge(), Both, Car, None, Remote, HomeState (+19 more)

### Community 21 - "Named sizes of the remote's printed parts"
Cohesion: 0.09
Nodes (21): Antenna blank (`parts/antenna_blank.step`), Antenna nut (`parts/antenna_nut.step`), Back panel (`parts/panel.step`), Board clamp (`parts/clamp_short.step`, `parts/clamp_long.step`), Centering tool (`parts/centering_tool.step`), Fit test (`parts/fit_test.step`), Front with the side walls (`parts/front.step`), Grip shell (`parts/grip_left.step`, `parts/grip_right.step`) (+13 more)

### Community 22 - "Telemetry Link State"
Cohesion: 0.07
Nodes (21): TelemetryLink, _freshReport, _lastRejectedAtMs, _lastReportAtMs, _lastSequenceNumber, _latest, _latestLatencyMs, _lostReportCount (+13 more)

### Community 23 - "Screen Driver Calls"
Cohesion: 0.20
Nodes (12): driveModeMaxThrottlePercent(), getScreenDriver(), DebugScreen, drawDebugFooter(), drawDebugHeader(), DriveModeScreen, drawPage(), driveModeName (+4 more)

### Community 24 - "Channel Advertise And Sync"
Cohesion: 0.10
Nodes (22): advertiseChannelAtStartup(), isCarAnsweringOnLastChannel(), scanForQuietestChannel(), armAdvertisementListener(), ChannelAdvertisementPacket, channel, magic, initChannelBroadcast() (+14 more)

### Community 25 - "Named sizes of the printed parts"
Cohesion: 0.03
Nodes (69): Accessory rail (`parts/accessory_rail.step`), Antenna nut (`parts/antenna_nut.step`), Arm ball, printed in place (`parts/arm_ball.step`), Ball end spacer (`parts/steer_spacer.step`), Battery frame (`parts/battery_frame.step`), Battery rail (`parts/battery_rail.step`), Brace (`parts/brace.step`), Bump stop (`parts/bump_stop_3.step`, `parts/bump_stop_4.step`, `parts/bump_stop_5.step`) (+61 more)

### Community 26 - "Vehicle Command Receiver"
Cohesion: 0.10
Nodes (14): VehicleCommandReceiver, _armingCount, _echoReceivedAtMicros, _echoTimestampMicros, _failsafeAppliedAfter, _failsafeTripCount, _lastTelemetryAtMs, _loggedRejectedPacketCount (+6 more)

### Community 27 - "VehicleData"
Cohesion: 0.17
Nodes (12): VehicleData, escSpeed, linkMode, protocolVersion, request, sequenceNumber, servoDirectionReversed, servoLeftTravelMicros (+4 more)

### Community 28 - "Battery Voltage Logic"
Cohesion: 0.09
Nodes (37): applyBatteryCalibration(), batteryMillivoltsFromAdc(), batteryPercentFromMillivolts(), isPackReading(), smoothBatteryMillivolts(), steadiedBatteryPercent(), updateLowVoltageWarning(), emptyCell() (+29 more)

### Community 29 - "addplate.py"
Cohesion: 0.16
Nodes (15): assembly_items(), check_places(), free_uuid_tags(), highest(), main(), shift_of(), mesh_file(), model_object() (+7 more)

### Community 30 - "Board Boost And Regulators"
Cohesion: 0.15
Nodes (23): F3 footprint placement (250mA resettable fuse (+5V_BOOST to +5V)), L1 footprint placement (10uH boost inductor), U4 footprint placement (AP2112K-3.3 LDO regulator), U5 footprint placement (MT3608 boost converter), C15 10uF (boost input), C16 22uF (boost output), C3 10uF (VSYS_SW bulk), D3 SS14 boost rectifier (+15 more)

### Community 31 - "Start Kick Throttle Tests"
Cohesion: 0.12
Nodes (25): rampedEscMicros(), startKickMicros(), holdRequest(), test_a_brake_is_never_kicked(), test_a_brake_on_a_rolling_car_takes_effect_in_one_pass(), test_a_car_still_rolling_is_not_kicked(), test_a_failsafe_neutral_does_not_forget_that_the_car_is_rolling(), test_a_gentle_reverse_start_is_kicked_backwards() (+17 more)

### Community 32 - "Board Battery Protection"
Cohesion: 0.13
Nodes (22): F2 footprint placement (1.5A resettable fuse (BAT_CONN to BAT_FUSED)), J2 footprint placement (BATTERY 1S connector), J6 footprint placement (NTC PROBE connector (do not populate)), Q2 footprint placement (AO3401A P-MOSFET (battery reverse-polarity protection)), TH1 footprint placement (10k NTC thermistor (on board)), C5 100nF (BAT_TEMP filter), C6 100nF (BAT_SENSE filter), F2 1.5A resettable fuse (BAT_CONN to BAT_FUSED) (+14 more)

### Community 33 - "Board MCU Support Parts"
Cohesion: 0.11
Nodes (22): J5 footprint placement (UART header (GND, UART_5V, UART_TX_EXT, UART_RX_EXT)), LED1 footprint placement (SK6812MINI RGB status LED), SW5 footprint placement (BOOT button), SW6 footprint placement (RESET button), C7 1uF (EN to GND), D5 B5819W Schottky (VBUS / UART_5V), J5 UART header (GND, UART_5V, UART_TX_EXT, UART_RX_EXT), LED1 SK6812MINI RGB status LED (+14 more)

### Community 34 - "test_servo_calibration_logic.cpp"
Cohesion: 0.15
Nodes (12): clampServoTravelMicros(), stepServoTravelMicros(), stepServoTrimMicros(), withSteeringDirectionSwapped(), test_step_moves_by_one_step_each_way(), test_swapping_direction_keeps_each_limit_on_its_physical_stop(), test_swapping_direction_twice_restores_the_calibration(), test_travel_can_be_widened_past_the_default() (+4 more)

### Community 35 - "Calibration Flow"
Cohesion: 0.15
Nodes (13): makeNeutralCommand(), CalibrationFlow, _active, _cursor, _cursorState, _joystick, LISTED_ITEM_COUNT, LISTED_ITEM_NAMES (+5 more)

### Community 36 - "Board Expansion Terminal"
Cohesion: 0.12
Nodes (21): J9 footprint placement (EXPANSION 9-pin screw terminal), J9 EXPANSION 9-pin screw terminal, Net EXT_IO2 (U1 IO2), Net EXT_IO21 (U1 IO21), Net EXT_IO39 (U1 IO39), Net EXT_IO40 (U1 IO40), Net EXT_IO41 (U1 IO41), Net EXT_IO42 (U1 IO42) (+13 more)

### Community 37 - "WiFi Ping Mode"
Cohesion: 0.15
Nodes (11): WifiPingMode, _deliveryAtBegin, _lastScreenUpdate, _lastSendTime, PING_RTT_UNSET, _prevRtt, _rttSampleTotal, _rttSum (+3 more)

### Community 38 - "Input Conditioning Tests"
Cohesion: 0.10
Nodes (28): conditionAxis(), shapeDeflection(), commandAbove(), commandBelow(), linearAxis(), test_full_power_matches_the_unlimited_conditioning(), test_deadzone_edge_returns_center(), test_expo_preserves_full_deflection() (+20 more)

### Community 39 - "Code Patterns & Project Guidelines"
Cohesion: 0.15
Nodes (10): build_src_filter (platformio.ini board membership), Code Patterns & Project Guidelines, L1 comm layer (comm/), L2 app layer (app/), L2 ui layer (ui/), ScreenDriver (base contract example), OLED 2.42" 128x64 I2C SSD1309, Layout and configuration (src/ by altitude, src/config tuning) (+2 more)

### Community 40 - "Telemetry Data Fields"
Cohesion: 0.10
Nodes (18): TelemetryData, batteryMillivolts, commandNoiseFloorDbm, commandRssiDbm, echoHeldMicros, echoTimestampMicros, failsafeTripCount, firmwareVersion (+10 more)

### Community 41 - "RemoteLinkLog"
Cohesion: 0.08
Nodes (29): WifiPingMode::begin(), cappedUptimeSeconds(), logCarHealthIfDue(), sendCarTelemetry(), getSelectedChannel(), RemoteLinkLog, _carUptimeKnown, _carUptimeSeconds (+21 more)

### Community 42 - "Radio Signal Monitor"
Cohesion: 0.14
Nodes (17): getPeerNoiseFloorDbm(), getPeerSignalStrengthDbm(), initRadioLinkMonitor(), isBroadcastAddress(), isPeerSignalCurrent(), notePeerFrame(), onFrameSent(), onPromiscuousFrame() (+9 more)

### Community 43 - "Link Quality Statistics"
Cohesion: 0.14
Nodes (18): computeLossPercent(), computeRoundTripMicros(), countLostFrames(), hasCarRebooted(), takeCounterIncrease(), test_a_gap_counts_the_missing_commands(), test_a_repeated_sequence_number_loses_nothing(), test_consecutive_commands_lose_nothing() (+10 more)

### Community 44 - "stop_unless"
Cohesion: 0.19
Nodes (9): BedMesh, object_and_part_id(), object_block(), read_stl_rounded(), stop_unless(), at_height(), item_transform(), main() (+1 more)

### Community 45 - "ServoCalibrationScreen.cpp"
Cohesion: 0.27
Nodes (4): barValueWithinRange(), ServoCalibrationScreen, _calibration, _stepState

### Community 46 - "Standstill Estimate"
Cohesion: 0.21
Nodes (16): brakeStoppingFactor(), creditStoppingTime(), escOffsetFromNeutral(), isAtStandstill(), isOutsideEscNeutralBand(), noteBraking(), noteDriving(), shapedEscMicros() (+8 more)

### Community 47 - "ThrottleShapingState"
Cohesion: 0.10
Nodes (21): AutoReversePhase, Braking, Idle, Releasing, AutoReverseState, nextReverseOnlyBrakes, phase, phaseStartedAtMs (+13 more)

### Community 48 - "formatFirmwareVersion"
Cohesion: 0.22
Nodes (8): formatFirmwareVersion(), isReleaseBuild(), isSameFirmwareVersion(), test_a_build_past_a_release_shows_how_far_past(), test_a_release_is_shown_as_its_tag(), test_only_an_unchanged_tagged_build_is_a_release(), test_the_longest_version_fits_the_text_buffer(), test_versions_differing_in_any_field_are_different()

### Community 49 - "TransmitterOperatingMode"
Cohesion: 0.12
Nodes (18): openTransmitterMenu(), TransmitterOperatingMode, Calibration, CarBattery, Dashboard, Debug, DriveModeSelect, FirmwareUpdate (+10 more)

### Community 50 - "ReceiverLinkRecovery"
Cohesion: 0.12
Nodes (15): ReceiverLinkRecovery, _advertisedChannel, _advertisedChannelPending, _advertisementHeardAt, _appliedLinkMode, _awaitingCommandAfterAdvertisement, _channelPhase, _joinedChannelAt (+7 more)

### Community 51 - "CarBatterySelector.cpp"
Cohesion: 0.15
Nodes (9): CarBatterySelector, CarBatterySelector::savedValue(), DriveTrainChoice, driveTrain, footer, isSaved, text, title (+1 more)

### Community 52 - "unity"
Cohesion: 0.06
Nodes (40): rebootSecondsRemaining(), LoopGapMonitor, _hasPreviousPass, _previousPassAtMs, afterSessionLogAppend(), isValidSessionLogIndex(), SessionLogIndex, lineCount (+32 more)

### Community 53 - "Board 3V3 And Screen"
Cohesion: 0.19
Nodes (17): J3 footprint placement (OLED header (pin order selectable)), J4 footprint placement (SCREEN JST connector), C14 100nF (LED1 decoupling), C4 22uF (3V3 output), C9 100nF (3V3 decoupling), J3 OLED header (pin order selectable), J4 SCREEN JST connector, JP1 PIN1 GND/3V3 solder jumper (+9 more)

### Community 54 - "part"
Cohesion: 0.07
Nodes (38): _blade(), _facing_aside(), _hung_blade(), _knob(), every_part(), _spinning(), whole_car(), _faint_bottom_plate() (+30 more)

### Community 55 - "Arming Logic"
Cohesion: 0.20
Nodes (12): isArmed(), isNeutralThrottleCommand(), nextArmingCount(), test_armed_state_persists_through_any_command(), test_band_edges_are_neutral(), test_exact_center_is_neutral(), test_full_throttle_and_full_brake_are_not_neutral(), test_held_full_throttle_never_arms() (+4 more)

### Community 56 - "CommandMailbox"
Cohesion: 0.12
Nodes (13): CommandMailbox, _gapPending, _lastSequenceNumber, _mux, _pending, _pendingAvailable, everReceivedCommand, lastCommandAtMs (+5 more)

### Community 57 - "Firmware Update Request Logic"
Cohesion: 0.15
Nodes (18): makeCommand(), makeFirmwareUpdateRequest(), didCarEnterUpdateMode(), FirmwareUpdateRequestRun, isRunning, startedAtMs, isFirmwareUpdateRequest(), isFirmwareUpdateRequestHeld() (+10 more)

### Community 58 - "test_drive_mode_logic.cpp"
Cohesion: 0.08
Nodes (43): DriveMode, Average, FullPower, Slow, SuperSlow, Turtle, driveModeAtIndex(), driveModeName() (+35 more)

### Community 60 - "test_menu_cursor_logic.cpp"
Cohesion: 0.06
Nodes (50): detectHeldAxisStep(), heldAxisDirection(), heldAxisStepDueAfterMs(), applyMenuCursorStep(), detectMenuCursorStep(), firstVisibleMenuRow(), MenuCursorState, held (+42 more)

### Community 61 - "app.js"
Cohesion: 0.04
Nodes (69): advanceTime(), AXES, buttonWith(), camera, capitalized(), car, CARD_PICTURE, cardHeading() (+61 more)

### Community 62 - "Car Parts And Receiver"
Cohesion: 0.17
Nodes (15): Discovery channel fallback and automatic re-link (LinkDiscoveryConfig.h), Green -> red: link lost, RX watchdog trips, ESC forced neutral, 2S LiPo battery, 3650 3900KV brushless motor + 60A ESC set, Car parts (subtotal 232.99), Drivetrain and chassis parts (differentials, gears, shafts, wheels, shocks), ESP32-S3-DevKitC-1 board (WROOM-1U), Steering servo (+7 more)

### Community 63 - "User Journey And Navigation"
Cohesion: 0.14
Nodes (18): Status LED (onboard WS2812), CalibrationFlow::updateRunning() swallows Rhold, Drive Mode screen (limit applied on the remote), DriveModeConfig.h (throttle caps and floor), Menu rows that need the car ("no car"), Navigation map (Boot -> Home -> Menu -> Radio/System), Remote user journey, Saved settings (remote flash) and Reset Settings (+10 more)

### Community 64 - "NavigationInput.cpp"
Cohesion: 0.19
Nodes (12): isCarFirmwareUpdateUnderway(), millisSinceLastVehicleCommand(), initButton(), currentNavigationGesture(), gestureName(), initNavigationInput(), logNavigationActivity(), updateNavigationInput() (+4 more)

### Community 65 - "LogLine"
Cohesion: 0.16
Nodes (12): DebugLogger, LogLine, Event, OwnHealthStatus, PeerHealthStatus, StreamSample, logSerial(), statusLineKind() (+4 more)

### Community 66 - "Board Power Path"
Cohesion: 0.23
Nodes (15): Q1 footprint placement (AO3401A P-MOSFET (VBAT to VSYS, gate on VBUS)), Q3 footprint placement (AO3401A P-MOSFET (power switch, VSYS to VSYS_SW)), SW1 footprint placement (POWER slide switch), C17 1uF (VSYS bypass), C18 1uF (VSYS to PWR_GATE, soft start), D1 B5819W Schottky (VBUS to VSYS), Net PWR_GATE, Net PWR_SW (+7 more)

### Community 67 - "TelemetryLink.cpp"
Cohesion: 0.18
Nodes (3): isCurrentProtocolPacket(), roundedMillisFromMicros(), test_microseconds_round_to_the_nearest_millisecond()

### Community 68 - "Throttle Test Logic"
Cohesion: 0.16
Nodes (11): ThrottleLimit, floorPerMille, ratePerMille, computeThrottleTestCommand(), stepThrottleTestPercent(), test_full_level_in_full_power_reaches_wire_ends(), test_level_clamps_at_both_ends(), test_levels_rise_monotonically() (+3 more)

### Community 69 - "LinkModeController"
Cohesion: 0.20
Nodes (8): LinkModeController, CONFIRM_TIMEOUT_MS, _lastSeenTelemetryCount, REQUEST_GIVE_UP_MS, _requestAt, _switchAt, modeName(), setOutgoingLinkMode()

### Community 70 - "bambu.py"
Cohesion: 0.17
Nodes (12): grid_columns(), move_in_assembly(), moved_item(), move_in_model(), moved_item(), plate_blocks(), plate_of_each_copy(), shifted() (+4 more)

### Community 71 - "bought_meshes.py"
Cohesion: 0.08
Nodes (39): ball_head(), ball_of_a_head(), center_shaft(), coupler(), curb(), differential(), drive_gear(), drive_shaft() (+31 more)

### Community 72 - "motion.py"
Cohesion: 0.08
Nodes (30): pose(), posed(), spun_about_z(), then(), times(), transposed(), turn_about_x(), turn_about_z() (+22 more)

### Community 73 - "FirmwareUpdateMode"
Cohesion: 0.10
Nodes (21): FirmwareUpdateMode::begin(), FirmwareUpdateMode, _carRequestStartedAtMs, CarUpdateStage, NotRequested, Requesting, Unanswered, Underway (+13 more)

### Community 74 - "State"
Cohesion: 0.50
Nodes (4): State, Menu, ResultPause, Running

### Community 75 - "Firmware Update Screen"
Cohesion: 0.35
Nodes (3): FirmwareUpdateScreen::showCarRequested(), drawPageAndSendNow(), FirmwareUpdateScreen

### Community 76 - ".show"
Cohesion: 0.43
Nodes (3): BootScreen, clampedPercent(), drawBootScreen()

### Community 77 - "LinkPhyMode"
Cohesion: 0.11
Nodes (19): linkModeFromWire(), linkModeToWire(), LinkPhyMode, LongRange, Standard, rxShouldAdopt(), shouldRevertToStandard(), toggledLinkMode() (+11 more)

### Community 78 - "guides.py"
Cohesion: 0.29
Nodes (8): address_of(), cards(), for_template(), _picture_data(), rows_seen_from(), switch(), wiring_of_both(), rows()

### Community 79 - "LED States And OTA Docs"
Cohesion: 0.24
Nodes (9): Firmware update mode LED states (blue, cyan, fast cyan, red), LED state table (white, red, green, magenta, blue, cyan), Magenta blink: packet size / protocol version mismatch, Firmware Update (OTA over board hotspot), Home screen (car state: SEARCHING, UPDATE, NOT ARMED, LINK LOST), Rollback / FIRMWARE_PROBATION_MS (30 s), Secrets: LocalSecrets.example.h -> LocalSecrets.h, src/config/LocalSecrets.h (+1 more)

### Community 80 - "Remote Parts And Controls"
Cohesion: 0.22
Nodes (8): 1S Li-ion cell, Analog joystick modules, Parts list (EUR), Remote parts (subtotal 59.00), Shared parts (subtotal 15.00), Toggle switch, Voltage sensor modules 30k/7.5k, Waveshare ESP32-S3-DevKitC-1 board

### Community 81 - "Board USB Input"
Cohesion: 0.27
Nodes (10): F1 footprint placement (1.1A resettable fuse (VBUS_CONN to VBUS)), J1 footprint placement (USB-C receptacle), F1 1.1A resettable fuse (VBUS_CONN to VBUS), J1 USB-C receptacle, Net CC1, Net CC2, Net VBUS_CONN, R1 5.1k (CC1 pull-down) (+2 more)

### Community 82 - "ModeSelectMenu"
Cohesion: 0.13
Nodes (14): MenuRow, available, name, value, ModeSelectMenu, _cursor, _cursorState, Result (+6 more)

### Community 83 - "Auto Reverse Sequence"
Cohesion: 0.27
Nodes (10): autoReverseMicros(), completeReverseSequence(), test_a_forward_pulse_inside_the_neutral_band_does_not_rearm_the_sequence(), test_a_pulse_inside_the_neutral_band_does_not_count_as_braking(), test_a_short_dab_of_brake_never_reaches_reverse(), test_driving_forward_again_rearms_the_sequence(), test_forward_passes_straight_through(), test_once_reversing_the_stick_passes_straight_through() (+2 more)

### Community 84 - "RebootMode.cpp"
Cohesion: 0.39
Nodes (4): RebootMode::begin(), RebootMode, _shownSecondsRemaining, _startedAtMs

### Community 85 - "SettingScreen"
Cohesion: 0.11
Nodes (22): SettingScreen, _exitRequested, chosenTransmitterMode(), beginMode(), gestureWithSwipes(), readJoystickX(), readJoystickY(), settingScreenFor() (+14 more)

### Community 87 - "steering_chapter.py"
Cohesion: 0.09
Nodes (29): as_context(), _arms_go_on(), _hubs_go_on(), shown_in(), _link_on_the_bench(), MetalLink, _plain(), _spacer() (+21 more)

### Community 88 - "byId"
Cohesion: 0.09
Nodes (49): aimCameraAt(), boughtListEntry(), boughtRow(), buildProgressBar(), byId(), chooseCrash(), choosePart(), colorsOpen() (+41 more)

### Community 89 - "Telemetry Report Window"
Cohesion: 0.25
Nodes (8): TelemetryLink::takeReportWindow(), ReportWindow, carLongestLoopMs, carLowestBatteryMillivolts, longestRoundTripMicros, roundTripSampleCount, roundTripSumMicros, shortestRoundTripMicros

### Community 90 - "Gestures: Tap, Double tap, Hold"
Cohesion: 0.43
Nodes (3): Gestures: Tap, Double tap, Hold, NavigationConfig.h (NAV_LONG_PRESS_MS, NAV_DOUBLE_TAP_WINDOW_MS), NavigationGestureLogic.h (gesture recogniser)

### Community 91 - "Make workflow (test, check, build, upload)"
Cohesion: 0.33
Nodes (6): Make workflow (test, check, build, upload), TRANSMITTER_MAC / RECEIVER_MAC, Quick start (make targets, PlatformIO Core), Release tagging (vMAJOR.MINOR.PATCH via make release), Version stamping from git release tag, MAC addresses in src/config/WifiConfig.h

### Community 92 - "numpy"
Cohesion: 0.10
Nodes (26): hex_key_2_5(), m4_lock_nut(), m4_screw(), pinion(), _shorter(), check(), count_open_edges(), print_footprint() (+18 more)

### Community 93 - "Round Trip Stats Drain"
Cohesion: 0.29
Nodes (7): TelemetryLink::drainRttStats(), RttDrainResult, lastRtt, maxMs, minMs, sampleCount, sumMs

### Community 94 - "add"
Cohesion: 0.09
Nodes (43): add(), addScaled(), anchorOf(), besideColors(), bodyLiftNow(), boughtPieceAt(), boxAround(), boxCorners() (+35 more)

### Community 95 - "ControlConfig.h"
Cohesion: 0.11
Nodes (10): DebugMode, Page, PAGE_COUNT, Joystick, PacketTrace, Telemetry, JoystickSender, _sendState (+2 more)

### Community 96 - "SteppedSettingSelector"
Cohesion: 0.13
Nodes (6): GearingSelector::savedValue(), GearingSelector, SteppedSettingSelector::begin(), SteppedSettingSelector, _chosenValue, _stepState

### Community 98 - "StatusLedDriver (src/drivers/debug)"
Cohesion: 0.29
Nodes (6): L0 drivers layer (drivers/), Reboot countdown in app/TransmitterModeMachine.cpp, STATUS_LED_USES_RGB_ORDER (per-board WS2812 byte order), setStatusLed / blinkStatusLed / updateStatusLed API, StatusLedDriver (src/drivers/debug), Reboot screen (5 s countdown, R2x cancels)

### Community 100 - "State"
Cohesion: 0.29
Nodes (7): State, AlignCenter, Complete, Direction, LeftLimit, RightLimit, TrimCenter

### Community 101 - "Esp32Pins.h"
Cohesion: 0.10
Nodes (20): initEsc(), setEscNeutral(), setThrottleCommand(), updateEsc(), writeEscMicros(), ActuatorPwmChannel, outputSignal, timer (+12 more)

### Community 102 - "markup.py"
Cohesion: 0.10
Nodes (23): attribute(), crash_list(), escape(), _grams(), guide_card(), guide_link(), hardware_icon(), hardware_row() (+15 more)

### Community 103 - "math"
Cohesion: 0.20
Nodes (17): cell(), cells_of(), is_near(), length(), _points_along(), read_layers(), runs_in_the_air(), _values() (+9 more)

### Community 104 - "tables.py"
Cohesion: 0.22
Nodes (9): plate_row(), chapter_of_each_hardware(), hardware_note(), hardware_row(), hardware_rows(), places_of(), plate_rows(), printed_chapter() (+1 more)

### Community 105 - "car_guide.py"
Cohesion: 0.09
Nodes (24): check_chapter_plates(), check_plates_hold_parts(), check_plates_told(), checked_plates(), drawn_meshes(), filament_by_material(), finished_note(), page_chapter() (+16 more)

### Community 106 - "re"
Cohesion: 0.37
Nodes (10): cut_information(), plate_number(), cut_out(), main(), mesh_files_to_drop(), new_filament_sequence(), new_model(), new_settings() (+2 more)

### Community 107 - "geometry.py"
Cohesion: 0.11
Nodes (21): along(), axes_with_x_along(), axes_with_y_from_to(), axes_with_z_along(), columns(), cross(), dot(), _square_to() (+13 more)

### Community 108 - "drawMesh"
Cohesion: 0.21
Nodes (19): beginPicture(), buffersOf(), bytesOf(), colorOf(), columnsOf(), drawAccessory(), drawEarlierHardware(), drawEdgeLines() (+11 more)

### Community 109 - "drivetrain.py"
Cohesion: 0.24
Nodes (6): _axle(), drive_shaft(), spinning(), wheel(), from_to(), drive_shaft_ends()

### Community 110 - "Corner"
Cohesion: 0.17
Nodes (5): distance(), root(), tilt_x_toward_z(), Corner, _rise()

### Community 111 - "mesh.py"
Cohesion: 0.14
Nodes (13): Building the guide, all_meshes(), _base64(), corner_normals(), meshes(), pack_all(), packed(), positions() (+5 more)

### Community 112 - "bought.py"
Cohesion: 0.13
Nodes (18): bought(), _bubble_rows(), _check_names(), check_sums(), _count_spools(), currency(), _is_group_heading(), _money() (+10 more)

### Community 113 - "hardware.py"
Cohesion: 0.13
Nodes (15): _arm_ball(), _arm_hinge(), _arm_turn(), at_end(), on_arm(), on_end(), _placed_arm(), rounded() (+7 more)

### Community 114 - "clamp"
Cohesion: 0.11
Nodes (22): advanceCrash(), clamp(), crashReading(), easeCamera(), entryAt(), onPointerMove(), onPointerUp(), onWheel() (+14 more)

### Community 115 - "crash_scenes.py"
Cohesion: 0.26
Nodes (16): _after_hit(), _curb(), _for_page(), _head_on(), _keys(), _landing(), _loose_for_page(), _lowest() (+8 more)

### Community 116 - "build.py"
Cohesion: 0.27
Nodes (6): build(), page_of(), parts_list(), text_of(), data_json(), fill()

### Community 117 - "crash.py"
Cohesion: 0.22
Nodes (14): _at_wheel(), _curb(), _drop_cm(), _drop_words(), _kmh(), _landing(), marks(), _of_end() (+6 more)

### Community 118 - "ThreeMF"
Cohesion: 0.16
Nodes (4): _attribute(), _connected(), _metadata(), ThreeMF

### Community 119 - "placeLabels"
Cohesion: 0.24
Nodes (10): alignInColumns(), clearedLineCanvas(), drawCrashArrow(), drawLeader(), drawPullLines(), labelBoxes(), placeLabels(), pushApart() (+2 more)

### Community 120 - "remote_guide.py"
Cohesion: 0.26
Nodes (7): grams_of(), named_plates(), read(), read_guide(), scenes_of(), show_earlier_hardware(), shows_front()

### Community 121 - "json"
Cohesion: 0.31
Nodes (5): _check_diagram(), page_of(), _read(), _scoped_diagram(), _with_pins()

### Community 122 - "acc.py"
Cohesion: 0.29
Nodes (8): accessories(), _drawn_parts(), _entry(), minutes_of(), _plate_words(), _time_and_grams(), _time_span(), plate_total_row()

### Community 123 - "on_rear_hub"
Cohesion: 0.40
Nodes (3): _rear_hub_set(), on_rear_hub(), rear_hub_turn()

### Community 124 - "TransmitterMenu.cpp"
Cohesion: 0.08
Nodes (31): currentValueText(), entryOpeningPage(), MenuEntry, debugOnly, mode, name, needsCar, opensPage (+23 more)

### Community 125 - "weights.py"
Cohesion: 0.27
Nodes (7): volume(), balance(), _drawn_pieces(), _group(), _joined(), _middle(), weigh()

### Community 126 - "isStep"
Cohesion: 0.13
Nodes (25): carCanMove(), chapterNumberAt(), crashedPiece(), crashFraming(), crashHasHit(), crashPieces(), drawnPiece(), driveTrainPieces() (+17 more)

### Community 127 - "3D-printed parts: print file, 3D model, assembly guide"
Cohesion: 0.18
Nodes (10): 3D-printed parts: print file, 3D model, assembly guide, Assembly guide conventions, Design process, Handling the print file, Hardware conventions, Printing rules, The car, The remote (+2 more)

### Community 128 - "wireViewer"
Cohesion: 0.23
Nodes (13): accessoryCard(), buildAccessoryCards(), closeViewer(), forgetViewerPointer(), onViewerKeyDown(), onViewerPointerMove(), openViewer(), repaintViewer() (+5 more)

### Community 129 - "LinkMode"
Cohesion: 0.25
Nodes (6): LinkMode::begin(), LinkMode, _lastSendTime, SEND_INTERVAL_MS, _shownApplied, _shownSwitching

### Community 130 - "DriveTrainLogic.h"
Cohesion: 0.24
Nodes (7): clampCarBatteryCellCount(), clampPinionTeeth(), stepCarBatteryCellCount(), stepPinionTeeth(), throttleForSameRoadSpeed(), test_battery_steps_stop_at_the_offered_range(), test_pinion_steps_stop_at_the_offered_range()

### Community 131 - "PingStats"
Cohesion: 0.22
Nodes (9): lossPercentOf(), PingStats, avgRttMs, currentRtt, jitter, maxRtt, minRtt, received (+1 more)

### Community 132 - "goTo"
Cohesion: 0.21
Nodes (13): buildMenu(), chapterGroup(), chapterHead(), chapterLabels(), colorOfMark(), crashLabels(), goTo(), hardwareLabels() (+5 more)

### Community 133 - "ControlConfig.h"
Cohesion: 0.22
Nodes (3): clampServoPulseMicros(), clampServoTrimMicros(), computeServoCenterMicros()

### Community 134 - ".show"
Cohesion: 0.33
Nodes (3): ThrottleTestScreen, _levelPercent, _stepState

### Community 135 - "SettingsStore.h"
Cohesion: 0.10
Nodes (12): DriveModeSelector::begin(), DriveModeSelector, _cursor, _cursorState, saveDriveMode(), SafetyMode::begin(), SafetyMode, _lastSendTime (+4 more)

### Community 136 - "Project"
Cohesion: 0.39
Nodes (3): Project, main(), name_line()

### Community 137 - "NavigationGestureState"
Cohesion: 0.25
Nodes (8): NavigationGestureState, longPressReported, pressedAtMs, secondPressPending, tapAwaitingSecond, tapReleasedAtMs, wasPressed, updateNavigationGesture()

### Community 139 - "poseOfGroup"
Cohesion: 0.40
Nodes (6): blendedPose(), entriesAround(), poseOfGroup(), shockChangeMm(), steerShare(), travelShare()

### Community 141 - "Item"
Cohesion: 0.33
Nodes (6): Item, JoystickAxis, ServoAlignment, SteeringFeel, ThrottleFeel, ThrottleTest

## Ambiguous Edges - Review These
- `Unlabelled large button footprint (left, bottom edge)` → `SW3 BTN_A illuminated button`  [AMBIGUOUS]
  hardware/remote-mainboard/fab/remote-mainboard-assembly-drawing.pdf · relation: references
- `Unlabelled large button footprint (right, bottom edge)` → `SW4 BTN_B illuminated button`  [AMBIGUOUS]
  hardware/remote-mainboard/fab/remote-mainboard-assembly-drawing.pdf · relation: references
- `Navigation map (Boot -> Home -> Menu -> Radio/System)` → `Toggle switch`  [AMBIGUOUS]
  parts.txt · relation: conceptually_related_to

## Knowledge Gaps
- **460 isolated node(s):** `LINKED_REPAINT_INTERVAL_MS`, `UNLINKED_REPAINT_INTERVAL_MS`, `LOSS_WINDOW_MS`, `_shownState`, `_lastRepaintAt` (+455 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1032 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **7 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `VehicleData` connect `VehicleData` to `Joystick Calibration Wizard`, `Calibration Flow`, `Esp32Pins.h`, `.show`, `Response Tuning Screen`, `LinkPhyMode`, `ServoCalibrationScreen.cpp`, `Shared Types And Mode Machine`, `CommandMailbox`, `Firmware Update Request Logic`, `Channel Advertise And Sync`, `ControlConfig.h`?**
  _High betweenness centrality (0.014) - this node is a cross-community bridge._
- **Are the 59 inferred relationships involving `Remote main board assembly drawing (component placement)` (e.g. with `C1 4.7uF (charger input)` and `C10 100nF (LSTICK_X filter)`) actually correct?**
  _`Remote main board assembly drawing (component placement)` has 59 INFERRED edges - model-reasoned connections that need verification._
- **What connects `LINKED_REPAINT_INTERVAL_MS`, `UNLINKED_REPAINT_INTERVAL_MS`, `LOSS_WINDOW_MS` to the rest of the system?**
  _460 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `Runtime Settings Storage` be split into smaller, more focused modules?**
  _Cohesion score 0.06201923076923077 - nodes in this community are weakly interconnected._
- **Why does `DashboardData` connect `Home Screen Drawing` to `Screen Drawing Utilities`, `test_home_state_logic.cpp`, `Screen Driver Calls`?**
  _High betweenness centrality (0.013) - this node is a cross-community bridge._

### Low-confidence Hints
_AMBIGUOUS edges — the extractor was unsure. Verify before acting on these._

- **What is the exact relationship between `Unlabelled large button footprint (left, bottom edge)` and `SW3 BTN_A illuminated button`?**
  _Edge tagged AMBIGUOUS (relation: references) - confidence is low._
- **What is the exact relationship between `Unlabelled large button footprint (right, bottom edge)` and `SW4 BTN_B illuminated button`?**
  _Edge tagged AMBIGUOUS (relation: references) - confidence is low._