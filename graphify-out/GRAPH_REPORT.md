# Graph Report - esp32-rc-car-project  (2027-01-01)

## Corpus Check
- 392 files · ~303,100 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 252 file(s) not represented in the graph (top: .step 121, .stl 109, (none) 9)
- WARNING: 252 of 659 files seen (38%) have no supported extractor and are missing from this graph entirely. It may look complete while representing only part of the codebase.

## Summary
- 4280 nodes · 10272 edges · 187 communities (178 shown, 9 thin omitted)
- Extraction: 84% EXTRACTED · 16% INFERRED · 0% AMBIGUOUS · INFERRED: 1647 edges (avg confidence: 0.86)
- Token cost: 246,232 input · 0 output

## Graph Freshness
- Built from commit: `3ac5115f`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- test_runtime_settings_logic.cpp
- JoystickCalibrationScreen
- U8g2 Screen Driver
- Receiver Link Recovery
- test_esc_logic.cpp
- Onboard WS2812 status LED (GPIO38, both boards)
- steps
- ResponseTuningScreen
- test_servo_logic.cpp
- TelemetryLink.h
- Channel Scan Scoring
- updateRecords
- DashboardMode
- Board Charger And Assembly
- Board MCU And Controls
- Home Screen Drawing
- Firmware Update Flow
- test_joystick_send_logic.cpp
- stdint
- Screen Drawing Utilities
- test_home_state_logic.cpp
- Named sizes of the remote's printed parts
- Telemetry Link State
- Screen Driver Calls
- EspNowDriver.cpp
- Named sizes of the printed parts
- Vehicle Command Receiver
- VehicleData
- Battery Voltage Logic
- addplate.py
- Board Boost And Regulators
- Start Kick Throttle Tests
- Board Battery Protection
- Board MCU Support Parts
- part
- ResponseTuningLogic.h
- Board Expansion Terminal
- WiFi Ping Mode
- Input Conditioning Tests
- Code Patterns & Project Guidelines
- Telemetry Data Fields
- RemoteLinkLog
- RadioLinkMonitor.cpp
- Link Quality Statistics
- stop_unless
- ServoCalibrationScreen
- Standstill Estimate
- ThrottleShapingState
- formatFirmwareVersion
- TransmitterOperatingMode
- ReceiverLinkRecovery
- DriveTrainLogic.h
- test_navigation_gesture_logic.cpp
- Board 3V3 And Screen
- chapters.py
- Arming Logic
- fitted.py
- Firmware Update Request Logic
- test_drive_mode_logic.cpp
- ScreenDriver.h
- test_menu_cursor_logic.cpp
- app.js
- Car Parts And Receiver
- User Journey And Navigation
- ScreenCleanMode.cpp
- DebugLogger.cpp
- Board Power Path
- TelemetryLink.cpp
- Throttle Test Logic
- math
- bambu.py
- bought_meshes.py
- motion.py
- FirmwareUpdateMode
- along_x
- Firmware Update Screen
- .show
- LinkPhyMode
- guides.py
- CarFaultMonitor
- Remote parts (subtotal 59.00)
- Board USB Input
- FaultsMode
- Auto Reverse Sequence
- RebootMode.cpp
- NavigationGesture
- arduino
- steering_chapter.py
- byId
- Telemetry Report Window
- test_joystick_calibration_logic.cpp
- Make workflow (test, check, build, upload)
- numpy
- Round Trip Stats Drain
- add
- ControlConfig.h
- SteppedSettingSelector
- test_idle_sleep_logic.cpp
- test_screen_clean_logic.cpp
- Esp32Pins.h
- markup.py
- math
- tables.py
- car_guide.py
- re
- geometry.py
- drawMesh
- FaultLogLogic.h
- Corner
- mesh.py
- bought.py
- hardware.py
- clamp
- crash_scenes.py
- soldering.py
- crash.py
- ThreeMF
- placeLabels
- remote_guide.py
- json
- test_stick_swipe_logic.cpp
- TransmitterModeScreens.cpp
- TransmitterMenu.cpp
- .show
- isStep
- 3D-printed parts: print file, 3D model, assembly guide
- wireViewer
- LinkMode
- test_car_fault_logic.cpp
- PingStats
- isStep
- isJoystickAtRest
- Calibration
- SettingsStore.h
- Project
- NavigationGestureState
- sys
- wireColors
- lint_firmware.py
- SettingsStore.cpp
- plate_of_each_copy
- RuntimeSettings
- test_usage_logic.cpp
- test_speedometer_logic.cpp
- Remote (transmitter) ESP32-S3-DevKitC-1
- InfoMode
- LoopGapMonitor
- detectHeldAxisStep
- UsageLog.cpp
- ConfigsMode
- getActiveSettings
- SettingUnit
- FaultScreen.cpp
- picture_aids.py
- test_settings_schema_logic.cpp
- TemperatureMedian
- test_drive_mode_click_logic.cpp
- buildSanitizedAxisTuning
- unity
- Car (receiver) ESP32-S3-DevKitC-1
- test_reboot_countdown_logic.cpp
- SafetyMode.cpp
- MenuValue
- DriveMode
- applyMenuCursorStep
- Fault
- SpeedometerView.cpp
- UsageLogic.h
- MenuEntry
- ChipSpaceDriver.cpp
- .update
- DriveTrainChoice
- FaultRecord
- computeRampedEscMicros
- State
- SleepScreen.cpp
- m4_screw
- _bearings
- View
- TransmitterMenuResult
- .setInverted
- ShapingRun
- stay_at_each
- CommandRequest
- ConfigRow

## God Nodes (most connected - your core abstractions)
1. `Remote main board assembly drawing (component placement)` - 88 edges
2. `Named sizes of the printed parts` - 69 edges
3. `part()` - 67 edges
4. `ScreenDriver` - 67 edges
5. `byId()` - 59 edges
6. `NavigationGesture` - 49 edges
7. `Net GND` - 49 edges
8. `getScreenDriver()` - 46 edges
9. `TelemetryLink` - 43 edges
10. `U8g2ScreenDriver` - 38 edges

## Surprising Connections (you probably didn't know these)
- `Toggle switch` --conceptually_related_to--> `Navigation map (Boot -> Home -> Menu -> Radio/System)`  [AMBIGUOUS]
  parts.txt → docs/user-journey.md
- `Controls: one-button gestures (Rtap, R2x, Rhold)` --semantically_similar_to--> `Gestures: Tap, Double tap, Hold`  [INFERRED] [semantically similar]
  README.md → docs/user-journey.md
- `Wireless flashing (OTA via board hotspot, rollback)` --semantically_similar_to--> `Firmware Update (OTA over board hotspot)`  [INFERRED] [semantically similar]
  README.md → docs/user-journey.md
- `test_every_key_fits_the_storage_and_is_used_once()` --calls--> `getSettingsFieldCount()`  [INFERRED]
  test/test_settings_schema_logic/test_settings_schema_logic.cpp → src/app/persistence/SettingsSchema.h
- `test_displayed_percent_matches_the_cap()` --calls--> `getDriveModeMaxThrottlePercent()`  [INFERRED]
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

## Communities (187 total, 9 thin omitted)

### Community 0 - "test_runtime_settings_logic.cpp"
Cohesion: 0.19
Nodes (15): buildDefaultRuntimeSettings(), buildSanitizedRuntimeSettings(), isValidDriveMode(), test_auto_sleep_is_on_by_default(), test_default_drive_mode_is_full_power(), test_default_drive_train_is_the_one_the_drive_modes_were_tuned_on(), test_default_servo_calibration_is_the_firmware_configuration(), test_defaults_match_the_firmware_configuration() (+7 more)

### Community 1 - "JoystickCalibrationScreen"
Cohesion: 0.13
Nodes (15): JoystickCalibrationScreen, _centerX, _centerY, _maxX, _maxY, _minX, _minY, _restMaxX (+7 more)

### Community 2 - "U8g2 Screen Driver"
Cohesion: 0.05
Nodes (31): Sh1106ScreenDriver, Ssd1306ScreenDriver, Ssd1309ScreenDriver, U8g2ScreenDriver::clear(), U8g2ScreenDriver::init(), U8g2ScreenDriver::isReadyForFrame(), U8g2ScreenDriver::queueFrame(), U8g2ScreenDriver::sendFrameNow() (+23 more)

### Community 3 - "Receiver Link Recovery"
Cohesion: 0.10
Nodes (37): computeSilenceForChannelSchedule(), computeSilenceWhileSearchingFromStart(), getNextLinkChannelPhase(), LinkChannelPhase, Discovery, Operational, LinkDiscoveryWindows, campAfterMs (+29 more)

### Community 4 - "test_esc_logic.cpp"
Cohesion: 0.18
Nodes (18): computeEscMicros(), isEscRequestChangeSignificant(), canonical(), expectedAboveCenter(), expectedBelowCenter(), test_a_change_of_the_deadband_or_more_is_acted_on(), test_a_change_smaller_than_the_deadband_is_ignored(), test_a_return_to_neutral_is_never_ignored() (+10 more)

### Community 5 - "Onboard WS2812 status LED (GPIO38, both boards)"
Cohesion: 0.11
Nodes (25): Boot screen, Drive Mode screen, Firmware Update screen, Home screen, car linked (NOT ARMED), Home screen, no car yet (SEARCHING), Home screen, ready (DRIVE MODE), Link lost screen (MOTOR HELD NEUTRAL), Menu screen (+17 more)

### Community 6 - "steps"
Cohesion: 0.07
Nodes (26): concurrency, cancel-in-progress, group, environment, runs-on, steps, name, url (+18 more)

### Community 7 - "ResponseTuningScreen"
Cohesion: 0.13
Nodes (15): saveSteeringTuning(), saveThrottleTuning(), ResponseTuningScreen, ADJUST_INTERVAL_MS, ADJUST_THRESHOLD_RAW, _axis, CURVE_STEP, DEADZONE_STEP (+7 more)

### Community 8 - "test_servo_logic.cpp"
Cohesion: 0.07
Nodes (24): clampServoPulseMicros(), clampServoTrimMicros(), computeServoCenterMicros(), computeServoMicros(), buildSwappedSteeringCalibration(), stepServoTrimMicros(), test_every_travel_step_moves_the_servo(), test_step_moves_by_one_step_each_way() (+16 more)

### Community 9 - "TelemetryLink.h"
Cohesion: 0.18
Nodes (10): VersionMode::begin(), getCurrentCarVersionStatus(), VersionMode, _shownCarStatus, _shownCarVersion, CarVersionStatus, Known, NotHeard (+2 more)

### Community 10 - "Channel Scan Scoring"
Cohesion: 0.10
Nodes (31): addNetworkToScores(), ChannelScores, apCount, score, strongestDisturbance, totalApCount, clampToByte(), findLeastBusyChannel() (+23 more)

### Community 11 - "updateRecords"
Cohesion: 0.11
Nodes (23): saveRecords(), updateRecords(), hasUnsavedSettings(), CarFaultLog, _countedDelivered, _countedUndelivered, _isMismatchLogged, _monitor (+15 more)

### Community 12 - "DashboardMode"
Cohesion: 0.09
Nodes (18): DashboardMode, _carBatteryLow, _clickState, _jitterMs, _lastRepaintAt, LINKED_REPAINT_INTERVAL_MS, LOSS_WINDOW_MS, _lossPercent (+10 more)

### Community 13 - "Board Charger And Assembly"
Cohesion: 0.10
Nodes (35): Remote main board assembly drawing (component placement), U3 footprint placement (MCP73831-2-OT Li-ion charger), Unlabelled large button footprint (left, bottom edge), Unlabelled large button footprint (right, bottom edge), C1 4.7uF (charger input), C2 4.7uF (charger output), D2 CHG charge LED (red), D6 ON power LED (yellow-green) (+27 more)

### Community 14 - "Board MCU And Controls"
Cohesion: 0.09
Nodes (34): J7 footprint placement (LSTICK left joystick connector), J8 footprint placement (RSTICK right joystick connector), SW2 footprint placement (DEBUG slide switch), U1 footprint placement (ESP32-S3-WROOM-1U-N8 (MCU module)), U2 footprint placement (USBLC6-2SC6 USB ESD protection), C10 100nF (LSTICK_X filter), C11 100nF (LSTICK_Y filter), C12 100nF (RSTICK_X filter) (+26 more)

### Community 15 - "Home Screen Drawing"
Cohesion: 0.08
Nodes (35): buildHomeStateText(), computeReadingWidth(), DashboardData, carBatteryLow, carBatteryPercent, carBatteryVoltage, carSignalStrengthDbm, debugMode (+27 more)

### Community 16 - "Firmware Update Flow"
Cohesion: 0.06
Nodes (41): showUploadProgress(), sleepUntilTouched(), keepAliveDuringUpload(), runCarFirmwareUpdateUntilRestart(), getBuiltFirmwareVersion(), logFirmwareStart(), initButton(), initNavigationInput() (+33 more)

### Community 17 - "test_joystick_send_logic.cpp"
Cohesion: 0.17
Nodes (16): buildStateAfterJoystickSend(), shouldSendJoystickSample(), test_crossing_from_forward_to_reverse_sends_immediately(), test_deflected_throttle_keeps_repeating_with_steering_centred(), test_first_sample_always_sends(), test_held_steering_sends_every_tick(), test_held_throttle_repeats_indefinitely(), test_held_throttle_repeats_on_the_cadence() (+8 more)

### Community 18 - "stdint"
Cohesion: 0.09
Nodes (3): computeCubedPerMille(), computeFullyBentPerMille(), DriveModeScreen

### Community 19 - "Screen Drawing Utilities"
Cohesion: 0.14
Nodes (13): ScreenDriver, H, W, drawOutputBar(), computeBarValue(), drawCalibrationBar(), drawCalibrationResult(), drawCalibrationStep() (+5 more)

### Community 20 - "test_home_state_logic.cpp"
Cohesion: 0.10
Nodes (26): getSignalBarCount(), BatteryToCharge, Both, Car, None, Remote, getBatteryToCharge(), getHomeStateFor() (+18 more)

### Community 21 - "Named sizes of the remote's printed parts"
Cohesion: 0.07
Nodes (26): Antenna blank (`parts/antenna_blank.step`), Antenna nut (`parts/antenna_nut.step`), Back panel (`parts/panel.step`), Board clamp (`parts/clamp_short.step`, `parts/clamp_long.step`), Centering tool (`parts/centering_tool.step`), Corner test (`parts/corner_test.step`), Fit test (`parts/fit_test.step`), Front with the side walls (`parts/front.step`) (+18 more)

### Community 22 - "Telemetry Link State"
Cohesion: 0.07
Nodes (21): TelemetryLink, _freshReport, _lastRejectedAtMs, _lastReportAtMs, _lastSequenceNumber, _latest, _latestLatencyMs, _lostReportCount (+13 more)

### Community 23 - "Screen Driver Calls"
Cohesion: 0.19
Nodes (12): getDriveModeMaxThrottlePercent(), getDriveModeName(), getScreenDriver(), showChoice(), DebugScreen, drawDebugFooter(), drawDebugHeader(), drawScreenFooter() (+4 more)

### Community 24 - "EspNowDriver.cpp"
Cohesion: 0.06
Nodes (47): findOperationalChannel(), joinCar(), rejoinCarOnLastChannel(), startRadioLinkToCar(), advertiseChannelAtStartup(), isCarAnsweringOnLastChannel(), scanForQuietestChannel(), isCarFirmwareUpdateUnderway() (+39 more)

### Community 25 - "Named sizes of the printed parts"
Cohesion: 0.03
Nodes (69): Accessory rail (`parts/accessory_rail.step`), Antenna nut (`parts/antenna_nut.step`), Arm ball, printed in place (`parts/arm_ball.step`), Ball end spacer (`parts/steer_spacer.step`), Battery frame (`parts/battery_frame.step`), Battery rail (`parts/battery_rail.step`), Brace (`parts/brace.step`), Bump stop (`parts/bump_stop_3.step`, `parts/bump_stop_4.step`, `parts/bump_stop_5.step`) (+61 more)

### Community 26 - "Vehicle Command Receiver"
Cohesion: 0.06
Nodes (28): CommandMailbox, _gapPending, _lastSequenceNumber, _mux, _pending, _pendingAvailable, Status, everReceivedCommand (+20 more)

### Community 27 - "VehicleData"
Cohesion: 0.08
Nodes (28): buildCommand(), buildNeutralCommand(), VehicleData, escSpeed, linkMode, protocolVersion, request, sequenceNumber (+20 more)

### Community 28 - "Battery Voltage Logic"
Cohesion: 0.09
Nodes (37): applyBatteryCalibration(), computeBatteryMillivoltsFromAdc(), computeBatteryPercentFromMillivolts(), computeSmoothedBatteryMillivolts(), computeSteadiedBatteryPercent(), isPackReading(), updateLowVoltageWarning(), emptyCell() (+29 more)

### Community 29 - "addplate.py"
Cohesion: 0.13
Nodes (19): assembly_items(), check_name(), check_places(), free_uuid_tags(), highest(), main(), shift_of(), mesh_file() (+11 more)

### Community 30 - "Board Boost And Regulators"
Cohesion: 0.15
Nodes (23): F3 footprint placement (250mA resettable fuse (+5V_BOOST to +5V)), L1 footprint placement (10uH boost inductor), U4 footprint placement (AP2112K-3.3 LDO regulator), U5 footprint placement (MT3608 boost converter), C15 10uF (boost input), C16 22uF (boost output), C3 10uF (VSYS_SW bulk), D3 SS14 boost rectifier (+15 more)

### Community 31 - "Start Kick Throttle Tests"
Cohesion: 0.15
Nodes (19): computeStartKickMicros(), holdRequest(), test_a_brake_is_never_kicked(), test_a_brake_on_a_rolling_car_takes_effect_in_one_pass(), test_a_car_still_rolling_is_not_kicked(), test_a_failsafe_neutral_does_not_forget_that_the_car_is_rolling(), test_a_gentle_reverse_start_is_kicked_backwards(), test_a_gentle_start_is_kicked_then_settles_to_the_stick() (+11 more)

### Community 32 - "Board Battery Protection"
Cohesion: 0.13
Nodes (22): F2 footprint placement (1.5A resettable fuse (BAT_CONN to BAT_FUSED)), J2 footprint placement (BATTERY 1S connector), J6 footprint placement (NTC PROBE connector (do not populate)), Q2 footprint placement (AO3401A P-MOSFET (battery reverse-polarity protection)), TH1 footprint placement (10k NTC thermistor (on board)), C5 100nF (BAT_TEMP filter), C6 100nF (BAT_SENSE filter), F2 1.5A resettable fuse (BAT_CONN to BAT_FUSED) (+14 more)

### Community 33 - "Board MCU Support Parts"
Cohesion: 0.11
Nodes (22): J5 footprint placement (UART header (GND, UART_5V, UART_TX_EXT, UART_RX_EXT)), LED1 footprint placement (SK6812MINI RGB status LED), SW5 footprint placement (BOOT button), SW6 footprint placement (RESET button), C7 1uF (EN to GND), D5 B5819W Schottky (VBUS / UART_5V), J5 UART header (GND, UART_5V, UART_TX_EXT, UART_RX_EXT), LED1 SK6812MINI RGB status LED (+14 more)

### Community 34 - "part"
Cohesion: 0.06
Nodes (36): _knob(), _knob_going_in(), _on_every_axle(), _bearings_on_the_bench(), pushed_in(), _front_arms_on_the_bench(), labeled(), part() (+28 more)

### Community 35 - "ResponseTuningLogic.h"
Cohesion: 0.10
Nodes (39): AxisTuning, centerRaw, deadzoneRaw, expoPerMille, maxRaw, minRaw, ratePerMille, computeCurveHeightAt() (+31 more)

### Community 36 - "Board Expansion Terminal"
Cohesion: 0.12
Nodes (21): J9 footprint placement (EXPANSION 9-pin screw terminal), J9 EXPANSION 9-pin screw terminal, Net EXT_IO2 (U1 IO2), Net EXT_IO21 (U1 IO21), Net EXT_IO39 (U1 IO39), Net EXT_IO40 (U1 IO40), Net EXT_IO41 (U1 IO41), Net EXT_IO42 (U1 IO42) (+13 more)

### Community 37 - "WiFi Ping Mode"
Cohesion: 0.15
Nodes (12): WifiPingMode::begin(), WifiPingMode, _deliveryAtBegin, _lastScreenUpdate, _lastSendTime, PING_RTT_UNSET, _prevRtt, _rttSampleTotal (+4 more)

### Community 38 - "Input Conditioning Tests"
Cohesion: 0.11
Nodes (27): computeConditionedAxis(), computeShapedDeflection(), commandAbove(), commandBelow(), linearAxis(), test_deadzone_edge_returns_center(), test_expo_preserves_full_deflection(), test_expo_softens_near_center() (+19 more)

### Community 39 - "Code Patterns & Project Guidelines"
Cohesion: 0.12
Nodes (12): build_src_filter (platformio.ini board membership), Code Patterns & Project Guidelines, L0 drivers layer (drivers/), L1 comm layer (comm/), L2 app layer (app/), L2 ui layer (ui/), Reboot countdown in app/TransmitterModeMachine.cpp, STATUS_LED_USES_RGB_ORDER (per-board WS2812 byte order) (+4 more)

### Community 40 - "Telemetry Data Fields"
Cohesion: 0.10
Nodes (18): TelemetryData, batteryMillivolts, commandNoiseFloorDbm, commandRssiDbm, echoHeldMicros, echoTimestampMicros, failsafeTripCount, firmwareVersion (+10 more)

### Community 41 - "RemoteLinkLog"
Cohesion: 0.14
Nodes (12): RemoteLinkLog, _carUptimeKnown, _carUptimeSeconds, _healthLoggedAtMs, _linkChangedAtMs, _linkUp, _loggedDeliveredCount, _loggedLostReportCount (+4 more)

### Community 42 - "RadioLinkMonitor.cpp"
Cohesion: 0.09
Nodes (32): getCappedUptimeSeconds(), logCarHealthIfDue(), sendCarTelemetry(), getSelectedChannel(), takeCounterIncrease(), getBatteryMillivolts(), getBatteryVoltage(), getLowestBatteryMillivolts() (+24 more)

### Community 43 - "Link Quality Statistics"
Cohesion: 0.15
Nodes (16): computeLossPercent(), computeRoundTripMicros(), countLostFrames(), hasCarRebooted(), test_a_gap_counts_the_missing_commands(), test_a_repeated_sequence_number_loses_nothing(), test_consecutive_commands_lose_nothing(), test_loss_percent_is_the_undelivered_share() (+8 more)

### Community 44 - "stop_unless"
Cohesion: 0.21
Nodes (9): BedMesh, object_and_part_id(), object_block(), read_stl_rounded(), stop_unless(), at_height(), item_transform(), main() (+1 more)

### Community 45 - "ServoCalibrationScreen"
Cohesion: 0.14
Nodes (11): ServoCalibrationScreen, _calibration, _isPictureOutdated, State, AlignCenter, Complete, Direction, LeftLimit (+3 more)

### Community 46 - "Standstill Estimate"
Cohesion: 0.21
Nodes (16): computeBrakeStoppingFactor(), computeEscOffsetFromNeutral(), creditStoppingTime(), isAtStandstill(), isOutsideEscNeutralBand(), noteBraking(), noteDriving(), computeShapedEscMicros() (+8 more)

### Community 47 - "ThrottleShapingState"
Cohesion: 0.12
Nodes (17): AutoReversePhase, Braking, Idle, Releasing, AutoReverseState, nextReverseOnlyBrakes, phase, phaseStartedAtMs (+9 more)

### Community 48 - "formatFirmwareVersion"
Cohesion: 0.23
Nodes (8): formatFirmwareVersion(), isReleaseBuild(), isSameFirmwareVersion(), test_a_build_past_a_release_shows_how_far_past(), test_a_release_is_shown_as_its_tag(), test_only_an_unchanged_tagged_build_is_a_release(), test_the_longest_version_fits_the_text_buffer(), test_versions_differing_in_any_field_are_different()

### Community 49 - "TransmitterOperatingMode"
Cohesion: 0.07
Nodes (30): TransmitterOperatingMode, AutoSleep, CarBattery, Configs, Dashboard, Debug, DriveModeSelect, Faults (+22 more)

### Community 50 - "ReceiverLinkRecovery"
Cohesion: 0.12
Nodes (15): ReceiverLinkRecovery, _advertisedChannel, _advertisedChannelPending, _advertisementHeardAt, _appliedLinkMode, _awaitingCommandAfterAdvertisement, _channelPhase, _joinedChannelAt (+7 more)

### Community 51 - "DriveTrainLogic.h"
Cohesion: 0.11
Nodes (13): CarBatterySelector, CarBatterySelector::getSavedValue(), GearingSelector::getSavedValue(), GearingSelector, saveCarBatteryCellCount(), savePinionTeeth(), clampCarBatteryCellCount(), clampPinionTeeth() (+5 more)

### Community 52 - "test_navigation_gesture_logic.cpp"
Cohesion: 0.25
Nodes (13): click(), sample(), test_double_tap_does_not_also_report_a_tap(), test_long_press_release_produces_no_tap(), test_long_press_reports_only_once_per_hold(), test_long_press_reports_while_still_held(), test_pending_tap_is_discarded_when_the_next_press_becomes_a_long_press(), test_release_alone_reports_nothing_until_the_double_tap_window_closes() (+5 more)

### Community 53 - "Board 3V3 And Screen"
Cohesion: 0.19
Nodes (17): J3 footprint placement (OLED header (pin order selectable)), J4 footprint placement (SCREEN JST connector), C14 100nF (LED1 decoupling), C4 22uF (3V3 output), C9 100nF (3V3 decoupling), J3 OLED header (pin order selectable), J4 SCREEN JST connector, JP1 PIN1 GND/3V3 solder jumper (+9 more)

### Community 54 - "chapters.py"
Cohesion: 0.09
Nodes (26): drive_train(), every_part(), _spinning(), whole_car(), _of_wheel(), _rear_hub_set(), faint_bottom_plate(), on_rear_hub() (+18 more)

### Community 55 - "Arming Logic"
Cohesion: 0.20
Nodes (12): getNextArmingCount(), isArmed(), isNeutralThrottleCommand(), test_armed_state_persists_through_any_command(), test_band_edges_are_neutral(), test_exact_center_is_neutral(), test_full_throttle_and_full_brake_are_not_neutral(), test_held_full_throttle_never_arms() (+4 more)

### Community 56 - "fitted.py"
Cohesion: 0.10
Nodes (24): _all_fitted(), _belongs_in(), _can_hold(), _drawn_hardware(), _fill_the_same_hole(), _fitted_by(), _holder(), _is_drawn() (+16 more)

### Community 57 - "Firmware Update Request Logic"
Cohesion: 0.17
Nodes (16): buildFirmwareUpdateRequest(), didCarEnterUpdateMode(), FirmwareUpdateRequestRun, isRunning, startedAtMs, isFirmwareUpdateRequest(), isFirmwareUpdateRequestHeld(), test_a_car_still_sending_telemetry_did_not_enter_update_mode() (+8 more)

### Community 58 - "test_drive_mode_logic.cpp"
Cohesion: 0.09
Nodes (36): buildThrottleLimitForDriveMode(), getDriveModeAtIndex(), getThrottleCapForDriveMode(), getTunedThrottleCapForDriveMode(), isLimitedDriveMode(), computeThrottleForSameRoadSpeed(), deflectionFor(), forEveryDriveTrain() (+28 more)

### Community 60 - "test_menu_cursor_logic.cpp"
Cohesion: 0.17
Nodes (18): computeFirstVisibleMenuRow(), detectMenuCursorStep(), MenuCursorState, held, seenCentred, stateWithStickSeenCentred(), stepAfterHolding(), test_a_held_stick_keeps_stepping() (+10 more)

### Community 61 - "app.js"
Cohesion: 0.03
Nodes (85): AXES, blendedPose(), boughtRow(), buffersOf(), buildMenu(), bytesOf(), camera, capitalized() (+77 more)

### Community 62 - "Car Parts And Receiver"
Cohesion: 0.17
Nodes (15): Discovery channel fallback and automatic re-link (LinkDiscoveryConfig.h), Green -> red: link lost, RX watchdog trips, ESC forced neutral, 2S LiPo battery, 3650 3900KV brushless motor + 60A ESC set, Car parts (subtotal 232.99), Drivetrain and chassis parts (differentials, gears, shafts, wheels, shocks), ESP32-S3-DevKitC-1 board (WROOM-1U), Steering servo (+7 more)

### Community 63 - "User Journey And Navigation"
Cohesion: 0.11
Nodes (24): Firmware update mode LED states (blue, cyan, fast cyan, red), LED state table (white, red, green, magenta, blue, cyan), Magenta blink: packet size / protocol version mismatch, Status LED (onboard WS2812), CalibrationFlow::updateRunning() swallows Rhold, Drive Mode screen (limit applied on the remote), DriveModeConfig.h (throttle caps and floor), Firmware Update (OTA over board hotspot) (+16 more)

### Community 64 - "ScreenCleanMode.cpp"
Cohesion: 0.24
Nodes (5): setScreenCleaned(), ScreenCleanMode::begin(), ScreenCleanMode, _state, dropPendingGesture()

### Community 65 - "DebugLogger.cpp"
Cohesion: 0.08
Nodes (28): DebugLogger, getStatusLineKind(), LogLine, Event, OwnHealthStatus, PeerHealthStatus, StreamSample, logSerial() (+20 more)

### Community 66 - "Board Power Path"
Cohesion: 0.23
Nodes (15): Q1 footprint placement (AO3401A P-MOSFET (VBAT to VSYS, gate on VBUS)), Q3 footprint placement (AO3401A P-MOSFET (power switch, VSYS to VSYS_SW)), SW1 footprint placement (POWER slide switch), C17 1uF (VSYS bypass), C18 1uF (VSYS to PWR_GATE, soft start), D1 B5819W Schottky (VBUS to VSYS), Net PWR_GATE, Net PWR_SW (+7 more)

### Community 67 - "TelemetryLink.cpp"
Cohesion: 0.15
Nodes (4): isCurrentProtocolPacket(), computeRoundedMillisFromMicros(), isPacketTraceEnabled(), test_microseconds_round_to_the_nearest_millisecond()

### Community 68 - "Throttle Test Logic"
Cohesion: 0.17
Nodes (11): ThrottleLimit, floorPerMille, ratePerMille, computeThrottleTestCommand(), stepThrottleTestPercent(), test_full_level_in_full_power_reaches_wire_ends(), test_level_clamps_at_both_ends(), test_levels_rise_monotonically() (+3 more)

### Community 69 - "math"
Cohesion: 0.14
Nodes (16): hex_adapter(), _hex_beside_the_slot(), jam_nut(), lock_screw(), _six_sided(), bearing_10_20_6(), hex_key(), washers() (+8 more)

### Community 70 - "bambu.py"
Cohesion: 0.26
Nodes (10): move_in_assembly(), moved_item(), move_in_model(), moved_item(), plate_blocks(), shifted(), main(), new_filament_sequence() (+2 more)

### Community 71 - "bought_meshes.py"
Cohesion: 0.08
Nodes (29): axle_pin(), ball_of_a_head(), center_shaft(), coupler(), curb(), drive_gear(), ground(), low_curb() (+21 more)

### Community 72 - "motion.py"
Cohesion: 0.07
Nodes (39): axes_with_y_from_to(), columns(), distance(), from_to(), pose(), posed(), root(), spun_about_z() (+31 more)

### Community 73 - "FirmwareUpdateMode"
Cohesion: 0.08
Nodes (21): FirmwareUpdateMode::begin(), FirmwareUpdateMode, _carRequestStartedAtMs, CarUpdateStage, NotRequested, Requesting, Unanswered, Underway (+13 more)

### Community 74 - "along_x"
Cohesion: 0.13
Nodes (18): ball_head(), differential(), drive_shaft(), link_rod(), m4_lock_nut(), rim(), wheel_nut(), board_wire() (+10 more)

### Community 75 - "Firmware Update Screen"
Cohesion: 0.36
Nodes (4): FirmwareUpdateScreen::showCarRequested(), drawPage(), drawPageAndSendNow(), FirmwareUpdateScreen

### Community 76 - ".show"
Cohesion: 0.52
Nodes (3): BootScreen, clampPercent(), drawBootScreen()

### Community 77 - "LinkPhyMode"
Cohesion: 0.08
Nodes (30): getModeName(), LinkModeController, _applied, CONFIRM_TIMEOUT_MS, _confirmed, _desired, _lastSeenTelemetryCount, REQUEST_GIVE_UP_MS (+22 more)

### Community 78 - "guides.py"
Cohesion: 0.15
Nodes (14): build(), page_of(), parts_list(), text_of(), address_of(), cards(), for_template(), _picture_data() (+6 more)

### Community 79 - "CarFaultMonitor"
Cohesion: 0.12
Nodes (20): CarFaultMonitor, _car, _isCarKnown, _lastReportAtMs, _longestSilenceMs, _wasCarThereAtWindowStart, _wasChannelBad, CarStart (+12 more)

### Community 80 - "Remote parts (subtotal 59.00)"
Cohesion: 0.12
Nodes (18): ScreenDriver (base contract example), Gestures: Tap, Double tap, Hold, NavigationConfig.h (NAV_LONG_PRESS_MS, NAV_DOUBLE_TAP_WINDOW_MS), NavigationGestureLogic.h (gesture recogniser), Remote user journey, Screen-by-screen gesture table, 1S Li-ion cell, Analog joystick modules (+10 more)

### Community 81 - "Board USB Input"
Cohesion: 0.27
Nodes (10): F1 footprint placement (1.1A resettable fuse (VBUS_CONN to VBUS)), J1 footprint placement (USB-C receptacle), F1 1.1A resettable fuse (VBUS_CONN to VBUS), J1 USB-C receptacle, Net CC1, Net CC2, Net VBUS_CONN, R1 5.1k (CC1 pull-down) (+2 more)

### Community 82 - "FaultsMode"
Cohesion: 0.12
Nodes (17): FaultsMode::begin(), FaultsMode, _history, _list, _rows, _values, getFaultHistory(), MenuRow (+9 more)

### Community 83 - "Auto Reverse Sequence"
Cohesion: 0.27
Nodes (10): computeAutoReverseMicros(), completeReverseSequence(), test_a_forward_pulse_inside_the_neutral_band_does_not_rearm_the_sequence(), test_a_pulse_inside_the_neutral_band_does_not_count_as_braking(), test_a_short_dab_of_brake_never_reaches_reverse(), test_driving_forward_again_rearms_the_sequence(), test_forward_passes_straight_through(), test_once_reversing_the_stick_passes_straight_through() (+2 more)

### Community 84 - "RebootMode.cpp"
Cohesion: 0.36
Nodes (4): RebootMode::begin(), RebootMode, _shownSecondsRemaining, _startedAtMs

### Community 85 - "NavigationGesture"
Cohesion: 0.10
Nodes (33): updateIdleSleep(), isScreenCleanedThisSession(), isRemoteTouched(), detectGestureWithSwipes(), enterDashboard(), enterFirstTransmitterMode(), enterModeSelect(), isCarBeingDriven() (+25 more)

### Community 87 - "steering_chapter.py"
Cohesion: 0.09
Nodes (26): as_context(), _arms_go_on(), _hubs_go_on(), shown_in(), _wheel_links_go_on(), hub_screw_axis(), post_screw_axis(), _cover_plate_goes_on() (+18 more)

### Community 88 - "byId"
Cohesion: 0.09
Nodes (52): aimCameraAt(), barsAtTheBottom(), boughtListEntry(), buildAccessoryCards(), buildProgressBar(), byId(), chooseCrash(), choosePiece() (+44 more)

### Community 89 - "Telemetry Report Window"
Cohesion: 0.25
Nodes (8): TelemetryLink::takeReportWindow(), ReportWindow, carLongestLoopMs, carLowestBatteryMillivolts, longestRoundTripMicros, roundTripSampleCount, roundTripSumMicros, shortestRoundTripMicros

### Community 90 - "test_joystick_calibration_logic.cpp"
Cohesion: 0.14
Nodes (15): computeCenterRaw(), computeSuggestedDeadzone(), isPlausibleRestSample(), test_center_is_integer_mean(), test_center_no_samples_returns_midpoint(), test_center_truncates_toward_zero(), test_deadzone_floored_when_quiet(), test_deadzone_never_negative_on_inverted_bounds() (+7 more)

### Community 91 - "Make workflow (test, check, build, upload)"
Cohesion: 0.33
Nodes (6): Make workflow (test, check, build, upload), TRANSMITTER_MAC / RECEIVER_MAC, Quick start (make targets, PlatformIO Core), Release tagging (vMAJOR.MINOR.PATCH via make release), Version stamping from git release tag, MAC addresses in src/config/WifiConfig.h

### Community 92 - "numpy"
Cohesion: 0.08
Nodes (31): hex_key_1_5(), hex_key_2_5(), pinion(), check(), count_open_edges(), print_footprint(), read_stl(), volume_and_center() (+23 more)

### Community 93 - "Round Trip Stats Drain"
Cohesion: 0.29
Nodes (7): TelemetryLink::takeRttStats(), RttDrainResult, lastRtt, maxMs, minMs, sampleCount, sumMs

### Community 94 - "add"
Cohesion: 0.09
Nodes (46): add(), addScaled(), besideColors(), bodyLiftNow(), boxAround(), boxCorners(), boxMiddle(), cameraAxes() (+38 more)

### Community 95 - "ControlConfig.h"
Cohesion: 0.19
Nodes (7): DebugMode, Page, PAGE_COUNT, Joystick, PacketTrace, Telemetry, togglePacketTrace()

### Community 96 - "SteppedSettingSelector"
Cohesion: 0.13
Nodes (6): SleepTimeSelector::getSavedValue(), SleepTimeSelector, SteppedSettingSelector::begin(), SteppedSettingSelector, _chosenValue, _stepState

### Community 98 - "test_idle_sleep_logic.cpp"
Cohesion: 0.14
Nodes (12): isSleepDue(), saveSleepIdleSeconds(), buildDefaultAutoSleep(), buildSanitizedAutoSleep(), clampSleepIdleSeconds(), stepSleepIdleSeconds(), test_a_step_changes_the_time_by_one_increment(), test_idle_time_counts_on_when_millis_wraps() (+4 more)

### Community 100 - "test_screen_clean_logic.cpp"
Cohesion: 0.13
Nodes (18): buildStartedScreenClean(), getNextScreenCleanPhase(), ScreenCleanPhase, Announced, Cleaning, CutShort, Over, ScreenCleanState (+10 more)

### Community 101 - "Esp32Pins.h"
Cohesion: 0.11
Nodes (20): initEsc(), setEscNeutral(), setThrottleCommand(), updateEsc(), writeEscMicros(), ActuatorPwmChannel, outputSignal, timer (+12 more)

### Community 102 - "markup.py"
Cohesion: 0.09
Nodes (25): weight_map(), attribute(), crash_list(), escape(), expected_result(), _grams(), guide_card(), guide_link() (+17 more)

### Community 103 - "math"
Cohesion: 0.19
Nodes (17): cell(), cells_of(), is_near(), length(), _points_along(), read_layers(), runs_in_the_air(), _values() (+9 more)

### Community 104 - "tables.py"
Cohesion: 0.13
Nodes (17): accessories(), _drawn_parts(), _entry(), minutes_of(), _plate_words(), _time_and_grams(), _time_span(), chapter_of_each_hardware() (+9 more)

### Community 105 - "car_guide.py"
Cohesion: 0.09
Nodes (25): check_chapter_plates(), check_plates_hold_parts(), check_plates_told(), checked_plates(), drawn_meshes(), filament_by_material(), finished_note(), is_needed() (+17 more)

### Community 106 - "re"
Cohesion: 0.28
Nodes (12): changed_layer_ranges(), plate_number(), main(), without_object(), cut_out(), main(), mesh_files_to_drop(), new_filament_sequence() (+4 more)

### Community 107 - "geometry.py"
Cohesion: 0.10
Nodes (22): _rod_is_cut(), drive_shaft(), along(), axes_with_x_along(), axes_with_z_along(), cross(), dot(), _square_to() (+14 more)

### Community 108 - "drawMesh"
Cohesion: 0.27
Nodes (14): beginPicture(), colorOf(), columnsOf(), drawAccessory(), drawEdgeLines(), drawFaces(), drawFaintPieces(), drawMesh() (+6 more)

### Community 109 - "FaultLogLogic.h"
Cohesion: 0.16
Nodes (16): addFault(), computeCappedDetail(), FaultHistory, count, layoutVersion, records, session, findFaultOfThisSession() (+8 more)

### Community 110 - "Corner"
Cohesion: 0.19
Nodes (3): tilt_x_toward_z(), Corner, _rise()

### Community 111 - "mesh.py"
Cohesion: 0.14
Nodes (14): Building the guide, all_meshes(), _base64(), corner_normals(), meshes(), pack_all(), packed(), positions() (+6 more)

### Community 112 - "bought.py"
Cohesion: 0.13
Nodes (18): bought(), _bubble_rows(), _check_names(), check_sums(), _count_spools(), currency(), _is_group_heading(), _money() (+10 more)

### Community 113 - "hardware.py"
Cohesion: 0.10
Nodes (20): _arm_ball(), _arm_hinge(), _arm_turn(), at_end(), _top_of_ring_gear(), on_arm(), on_end(), _placed_arm() (+12 more)

### Community 114 - "clamp"
Cohesion: 0.12
Nodes (23): advanceCrash(), clamp(), crashReading(), drawFrame(), easeCamera(), isTurnedOver(), lowerPicture(), onPointerMove() (+15 more)

### Community 115 - "crash_scenes.py"
Cohesion: 0.24
Nodes (17): _after_hit(), _curb(), for_page(), _for_page(), _head_on(), _keys(), _landing(), _loose_for_page() (+9 more)

### Community 116 - "soldering.py"
Cohesion: 0.15
Nodes (12): _between(), _digit(), digits(), grip_and_cable(), handle(), insert(), insert_tip(), _lathe_upward() (+4 more)

### Community 117 - "crash.py"
Cohesion: 0.22
Nodes (14): _at_wheel(), _curb(), _drop_cm(), _drop_words(), _kmh(), _landing(), marks(), _of_end() (+6 more)

### Community 118 - "ThreeMF"
Cohesion: 0.16
Nodes (4): _attribute(), _connected(), _metadata(), ThreeMF

### Community 119 - "placeLabels"
Cohesion: 0.12
Nodes (24): alignBesidePieces(), alignInColumns(), alignInRows(), anchorOf(), anchorTowards(), clearedLineCanvas(), cornersOfPiece(), drawCrashArrow() (+16 more)

### Community 120 - "remote_guide.py"
Cohesion: 0.12
Nodes (17): all_meshes(), grams_of(), named_plates(), read(), read_guide(), scenes_of(), show_earlier_hardware(), shows_front() (+9 more)

### Community 121 - "json"
Cohesion: 0.27
Nodes (7): _all_wiring(), _check_diagram(), page_of(), pins_of(), _read(), _scoped_diagram(), _with_pins()

### Community 122 - "test_stick_swipe_logic.cpp"
Cohesion: 0.24
Nodes (14): detectGestureWithStickSwipes(), StickSwipeState, held, seenCentred, centredState(), gesture(), pushAndHold(), test_a_brief_glitch_does_not_swipe() (+6 more)

### Community 123 - "TransmitterModeScreens.cpp"
Cohesion: 0.14
Nodes (5): computeUsedPercent(), formatMegabytes(), formatSpace(), InfoScreen, WifiPingScreen

### Community 124 - "TransmitterMenu.cpp"
Cohesion: 0.19
Nodes (14): findEntryOpeningPage(), getChosenTransmitterMode(), getCurrentValueText(), getPageTitle(), MenuPage, Radio, Steering, System (+6 more)

### Community 125 - ".show"
Cohesion: 0.20
Nodes (15): ChipInfo, celsius, mac, space, computeBarHeight(), drawCentredIn(), drawChipSpace(), drawChipTemperatures() (+7 more)

### Community 126 - "isStep"
Cohesion: 0.13
Nodes (25): asTheViewerWants(), colorOfMark(), crashedPiece(), crashHasHit(), crashPieces(), cross(), drawnPiece(), driveTrainPieces() (+17 more)

### Community 127 - "3D-printed parts: print file, 3D model, assembly guide"
Cohesion: 0.18
Nodes (10): 3D-printed parts: print file, 3D model, assembly guide, Assembly guide conventions, Design process, Handling the print file, Hardware conventions, Printing rules, The car, The remote (+2 more)

### Community 128 - "wireViewer"
Cohesion: 0.36
Nodes (9): accessoryCard(), forgetViewerPointer(), onViewerKeyDown(), onViewerPointerMove(), openViewer(), repaintViewer(), turnViewer(), wireViewer() (+1 more)

### Community 129 - "LinkMode"
Cohesion: 0.22
Nodes (7): LinkMode::begin(), LinkMode, _lastSendTime, SEND_INTERVAL_MS, _shownApplied, _shownSwitching, LinkModeScreen

### Community 130 - "test_car_fault_logic.cpp"
Cohesion: 0.22
Nodes (16): faultOfWindow(), hearAfter(), hearSteadilyFor(), test_a_bad_stretch_is_found_once(), test_a_failsafe_with_the_link_up_is_a_signal_gap(), test_a_first_switch_on_is_no_loss_of_power(), test_a_healthy_car_has_no_fault(), test_a_restart_nobody_asked_for_keeps_its_reason() (+8 more)

### Community 131 - "PingStats"
Cohesion: 0.22
Nodes (9): computeLossPercentOf(), PingStats, avgRttMs, currentRtt, jitter, maxRtt, minRtt, received (+1 more)

### Community 132 - "isStep"
Cohesion: 0.10
Nodes (34): advanceTime(), carCanMove(), chapterLabels(), chapterNumberAt(), crashLabels(), entryAt(), goTo(), hardwareLabels() (+26 more)

### Community 133 - "isJoystickAtRest"
Cohesion: 0.16
Nodes (14): applyThrottleGate(), buildTouchRest(), isAxisAtRest(), isJoystickAtRest(), test_steering_neutrality_is_measured_from_the_steering_centre(), test_stick_at_its_own_rest_point_is_neutral(), test_throttle_neutrality_is_measured_from_the_throttle_centre(), test_a_drifted_rest_point_opens_the_gate() (+6 more)

### Community 134 - "Calibration"
Cohesion: 0.11
Nodes (16): Calibration, ServoAlignment, SteeringCurve, SteeringFeel, Sticks, ThrottleCurve, ThrottleFeel, ThrottleTest (+8 more)

### Community 135 - "SettingsStore.h"
Cohesion: 0.09
Nodes (12): AutoSleepMode, AutoSleepMode::begin(), DriveModeSelector::begin(), DriveModeSelector, _cursor, _cursorState, saveAutoSleep(), SettingScreen (+4 more)

### Community 136 - "Project"
Cohesion: 0.39
Nodes (3): Project, main(), name_line()

### Community 137 - "NavigationGestureState"
Cohesion: 0.29
Nodes (7): NavigationGestureState, longPressReported, pressedAtMs, secondPressPending, tapAwaitingSecond, tapReleasedAtMs, wasPressed

### Community 139 - "wireColors"
Cohesion: 0.16
Nodes (18): buttonWith(), cameraOfStep(), closeFramingOf(), colorsOpen(), crashFraming(), designButton(), framingOf(), keptLooks() (+10 more)

### Community 140 - "lint_firmware.py"
Cohesion: 0.15
Nodes (10): git_output(), version_defines(), adapt_for_clang(), check_layers_and_lengths(), find_clang_tidy(), find_pio(), main(), read_build_commands() (+2 more)

### Community 141 - "SettingsStore.cpp"
Cohesion: 0.21
Nodes (14): getSettingsFieldCount(), dumpSettings(), endServoCalibrationPreview(), initSettingsStore(), loadStoredSettings(), previewServoCalibration(), readAllFields(), resetSettingsToDefaults() (+6 more)

### Community 142 - "plate_of_each_copy"
Cohesion: 0.18
Nodes (4): grid_columns(), plate_of_each_copy(), Move, Removal

### Community 143 - "RuntimeSettings"
Cohesion: 0.13
Nodes (10): JoystickSender, _sendState, RuntimeSettings, autoSleep, driveMode, driveTrain, servo, steering (+2 more)

### Community 144 - "test_usage_logic.cpp"
Cohesion: 0.19
Nodes (11): buildUsageAfterSwitchOn(), isSessionKept(), formatSessionsAgo(), assertSessionReads(), test_a_dropped_session_leaves_nothing_to_the_next(), test_a_session_under_a_minute_is_not_kept(), test_driving_time_goes_on_across_the_switch(), test_sessions_are_named_in_words() (+3 more)

### Community 145 - "test_speedometer_logic.cpp"
Cohesion: 0.23
Nodes (10): buildNeedleSweepTo(), computeNeedlePercent(), isNeedleSweeping(), assertPoint(), test_a_change_during_a_sweep_goes_on_from_where_the_needle_is(), test_a_sweep_is_over_after_its_time(), test_dial_runs_from_left_over_the_top_to_the_right(), test_needle_never_passes_its_goal_or_turns_back() (+2 more)

### Community 146 - "Remote (transmitter) ESP32-S3-DevKitC-1"
Cohesion: 0.20
Nodes (16): Remote screens and menu diagram, DEBUG switch on the handset, Remote handset layout, Stick gestures: Y, Rtap, R2x, Rhold, Left stick (throttle, menu cursor Y), ON / OFF power switch, Right stick (steering, click = R button), Status LED on the handset (+8 more)

### Community 147 - "InfoMode"
Cohesion: 0.17
Nodes (10): InfoMode::begin(), InfoMode, _page, REPAINT_INTERVAL_MS, _shownAtMs, getNextInfoPage(), InfoPage, ChipTemperature (+2 more)

### Community 148 - "LoopGapMonitor"
Cohesion: 0.22
Nodes (8): LoopGapMonitor, _hasPreviousPass, _longestGapMs, _previousPassAtMs, test_a_gap_spanning_the_window_boundary_is_still_measured(), test_a_new_window_forgets_the_old_longest_gap(), test_first_pass_has_no_gap_to_measure(), test_longest_gap_is_kept_over_shorter_ones()

### Community 149 - "detectHeldAxisStep"
Cohesion: 0.20
Nodes (9): computeHeldAxisStepDueMs(), detectHeldAxisStep(), getHeldAxisDirection(), test_hold_waits_for_delay_then_repeats_at_interval(), test_push_steps_once_held_past_minimum(), test_release_and_push_again_starts_over(), test_rest_never_steps(), test_single_sample_glitch_never_steps() (+1 more)

### Community 150 - "UsageLog.cpp"
Cohesion: 0.24
Nodes (8): initRecords(), buildCurrentUsage(), initUsageLog(), readStoredUsage(), saveUsage(), storeUsage(), updateUsageLog(), readChipCelsius()

### Community 151 - "ConfigsMode"
Cohesion: 0.22
Nodes (7): ConfigsMode, _cursorState, _firstField, ConfigsMode::begin(), getSettingCount(), getSettingLabel(), ConfigsScreen

### Community 152 - "getActiveSettings"
Cohesion: 0.32
Nodes (5): getThrottleDuringClick(), getActiveSettings(), isThrottleNearRest(), isDriveModeButtonPressed(), test_near_rest_covers_the_push_of_a_click()

### Community 153 - "SettingUnit"
Cohesion: 0.15
Nodes (13): SettingUnit, Cells, DriveModeName, Micros, OnOff, PerMille, Raw, Seconds (+5 more)

### Community 154 - "FaultScreen.cpp"
Cohesion: 0.26
Nodes (10): drawOccurrence(), drawTextRow(), FaultScreen, FaultText, advice, label, meaning, formatDetail() (+2 more)

### Community 155 - "picture_aids.py"
Cohesion: 0.27
Nodes (7): on_the_table(), _pin(), cut_ring(), _cut_toward_x(), cut_wall(), _half_circle(), _half_wall_outline()

### Community 156 - "test_settings_schema_logic.cpp"
Cohesion: 0.20
Nodes (7): formatSetting(), formatSettingValue(), assertReadsAs(), test_every_key_fits_the_storage_and_is_used_once(), test_every_setting_fits_one_line_with_a_gap(), test_values_carry_their_unit(), test_what_is_written_is_read_back()

### Community 157 - "TemperatureMedian"
Cohesion: 0.21
Nodes (9): TemperatureMedian, _counts, HIGHEST_CELSIUS, LOWEST_CELSIUS, _total, test_a_short_hot_moment_does_not_move_it(), test_median_is_the_middle_value(), test_nothing_measured_has_no_median() (+1 more)

### Community 158 - "test_drive_mode_click_logic.cpp"
Cohesion: 0.24
Nodes (7): isDriveModeClick(), clickAt(), test_a_bounce_does_not_count(), test_a_press_begun_while_driving_stays_without_effect(), test_a_press_counts_once(), test_a_press_while_driving_does_not_count(), test_the_next_press_counts_again()

### Community 159 - "buildSanitizedAxisTuning"
Cohesion: 0.24
Nodes (12): buildSanitizedAxisTuning(), clampSetting(), isValidAxisTuning(), test_anything_sanitised_is_valid(), test_defaults_are_themselves_valid(), test_in_range_tuning_is_valid(), test_out_of_range_tuning_is_rejected(), test_sanitising_clamps_rather_than_rejects() (+4 more)

### Community 160 - "unity"
Cohesion: 0.22
Nodes (5): buildRecordSpace(), assertReadsAs(), test_a_full_store_has_nothing_free(), test_space_reads_in_the_unit_that_fits(), test_the_spare_page_is_not_counted()

### Community 161 - "Car (receiver) ESP32-S3-DevKitC-1"
Cohesion: 0.33
Nodes (10): Car wiring diagram, ESC BEC 5 V supply, Car (receiver) ESP32-S3-DevKitC-1, Common GND point, ESC (throttle PWM on GPIO6), 2S LiPo 7.4 V battery, Motor, Status LED (WS2812, onboard, GPIO38) (+2 more)

### Community 162 - "test_reboot_countdown_logic.cpp"
Cohesion: 0.29
Nodes (5): computeRebootSecondsRemaining(), test_each_second_shows_for_a_whole_second(), test_the_countdown_starts_at_its_full_length(), test_the_last_second_shows_one(), test_the_restart_is_due_when_the_countdown_ends()

### Community 163 - "SafetyMode.cpp"
Cohesion: 0.24
Nodes (5): SafetyMode::begin(), SafetyMode, _lastSendTime, SEND_INTERVAL_MS, SafetyScreen

### Community 164 - "MenuValue"
Cohesion: 0.20
Nodes (10): MenuValue, AutoSleep, CarBattery, DriveMode, LongRange, None, Pinion, RadioMode (+2 more)

### Community 165 - "DriveMode"
Cohesion: 0.22
Nodes (10): DriveMode, Average, FullPower, Slow, SuperSlow, Turtle, getIndexOfDriveMode(), getNextDriveMode() (+2 more)

### Community 166 - "applyMenuCursorStep"
Cohesion: 0.22
Nodes (9): applyMenuCursorStep(), MenuCursorStep, Next, None, Previous, test_cursor_wraps_at_both_ends(), test_no_step_leaves_the_cursor_alone(), test_single_row_list_never_moves() (+1 more)

### Community 167 - "Fault"
Cohesion: 0.22
Nodes (9): Fault, BadChannel, CarLostPower, CarRestarted, CarSignalGap, LinkLost, None, NotCompatible (+1 more)

### Community 168 - "SpeedometerView.cpp"
Cohesion: 0.39
Nodes (6): buildSpeedometerPoint(), drawCentredRightOfDial(), drawDial(), drawNeedle(), drawSpeedometer(), drawSpoke()

### Community 169 - "UsageLogic.h"
Cohesion: 0.25
Nodes (5): isUsageSaveDue(), computeRunningMinutes(), test_a_restart_counts_on(), test_a_very_long_session_stops_at_the_highest_value(), test_time_counts_in_whole_minutes()

### Community 170 - "MenuEntry"
Cohesion: 0.25
Nodes (8): MenuEntry, debugOnly, mode, name, needsCar, opensPage, page, value

### Community 171 - "ChipSpaceDriver.cpp"
Cohesion: 0.43
Nodes (3): readChipSpace(), readFirmwareSpace(), readRecordSpace()

### Community 172 - ".update"
Cohesion: 0.29
Nodes (6): isBackGesture(), Result, Exit, None, Selected, test_only_a_long_press_or_a_left_swipe_goes_back()

### Community 173 - "DriveTrainChoice"
Cohesion: 0.29
Nodes (6): DriveTrainChoice, driveTrain, footer, isSaved, text, title

### Community 174 - "FaultRecord"
Cohesion: 0.33
Nodes (6): FaultRecord, detail, fault, minutesAfterStart, session, times

### Community 175 - "computeRampedEscMicros"
Cohesion: 0.33
Nodes (6): computeRampedEscMicros(), test_changing_side_ramps_out_from_neutral(), test_no_time_passing_moves_nothing_away_from_neutral(), test_ramp_limits_movement_away_from_neutral(), test_ramp_stops_at_the_target(), test_releasing_the_throttle_is_never_delayed()

### Community 176 - "State"
Cohesion: 0.33
Nodes (6): State, Complete, MeasureCenter, Release, SweepX, SweepY

### Community 179 - "_bearings"
Cohesion: 0.50
Nodes (3): _bearings(), _gears(), _labeled_gears()

### Community 180 - "View"
Cohesion: 0.50
Nodes (4): View, Detail, Empty, List

### Community 181 - "TransmitterMenuResult"
Cohesion: 0.50
Nodes (4): TransmitterMenuResult, Closed, ModeChosen, StillOpen

### Community 183 - "ShapingRun"
Cohesion: 0.50
Nodes (4): ShapingRun, nowMs, pulseMicros, state

### Community 185 - "CommandRequest"
Cohesion: 0.67
Nodes (3): CommandRequest, EnterFirmwareUpdate, None

### Community 186 - "ConfigRow"
Cohesion: 0.67
Nodes (3): ConfigRow, label, value

## Ambiguous Edges - Review These
- `Unlabelled large button footprint (left, bottom edge)` → `SW3 BTN_A illuminated button`  [AMBIGUOUS]
  hardware/remote-mainboard/fab/remote-mainboard-assembly-drawing.pdf · relation: references
- `Unlabelled large button footprint (right, bottom edge)` → `SW4 BTN_B illuminated button`  [AMBIGUOUS]
  hardware/remote-mainboard/fab/remote-mainboard-assembly-drawing.pdf · relation: references
- `Navigation map (Boot -> Home -> Menu -> Radio/System)` → `Toggle switch`  [AMBIGUOUS]
  parts.txt · relation: conceptually_related_to

## Knowledge Gaps
- **567 isolated node(s):** `_firstField`, `_cursorState`, `LINKED_REPAINT_INTERVAL_MS`, `UNLINKED_REPAINT_INTERVAL_MS`, `NEEDLE_REPAINT_INTERVAL_MS` (+562 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1283 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **9 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `ServoCalibrationScreen` connect `ServoCalibrationScreen` to `Screen Drawing Utilities`, `stdint`, `VehicleData`, `Calibration`?**
  _High betweenness centrality (0.027) - this node is a cross-community bridge._
- **Are the 59 inferred relationships involving `Remote main board assembly drawing (component placement)` (e.g. with `C1 4.7uF (charger input)` and `C10 100nF (LSTICK_X filter)`) actually correct?**
  _`Remote main board assembly drawing (component placement)` has 59 INFERRED edges - model-reasoned connections that need verification._
- **What connects `_firstField`, `_cursorState`, `LINKED_REPAINT_INTERVAL_MS` to the rest of the system?**
  _567 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `JoystickCalibrationScreen` be split into smaller, more focused modules?**
  _Cohesion score 0.13054187192118227 - nodes in this community are weakly interconnected._
- **Why does `NavigationGestureState` connect `NavigationGestureState` to `stdint`, `NavigationGesture`?**
  _High betweenness centrality (0.026) - this node is a cross-community bridge._

### Low-confidence Hints
_AMBIGUOUS edges — the extractor was unsure. Verify before acting on these._

- **What is the exact relationship between `Unlabelled large button footprint (left, bottom edge)` and `SW3 BTN_A illuminated button`?**
  _Edge tagged AMBIGUOUS (relation: references) - confidence is low._
- **What is the exact relationship between `Unlabelled large button footprint (right, bottom edge)` and `SW4 BTN_B illuminated button`?**
  _Edge tagged AMBIGUOUS (relation: references) - confidence is low._