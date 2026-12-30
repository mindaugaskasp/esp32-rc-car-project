# Graph Report - esp32-rc-car-project  (2026-12-30)

## Corpus Check
- 282 files · ~197,736 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 184 file(s) not represented in the graph (top: .stl 83, .step 81, (none) 8)
- WARNING: 184 of 475 files seen (39%) have no supported extractor and are missing from this graph entirely. It may look complete while representing only part of the codebase.

## Summary
- 3297 nodes · 7695 edges · 137 communities (134 shown, 3 thin omitted)
- Extraction: 84% EXTRACTED · 16% INFERRED · 0% AMBIGUOUS · INFERRED: 1261 edges (avg confidence: 0.86)
- Token cost: 246,232 input · 0 output

## Graph Freshness
- Built from commit: `e53d7c56`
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
- Servo Mapping And Calibration
- VersionMode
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
- test_loop_gap_monitor.cpp
- Telemetry Link State
- Screen Driver Calls
- Channel Advertise And Sync
- Named sizes of the printed parts
- Vehicle Command Receiver
- VehicleData
- Battery Voltage Logic
- Drive Mode Tests
- Board Boost And Regulators
- Start Kick Throttle Tests
- Board Battery Protection
- Board MCU Support Parts
- sendCarTelemetry
- Calibration Flow
- Board Expansion Terminal
- WiFi Ping Mode
- Input Conditioning Tests
- Code Patterns & Project Guidelines
- Telemetry Data Fields
- Remote Link Log
- Radio Signal Monitor
- Link Quality Statistics
- detectHeldAxisStep
- ServoCalibrationScreen.cpp
- Standstill Estimate
- ThrottleShapingState
- formatFirmwareVersion
- TransmitterOperatingMode
- ReceiverLinkRecovery
- DebugLogger.cpp
- test_session_log_logic.cpp
- Board 3V3 And Screen
- part
- Arming Logic
- CommandMailbox
- Firmware Update Request Logic
- Drive Mode Limits
- Boot Screen
- test_menu_cursor_logic.cpp
- app.js
- Car Parts And Receiver
- User Journey And Navigation
- NavigationInput.cpp
- LogLine
- Board Power Path
- SafetyMode
- Throttle Test Logic
- LinkModeController
- re
- bought_meshes.py
- motion.py
- FirmwareUpdateMode
- State
- Firmware Update Screen
- .show
- LinkPhyMode
- test_stick_swipe_logic.cpp
- LED States And OTA Docs
- Remote Parts And Controls
- Board USB Input
- NavigationGesture
- Auto Reverse Sequence
- test_reboot_countdown_logic.cpp
- SettingScreen
- arduino
- steering_chapter.py
- byId
- Telemetry Report Window
- Gestures: Tap, Double tap, Hold
- Make workflow (test, check, build, upload)
- numpy
- Round Trip Stats Drain
- add
- ControlConfig.h
- SettingsStore.h
- StatusLedDriver (src/drivers/debug)
- State
- Esp32Pins.h
- markup.py
- math
- rampedEscMicros
- build.py
- TransmitterMenuResult
- geometry.py
- drawMesh
- drivetrain.py
- Corner
- mesh.py
- bought.py
- hardware.py
- clamp
- crash_scenes.py
- build
- crash.py
- ThreeMF
- placeLabels
- enterEntry
- test_navigation_gesture_logic.cpp
- acc.py
- chassis_chapters.py
- TransmitterMenu.cpp
- weights.py
- crashedPiece
- 3D-printed parts: print file, 3D model, assembly guide
- wireViewer
- .show
- MenuEntry
- PingStats
- makeLabels
- L1 comm layer (comm/)
- MenuValue
- SettingsResetMode
- ShapingRun

## God Nodes (most connected - your core abstractions)
1. `Remote main board assembly drawing (component placement)` - 88 edges
2. `Named sizes of the printed parts` - 69 edges
3. `byId()` - 50 edges
4. `Net GND` - 49 edges
5. `part()` - 45 edges
6. `ScreenDriver` - 45 edges
7. `TelemetryLink` - 43 edges
8. `NavigationGesture` - 42 edges
9. `getScreenDriver()` - 37 edges
10. `VehicleCommandReceiver` - 36 edges

## Surprising Connections (you probably didn't know these)
- `Toggle switch` --conceptually_related_to--> `Navigation map (Boot -> Home -> Menu -> Radio/System)`  [AMBIGUOUS]
  parts.txt → docs/user-journey.md
- `Controls: one-button gestures (Rtap, R2x, Rhold)` --semantically_similar_to--> `Gestures: Tap, Double tap, Hold`  [INFERRED] [semantically similar]
  README.md → docs/user-journey.md
- `Home screen (battery, signal, latency, car state)` --semantically_similar_to--> `Home screen (car state: SEARCHING, UPDATE, NOT ARMED, LINK LOST)`  [INFERRED] [semantically similar]
  README.md → docs/user-journey.md
- `Wireless flashing (OTA via board hotspot, rollback)` --semantically_similar_to--> `Firmware Update (OTA over board hotspot)`  [INFERRED] [semantically similar]
  README.md → docs/user-journey.md
- `test_counter_increase_is_the_growth_since_the_previous_reading()` --calls--> `takeCounterIncrease()`  [INFERRED]
  test/test_link_quality_logic/test_link_quality_logic.cpp → src/comm/LinkQualityLogic.h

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

## Communities (137 total, 3 thin omitted)

### Community 0 - "Runtime Settings Storage"
Cohesion: 0.06
Nodes (51): dumpSettings(), endServoCalibrationPreview(), initSettingsStore(), loadStoredSettings(), previewServoCalibration(), readAllFields(), resetSettingsToDefaults(), saveDriveMode() (+43 more)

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
Cohesion: 0.06
Nodes (52): Remote screens and menu diagram, Boot screen, DEBUG switch on the handset, Drive Mode screen, Firmware Update screen, Remote handset layout, Home screen, car linked (NOT ARMED), Home screen, no car yet (SEARCHING) (+44 more)

### Community 6 - "steps"
Cohesion: 0.07
Nodes (26): concurrency, cancel-in-progress, group, environment, runs-on, steps, name, url (+18 more)

### Community 7 - "Response Tuning Screen"
Cohesion: 0.10
Nodes (26): activeSettings(), nextTuningParameter(), TuningAxis, Steering, Throttle, tuningAxisTitle(), TuningParameter, Deadzone (+18 more)

### Community 8 - "Servo Mapping And Calibration"
Cohesion: 0.07
Nodes (28): clampServoPulseMicros(), clampServoTravelMicros(), clampServoTrimMicros(), computeServoCenterMicros(), computeServoMicros(), stepServoTravelMicros(), stepServoTrimMicros(), withSteeringDirectionSwapped() (+20 more)

### Community 9 - "VersionMode"
Cohesion: 0.31
Nodes (5): VersionMode::begin(), currentCarVersionStatus(), VersionMode, _shownCarStatus, _shownCarVersion

### Community 10 - "Channel Scan Scoring"
Cohesion: 0.10
Nodes (31): accumulateChannelScores(), addNetworkToScores(), channelQualityName(), ChannelScores, apCount, score, strongestDisturbance, totalApCount (+23 more)

### Community 11 - "EspNowDriver.cpp"
Cohesion: 0.10
Nodes (16): wasResetUnplanned(), addPeer(), applyLinkPhyMode(), applyTransmitPowerLimit(), enableStandardAndLongRangeReception(), espNowErrorToString(), formatMac(), getRejectedSendCount() (+8 more)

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
Cohesion: 0.09
Nodes (32): chargeReminder(), DashboardData, carBatteryLow, carBatteryPercent, carBatteryVoltage, carSignalStrengthDbm, debugMode, jitterMs (+24 more)

### Community 16 - "Firmware Update Flow"
Cohesion: 0.08
Nodes (39): showUploadProgress(), keepAliveDuringUpload(), runCarFirmwareUpdateUntilRestart(), initBatteryMonitor(), appendSessionLog(), clearSessionLog(), dumpRetainedSessionLog(), dumpRetainedStatusLines() (+31 more)

### Community 17 - "test_joystick_send_logic.cpp"
Cohesion: 0.15
Nodes (21): afterJoystickSend(), isAxisAtRest(), isJoystickAtRest(), shouldSendJoystickSample(), test_crossing_from_forward_to_reverse_sends_immediately(), test_deflected_throttle_keeps_repeating_with_steering_centred(), test_first_sample_always_sends(), test_held_steering_sends_every_tick() (+13 more)

### Community 18 - "Shared Types And Mode Machine"
Cohesion: 0.11
Nodes (10): LinkMode::begin(), LinkMode, _lastSendTime, SEND_INTERVAL_MS, _shownApplied, _shownSwitching, CommandRequest, EnterFirmwareUpdate (+2 more)

### Community 19 - "Screen Drawing Utilities"
Cohesion: 0.14
Nodes (16): getFlashUsedPercent(), getFreeHeapBytes(), getRamUsedPercent(), ScreenDriver, H, W, drawCalibrationBar(), drawCalibrationMenu() (+8 more)

### Community 20 - "test_home_state_logic.cpp"
Cohesion: 0.10
Nodes (26): signalBarCount(), BatteryToCharge, batteryToCharge(), Both, Car, None, Remote, HomeState (+18 more)

### Community 21 - "test_loop_gap_monitor.cpp"
Cohesion: 0.23
Nodes (7): LoopGapMonitor, _hasPreviousPass, _previousPassAtMs, test_a_gap_spanning_the_window_boundary_is_still_measured(), test_a_new_window_forgets_the_old_longest_gap(), test_first_pass_has_no_gap_to_measure(), test_longest_gap_is_kept_over_shorter_ones()

### Community 22 - "Telemetry Link State"
Cohesion: 0.07
Nodes (21): TelemetryLink, _freshReport, _lastRejectedAtMs, _lastReportAtMs, _lastSequenceNumber, _latest, _latestLatencyMs, _lostReportCount (+13 more)

### Community 23 - "Screen Driver Calls"
Cohesion: 0.20
Nodes (8): driveModeMaxThrottlePercent(), DebugScreen, drawDebugFooter(), drawDebugHeader(), GearingScreen, driveModeName, drawScreenHeader(), SettingsResetScreen

### Community 24 - "Channel Advertise And Sync"
Cohesion: 0.11
Nodes (19): advertiseChannelAtStartup(), scanForQuietestChannel(), armAdvertisementListener(), ChannelAdvertisementPacket, channel, magic, initChannelBroadcast(), onAdvertisementPacket() (+11 more)

### Community 25 - "Named sizes of the printed parts"
Cohesion: 0.03
Nodes (69): Accessory rail (`parts/accessory_rail.step`), Antenna nut (`parts/antenna_nut.step`), Arm ball, printed in place (`parts/arm_ball.step`), Ball end spacer (`parts/steer_spacer.step`), Battery frame (`parts/battery_frame.step`), Battery rail (`parts/battery_rail.step`), Brace (`parts/brace.step`), Bump stop (`parts/bump_stop_3.step`, `parts/bump_stop_4.step`, `parts/bump_stop_5.step`) (+61 more)

### Community 26 - "Vehicle Command Receiver"
Cohesion: 0.10
Nodes (14): VehicleCommandReceiver, _armingCount, _echoReceivedAtMicros, _echoTimestampMicros, _failsafeAppliedAfter, _failsafeTripCount, _lastTelemetryAtMs, _loggedRejectedPacketCount (+6 more)

### Community 27 - "VehicleData"
Cohesion: 0.12
Nodes (16): makeCommand(), VehicleData, escSpeed, linkMode, protocolVersion, request, sequenceNumber, servoDirectionReversed (+8 more)

### Community 28 - "Battery Voltage Logic"
Cohesion: 0.09
Nodes (34): applyBatteryCalibration(), batteryMillivoltsFromAdc(), batteryPercentFromMillivolts(), smoothBatteryMillivolts(), steadiedBatteryPercent(), updateLowVoltageWarning(), emptyCell(), fullCell() (+26 more)

### Community 29 - "Drive Mode Tests"
Cohesion: 0.16
Nodes (16): throttleLimitForDriveMode(), deflectionFor(), test_a_limited_mode_keeps_its_floor_when_its_cap_reaches_the_whole_scale(), test_command_never_falls_as_the_stick_rises(), test_displayed_percent_matches_the_cap(), test_first_command_past_the_deadzone_clears_the_arming_band(), test_floor_lifts_the_first_command_above_the_unfloored_one(), test_full_power_ignores_the_pinion() (+8 more)

### Community 30 - "Board Boost And Regulators"
Cohesion: 0.15
Nodes (23): F3 footprint placement (250mA resettable fuse (+5V_BOOST to +5V)), L1 footprint placement (10uH boost inductor), U4 footprint placement (AP2112K-3.3 LDO regulator), U5 footprint placement (MT3608 boost converter), C15 10uF (boost input), C16 22uF (boost output), C3 10uF (VSYS_SW bulk), D3 SS14 boost rectifier (+15 more)

### Community 31 - "Start Kick Throttle Tests"
Cohesion: 0.15
Nodes (19): startKickMicros(), holdRequest(), test_a_brake_is_never_kicked(), test_a_brake_on_a_rolling_car_takes_effect_in_one_pass(), test_a_car_still_rolling_is_not_kicked(), test_a_failsafe_neutral_does_not_forget_that_the_car_is_rolling(), test_a_gentle_reverse_start_is_kicked_backwards(), test_a_gentle_start_is_kicked_then_settles_to_the_stick() (+11 more)

### Community 32 - "Board Battery Protection"
Cohesion: 0.13
Nodes (22): F2 footprint placement (1.5A resettable fuse (BAT_CONN to BAT_FUSED)), J2 footprint placement (BATTERY 1S connector), J6 footprint placement (NTC PROBE connector (do not populate)), Q2 footprint placement (AO3401A P-MOSFET (battery reverse-polarity protection)), TH1 footprint placement (10k NTC thermistor (on board)), C5 100nF (BAT_TEMP filter), C6 100nF (BAT_SENSE filter), F2 1.5A resettable fuse (BAT_CONN to BAT_FUSED) (+14 more)

### Community 33 - "Board MCU Support Parts"
Cohesion: 0.11
Nodes (22): J5 footprint placement (UART header (GND, UART_5V, UART_TX_EXT, UART_RX_EXT)), LED1 footprint placement (SK6812MINI RGB status LED), SW5 footprint placement (BOOT button), SW6 footprint placement (RESET button), C7 1uF (EN to GND), D5 B5819W Schottky (VBUS / UART_5V), J5 UART header (GND, UART_5V, UART_TX_EXT, UART_RX_EXT), LED1 SK6812MINI RGB status LED (+14 more)

### Community 34 - "sendCarTelemetry"
Cohesion: 0.32
Nodes (9): logCarHealthIfDue(), sendCarTelemetry(), getSelectedChannel(), getBatteryMillivolts(), getBatteryVoltage(), getLowestBatteryMillivolts(), readBatteryMillivolts(), startLowestBatteryWindow() (+1 more)

### Community 35 - "Calibration Flow"
Cohesion: 0.11
Nodes (19): makeNeutralCommand(), CalibrationFlow, _active, _cursor, _cursorState, Item, JoystickAxis, ServoAlignment (+11 more)

### Community 36 - "Board Expansion Terminal"
Cohesion: 0.12
Nodes (21): J9 footprint placement (EXPANSION 9-pin screw terminal), J9 EXPANSION 9-pin screw terminal, Net EXT_IO2 (U1 IO2), Net EXT_IO21 (U1 IO21), Net EXT_IO39 (U1 IO39), Net EXT_IO40 (U1 IO40), Net EXT_IO41 (U1 IO41), Net EXT_IO42 (U1 IO42) (+13 more)

### Community 37 - "WiFi Ping Mode"
Cohesion: 0.13
Nodes (13): WifiPingMode::begin(), WifiPingMode, _deliveryAtBegin, _lastScreenUpdate, _lastSendTime, PING_RTT_UNSET, _prevRtt, _rttSampleTotal (+5 more)

### Community 38 - "Input Conditioning Tests"
Cohesion: 0.10
Nodes (28): conditionAxis(), shapeDeflection(), commandAbove(), commandBelow(), linearAxis(), test_full_power_matches_the_unlimited_conditioning(), test_deadzone_edge_returns_center(), test_expo_preserves_full_deflection() (+20 more)

### Community 39 - "Code Patterns & Project Guidelines"
Cohesion: 0.23
Nodes (4): build_src_filter (platformio.ini board membership), Code Patterns & Project Guidelines, ScreenDriver (base contract example), Layout and configuration (src/ by altitude, src/config tuning)

### Community 40 - "Telemetry Data Fields"
Cohesion: 0.10
Nodes (18): TelemetryData, batteryMillivolts, commandNoiseFloorDbm, commandRssiDbm, echoHeldMicros, echoTimestampMicros, failsafeTripCount, firmwareVersion (+10 more)

### Community 41 - "Remote Link Log"
Cohesion: 0.15
Nodes (14): takeCounterIncrease(), RemoteLinkLog, _carUptimeKnown, _carUptimeSeconds, _healthLoggedAtMs, _heavyLossLogged, _linkChangedAtMs, _linkUp (+6 more)

### Community 42 - "Radio Signal Monitor"
Cohesion: 0.13
Nodes (18): getPeerNoiseFloorDbm(), getPeerSignalStrengthDbm(), initRadioLinkMonitor(), isBroadcastAddress(), isPeerSignalCurrent(), notePeerFrame(), onFrameSent(), onPromiscuousFrame() (+10 more)

### Community 43 - "Link Quality Statistics"
Cohesion: 0.13
Nodes (19): computeLossPercent(), computeRoundTripMicros(), countLostFrames(), hasCarRebooted(), roundedMillisFromMicros(), test_a_gap_counts_the_missing_commands(), test_a_repeated_sequence_number_loses_nothing(), test_consecutive_commands_lose_nothing() (+11 more)

### Community 44 - "detectHeldAxisStep"
Cohesion: 0.22
Nodes (8): detectHeldAxisStep(), heldAxisStepDueAfterMs(), test_hold_waits_for_delay_then_repeats_at_interval(), test_push_steps_once_held_past_minimum(), test_release_and_push_again_starts_over(), test_rest_never_steps(), test_single_sample_glitch_never_steps(), test_swinging_straight_to_down_steps_down()

### Community 45 - "ServoCalibrationScreen.cpp"
Cohesion: 0.28
Nodes (4): barValueWithinRange(), ServoCalibrationScreen, _calibration, _stepState

### Community 46 - "Standstill Estimate"
Cohesion: 0.21
Nodes (16): brakeStoppingFactor(), creditStoppingTime(), escOffsetFromNeutral(), isAtStandstill(), isOutsideEscNeutralBand(), noteBraking(), noteDriving(), shapedEscMicros() (+8 more)

### Community 47 - "ThrottleShapingState"
Cohesion: 0.12
Nodes (17): AutoReversePhase, Braking, Idle, Releasing, AutoReverseState, nextReverseOnlyBrakes, phase, phaseStartedAtMs (+9 more)

### Community 48 - "formatFirmwareVersion"
Cohesion: 0.19
Nodes (8): formatFirmwareVersion(), isReleaseBuild(), isSameFirmwareVersion(), test_a_build_past_a_release_shows_how_far_past(), test_a_release_is_shown_as_its_tag(), test_only_an_unchanged_tagged_build_is_a_release(), test_the_longest_version_fits_the_text_buffer(), test_versions_differing_in_any_field_are_different()

### Community 49 - "TransmitterOperatingMode"
Cohesion: 0.12
Nodes (17): openTransmitterMenu(), TransmitterOperatingMode, Calibration, Dashboard, Debug, DriveModeSelect, FirmwareUpdate, Gearing (+9 more)

### Community 50 - "ReceiverLinkRecovery"
Cohesion: 0.12
Nodes (15): ReceiverLinkRecovery, _advertisedChannel, _advertisedChannelPending, _advertisementHeardAt, _appliedLinkMode, _awaitingCommandAfterAdvertisement, _channelPhase, _joinedChannelAt (+7 more)

### Community 52 - "test_session_log_logic.cpp"
Cohesion: 0.18
Nodes (15): afterSessionLogAppend(), isValidSessionLogIndex(), SessionLogIndex, lineCount, nextSlot, sessionLogSlotForAge(), appendTimes(), test_corrupt_index_is_rejected() (+7 more)

### Community 53 - "Board 3V3 And Screen"
Cohesion: 0.19
Nodes (17): J3 footprint placement (OLED header (pin order selectable)), J4 footprint placement (SCREEN JST connector), C14 100nF (LED1 decoupling), C4 22uF (3V3 output), C9 100nF (3V3 decoupling), J3 OLED header (pin order selectable), J4 SCREEN JST connector, JP1 PIN1 GND/3V3 solder jumper (+9 more)

### Community 54 - "part"
Cohesion: 0.08
Nodes (30): _blade(), _facing_aside(), _hung_blade(), _knob(), _spinning(), _faint_bottom_plate(), _bearings_on_the_bench(), pushed_in() (+22 more)

### Community 55 - "Arming Logic"
Cohesion: 0.18
Nodes (13): isArmed(), isNeutralThrottleCommand(), nextArmingCount(), test_armed_state_persists_through_any_command(), test_band_edges_are_neutral(), test_exact_center_is_neutral(), test_full_throttle_and_full_brake_are_not_neutral(), test_held_full_throttle_never_arms() (+5 more)

### Community 56 - "CommandMailbox"
Cohesion: 0.11
Nodes (14): CommandMailbox, _gapPending, _lastSequenceNumber, _mux, _pending, _pendingAvailable, everReceivedCommand, lastCommandAtMs (+6 more)

### Community 57 - "Firmware Update Request Logic"
Cohesion: 0.16
Nodes (17): makeFirmwareUpdateRequest(), didCarEnterUpdateMode(), FirmwareUpdateRequestRun, isRunning, startedAtMs, isFirmwareUpdateRequest(), isFirmwareUpdateRequestHeld(), test_a_car_still_sending_telemetry_did_not_enter_update_mode() (+9 more)

### Community 58 - "Drive Mode Limits"
Cohesion: 0.12
Nodes (26): clampPinionTeeth(), DriveMode, Average, FullPower, Slow, SuperSlow, Turtle, driveModeAtIndex() (+18 more)

### Community 59 - "Boot Screen"
Cohesion: 0.16
Nodes (5): DriveModeScreen, LinkModeScreen, SafetyScreen, drawRttRow(), lossPercentOf()

### Community 60 - "test_menu_cursor_logic.cpp"
Cohesion: 0.06
Nodes (45): DriveModeSelector::begin(), DriveModeSelector, _cursor, _cursorState, applyMenuCursorStep(), detectMenuCursorStep(), firstVisibleMenuRow(), MenuCursorState (+37 more)

### Community 61 - "app.js"
Cohesion: 0.04
Nodes (58): advanceTime(), AXES, blendedPose(), camera, capitalized(), car, CARD_PICTURE, cardHeading() (+50 more)

### Community 62 - "Car Parts And Receiver"
Cohesion: 0.17
Nodes (15): Discovery channel fallback and automatic re-link (LinkDiscoveryConfig.h), Green -> red: link lost, RX watchdog trips, ESC forced neutral, 2S LiPo battery, 3650 3900KV brushless motor + 60A ESC set, Car parts (subtotal 232.99), Drivetrain and chassis parts (differentials, gears, shafts, wheels, shocks), ESP32-S3-DevKitC-1 board (WROOM-1U), Steering servo (+7 more)

### Community 63 - "User Journey And Navigation"
Cohesion: 0.24
Nodes (10): Drive Mode screen (limit applied on the remote), DriveModeConfig.h (throttle caps and floor), Menu rows that need the car ("no car"), Navigation map (Boot -> Home -> Menu -> Radio/System), Saved settings (remote flash) and Reset Settings, SettingsSchema.h (src/app/persistence), Calibration without rebuild (saved in remote flash), Drive modes (Turtle to Full Power throttle caps) (+2 more)

### Community 64 - "NavigationInput.cpp"
Cohesion: 0.13
Nodes (15): initButton(), readButton(), NavigationGestureState, longPressReported, pressedAtMs, secondPressPending, tapAwaitingSecond, tapReleasedAtMs (+7 more)

### Community 65 - "LogLine"
Cohesion: 0.19
Nodes (11): LogLine, Event, OwnHealthStatus, PeerHealthStatus, StreamSample, logSerial(), statusLineKind(), retainLatestStatusLine() (+3 more)

### Community 66 - "Board Power Path"
Cohesion: 0.23
Nodes (15): Q1 footprint placement (AO3401A P-MOSFET (VBAT to VSYS, gate on VBUS)), Q3 footprint placement (AO3401A P-MOSFET (power switch, VSYS to VSYS_SW)), SW1 footprint placement (POWER slide switch), C17 1uF (VSYS bypass), C18 1uF (VSYS to PWR_GATE, soft start), D1 B5819W Schottky (VBUS to VSYS), Net PWR_GATE, Net PWR_SW (+7 more)

### Community 67 - "SafetyMode"
Cohesion: 0.40
Nodes (4): SafetyMode::begin(), SafetyMode, _lastSendTime, SEND_INTERVAL_MS

### Community 68 - "Throttle Test Logic"
Cohesion: 0.17
Nodes (11): ThrottleLimit, floorPerMille, ratePerMille, computeThrottleTestCommand(), stepThrottleTestPercent(), test_full_level_in_full_power_reaches_wire_ends(), test_level_clamps_at_both_ends(), test_levels_rise_monotonically() (+3 more)

### Community 69 - "LinkModeController"
Cohesion: 0.13
Nodes (17): LinkModeController, CONFIRM_TIMEOUT_MS, _lastSeenTelemetryCount, REQUEST_GIVE_UP_MS, _requestAt, _switchAt, modeName(), LinkPhyMode (+9 more)

### Community 70 - "re"
Cohesion: 0.05
Nodes (54): assembly_items(), check_places(), free_uuid_tags(), highest(), main(), shift_of(), mesh_file(), model_object() (+46 more)

### Community 71 - "bought_meshes.py"
Cohesion: 0.08
Nodes (39): ball_head(), ball_of_a_head(), center_shaft(), coupler(), curb(), differential(), drive_gear(), drive_shaft() (+31 more)

### Community 72 - "motion.py"
Cohesion: 0.08
Nodes (33): distance(), pose(), posed(), root(), spun_about_z(), then(), transposed(), turn_about_x() (+25 more)

### Community 73 - "FirmwareUpdateMode"
Cohesion: 0.10
Nodes (21): FirmwareUpdateMode::begin(), FirmwareUpdateMode, _carRequestStartedAtMs, CarUpdateStage, NotRequested, Requesting, Unanswered, Underway (+13 more)

### Community 74 - "State"
Cohesion: 0.50
Nodes (4): State, Menu, ResultPause, Running

### Community 75 - "Firmware Update Screen"
Cohesion: 0.37
Nodes (5): getScreenDriver(), FirmwareUpdateScreen::showCarRequested(), drawPage(), drawPageAndSendNow(), FirmwareUpdateScreen

### Community 76 - ".show"
Cohesion: 0.22
Nodes (3): BootScreen, clampedPercent(), drawBootScreen()

### Community 77 - "LinkPhyMode"
Cohesion: 0.14
Nodes (10): linkModeFromWire(), linkModeToWire(), rxShouldAdopt(), shouldRevertToStandard(), test_confirmed_long_range_survives_any_silence(), test_no_revert_from_standard(), test_rx_adopts_only_on_difference(), test_unconfirmed_long_range_reverts_after_the_timeout() (+2 more)

### Community 78 - "test_stick_swipe_logic.cpp"
Cohesion: 0.24
Nodes (14): gestureWithStickSwipes(), StickSwipeState, held, seenCentred, centredState(), gesture(), pushAndHold(), test_a_brief_glitch_does_not_swipe() (+6 more)

### Community 79 - "LED States And OTA Docs"
Cohesion: 0.24
Nodes (9): Firmware update mode LED states (blue, cyan, fast cyan, red), LED state table (white, red, green, magenta, blue, cyan), Magenta blink: packet size / protocol version mismatch, Firmware Update (OTA over board hotspot), Home screen (car state: SEARCHING, UPDATE, NOT ARMED, LINK LOST), Rollback / FIRMWARE_PROBATION_MS (30 s), Secrets: LocalSecrets.example.h -> LocalSecrets.h, src/config/LocalSecrets.h (+1 more)

### Community 80 - "Remote Parts And Controls"
Cohesion: 0.16
Nodes (11): L2 ui layer (ui/), 1S Li-ion cell, Analog joystick modules, OLED 2.42" 128x64 I2C SSD1309, Parts list (EUR), Remote parts (subtotal 59.00), Shared parts (subtotal 15.00), Toggle switch (+3 more)

### Community 81 - "Board USB Input"
Cohesion: 0.27
Nodes (10): F1 footprint placement (1.1A resettable fuse (VBUS_CONN to VBUS)), J1 footprint placement (USB-C receptacle), F1 1.1A resettable fuse (VBUS_CONN to VBUS), J1 USB-C receptacle, Net CC1, Net CC2, Net VBUS_CONN, R1 5.1k (CC1 pull-down) (+2 more)

### Community 82 - "NavigationGesture"
Cohesion: 0.15
Nodes (13): isCarAnsweringOnLastChannel(), applyWifiChannel(), sendVehicleCommand(), isBackGesture(), NavigationGesture, DoubleTap, LongPress, None (+5 more)

### Community 83 - "Auto Reverse Sequence"
Cohesion: 0.27
Nodes (10): autoReverseMicros(), completeReverseSequence(), test_a_forward_pulse_inside_the_neutral_band_does_not_rearm_the_sequence(), test_a_pulse_inside_the_neutral_band_does_not_count_as_braking(), test_a_short_dab_of_brake_never_reaches_reverse(), test_driving_forward_again_rearms_the_sequence(), test_forward_passes_straight_through(), test_once_reversing_the_stick_passes_straight_through() (+2 more)

### Community 84 - "test_reboot_countdown_logic.cpp"
Cohesion: 0.17
Nodes (9): rebootSecondsRemaining(), RebootMode::begin(), RebootMode, _shownSecondsRemaining, _startedAtMs, test_each_second_shows_for_a_whole_second(), test_the_countdown_starts_at_its_full_length(), test_the_last_second_shows_one() (+1 more)

### Community 85 - "SettingScreen"
Cohesion: 0.19
Nodes (13): SettingScreen, _exitRequested, chosenTransmitterMode(), beginMode(), gestureWithSwipes(), readJoystickX(), readJoystickY(), settingScreenFor() (+5 more)

### Community 86 - "arduino"
Cohesion: 0.10
Nodes (8): isCarFirmwareUpdateUnderway(), cappedUptimeSeconds(), millisSinceLastVehicleCommand(), currentResetReason(), millisSinceLastDeliveredFrame(), loop(), sendHeartbeatIfDue(), updateLinkHealth()

### Community 87 - "steering_chapter.py"
Cohesion: 0.08
Nodes (33): as_context(), _arms_go_on(), shown_in(), _link_on_the_bench(), _plain(), _servo_link_goes_on(), _spacer(), _tall() (+25 more)

### Community 88 - "byId"
Cohesion: 0.09
Nodes (49): boughtListEntry(), boughtRow(), buildAccessoryCards(), buildMenu(), buildProgressBar(), byId(), chapterGroup(), chapterHead() (+41 more)

### Community 89 - "Telemetry Report Window"
Cohesion: 0.25
Nodes (8): TelemetryLink::takeReportWindow(), ReportWindow, carLongestLoopMs, carLowestBatteryMillivolts, longestRoundTripMicros, roundTripSampleCount, roundTripSumMicros, shortestRoundTripMicros

### Community 90 - "Gestures: Tap, Double tap, Hold"
Cohesion: 0.28
Nodes (9): CalibrationFlow::updateRunning() swallows Rhold, Gestures: Tap, Double tap, Hold, NavigationConfig.h (NAV_LONG_PRESS_MS, NAV_DOUBLE_TAP_WINDOW_MS), NavigationGestureLogic.h (gesture recogniser), Remote user journey, Screen-by-screen gesture table, Servo Alignment wizard (trim, direction, left/right limits), ServoConfig.h (SERVO_DEFAULT_TRAVEL_MICROS, travel min/max) (+1 more)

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
Cohesion: 0.12
Nodes (31): add(), anchorOf(), bodyLiftNow(), boxCorners(), boxMiddle(), clickPicture(), crashFraming(), drawPullLines() (+23 more)

### Community 95 - "ControlConfig.h"
Cohesion: 0.07
Nodes (11): DebugMode, Page, PAGE_COUNT, Joystick, PacketTrace, Telemetry, JoystickSender, _sendState (+3 more)

### Community 96 - "SettingsStore.h"
Cohesion: 0.31
Nodes (4): GearingSelector::begin(), GearingSelector, _pinionTeeth, _stepState

### Community 98 - "StatusLedDriver (src/drivers/debug)"
Cohesion: 0.29
Nodes (6): L0 drivers layer (drivers/), STATUS_LED_USES_RGB_ORDER (per-board WS2812 byte order), Status LED (onboard WS2812), setStatusLed / blinkStatusLed / updateStatusLed API, StatusLedDriver (src/drivers/debug), RC Car Wireless Control System

### Community 100 - "State"
Cohesion: 0.29
Nodes (7): State, AlignCenter, Complete, Direction, LeftLimit, RightLimit, TrimCenter

### Community 101 - "Esp32Pins.h"
Cohesion: 0.10
Nodes (19): initEsc(), setEscNeutral(), setThrottleCommand(), updateEsc(), writeEscMicros(), ActuatorPwmChannel, outputSignal, timer (+11 more)

### Community 102 - "markup.py"
Cohesion: 0.12
Nodes (19): weight_map(), attribute(), crash_list(), escape(), _grams(), hardware_icon(), hardware_row(), _insert_icon() (+11 more)

### Community 103 - "math"
Cohesion: 0.20
Nodes (17): cell(), cells_of(), is_near(), length(), _points_along(), read_layers(), runs_in_the_air(), _values() (+9 more)

### Community 104 - "rampedEscMicros"
Cohesion: 0.33
Nodes (6): rampedEscMicros(), test_changing_side_ramps_out_from_neutral(), test_no_time_passing_moves_nothing_away_from_neutral(), test_ramp_limits_movement_away_from_neutral(), test_ramp_stops_at_the_target(), test_releasing_the_throttle_is_never_delayed()

### Community 105 - "build.py"
Cohesion: 0.12
Nodes (17): chapter_of_each_hardware(), check_chapter_plates(), check_plates_hold_parts(), check_plates_told(), checked_plates(), hardware_note(), hardware_row(), hardware_rows() (+9 more)

### Community 106 - "TransmitterMenuResult"
Cohesion: 0.50
Nodes (4): TransmitterMenuResult, Closed, ModeChosen, StillOpen

### Community 107 - "geometry.py"
Cohesion: 0.14
Nodes (15): along(), axes_with_x_along(), axes_with_y_from_to(), axes_with_z_along(), columns(), cross(), dot(), _square_to() (+7 more)

### Community 108 - "drawMesh"
Cohesion: 0.14
Nodes (25): beginPicture(), boxAround(), cameraAxes(), colorOf(), columnsOf(), cornersOfAccessory(), cross(), dot() (+17 more)

### Community 109 - "drivetrain.py"
Cohesion: 0.12
Nodes (12): every_part(), whole_car(), on_car(), _axle(), drive_shaft(), on_page(), spinning(), wheel() (+4 more)

### Community 110 - "Corner"
Cohesion: 0.19
Nodes (3): tilt_x_toward_z(), Corner, _rise()

### Community 111 - "mesh.py"
Cohesion: 0.14
Nodes (12): all_meshes(), _base64(), corner_normals(), meshes(), pack_all(), packed(), positions(), sharp_edges() (+4 more)

### Community 112 - "bought.py"
Cohesion: 0.16
Nodes (15): bought(), _check_names(), check_sums(), _count_spools(), _is_group_heading(), _money(), _part_row(), _price() (+7 more)

### Community 113 - "hardware.py"
Cohesion: 0.13
Nodes (15): _arm_ball(), _arm_hinge(), _arm_turn(), at_end(), on_arm(), on_end(), _placed_arm(), rounded() (+7 more)

### Community 114 - "clamp"
Cohesion: 0.12
Nodes (20): advanceCrash(), clamp(), crashReading(), entryAt(), onPointerMove(), onPointerUp(), onWheel(), panView() (+12 more)

### Community 115 - "crash_scenes.py"
Cohesion: 0.24
Nodes (17): _after_hit(), _curb(), for_page(), _for_page(), _head_on(), _keys(), _landing(), _loose_for_page() (+9 more)

### Community 116 - "build"
Cohesion: 0.12
Nodes (15): build(), filament_by_material(), finished_note(), plate_rows(), plate_total_row(), plate_total_rows(), speed_table(), tpu_plate() (+7 more)

### Community 117 - "crash.py"
Cohesion: 0.22
Nodes (14): _at_wheel(), _curb(), _drop_cm(), _drop_words(), _kmh(), _landing(), marks(), _of_end() (+6 more)

### Community 118 - "ThreeMF"
Cohesion: 0.16
Nodes (4): _attribute(), _connected(), _metadata(), ThreeMF

### Community 119 - "placeLabels"
Cohesion: 0.13
Nodes (17): addScaled(), alignInColumns(), boughtPieceAt(), buffersOf(), bytesOf(), clearedLineCanvas(), distanceAlongRay(), drawCrashArrow() (+9 more)

### Community 120 - "enterEntry"
Cohesion: 0.20
Nodes (17): aimCameraAt(), carCanMove(), chapterNumberAt(), drawFrame(), easeCamera(), enterEntry(), hardwareOfEntry(), isStep() (+9 more)

### Community 121 - "test_navigation_gesture_logic.cpp"
Cohesion: 0.25
Nodes (13): click(), sample(), test_double_tap_does_not_also_report_a_tap(), test_long_press_release_produces_no_tap(), test_long_press_reports_only_once_per_hold(), test_long_press_reports_while_still_held(), test_pending_tap_is_discarded_when_the_next_press_becomes_a_long_press(), test_release_alone_reports_nothing_until_the_double_tap_window_closes() (+5 more)

### Community 122 - "acc.py"
Cohesion: 0.19
Nodes (10): accessories(), _drawn_parts(), _entry(), minutes_of(), _plate_words(), _time_and_grams(), _time_span(), drawn_meshes() (+2 more)

### Community 123 - "chassis_chapters.py"
Cohesion: 0.21
Nodes (8): _front_arms_on_the_bench(), _gears(), _hubs_go_on(), _labeled_gears(), _rear_hub_set(), on_rear_hub(), rear_hub_turn(), times()

### Community 124 - "TransmitterMenu.cpp"
Cohesion: 0.24
Nodes (11): currentValueText(), entryOpeningPage(), MenuPage, Motor, Radio, System, Top, openPage() (+3 more)

### Community 125 - "weights.py"
Cohesion: 0.27
Nodes (7): volume(), balance(), _drawn_pieces(), _group(), _joined(), _middle(), weigh()

### Community 126 - "crashedPiece"
Cohesion: 0.29
Nodes (12): crashedPiece(), crashHasHit(), crashPieces(), drawnPiece(), driveTrainPieces(), insideAnySpan(), lookOfCarPiece(), piecesToDraw() (+4 more)

### Community 127 - "3D-printed parts: print file, 3D model, assembly guide"
Cohesion: 0.18
Nodes (10): 3D-printed parts: print file, 3D model, assembly guide, Assembly guide conventions, Building the guide, Design process, Handling the print file, Hardware conventions, Printing rules, The car (+2 more)

### Community 128 - "wireViewer"
Cohesion: 0.29
Nodes (11): accessoryCard(), forgetViewerPointer(), onViewerKeyDown(), onViewerPointerMove(), openViewer(), repaintViewer(), resetViewer(), turnViewer() (+3 more)

### Community 129 - ".show"
Cohesion: 0.31
Nodes (6): CarVersionStatus, Known, NotHeard, OtherProtocol, drawCarVersion(), VersionScreen

### Community 130 - "MenuEntry"
Cohesion: 0.25
Nodes (8): MenuEntry, debugOnly, mode, name, needsCar, opensPage, page, value

### Community 131 - "PingStats"
Cohesion: 0.25
Nodes (8): PingStats, avgRttMs, currentRtt, jitter, maxRtt, minRtt, received, sent

### Community 132 - "makeLabels"
Cohesion: 0.43
Nodes (7): chapterLabels(), colorOfMark(), crashLabels(), hardwareLabels(), labelElement(), makeLabels(), stepLabels()

### Community 133 - "L1 comm layer (comm/)"
Cohesion: 0.29
Nodes (4): L1 comm layer (comm/), L2 app layer (app/), Reboot countdown in app/TransmitterModeMachine.cpp, Reboot screen (5 s countdown, R2x cancels)

### Community 134 - "MenuValue"
Cohesion: 0.29
Nodes (7): MenuValue, DriveMode, LongRange, None, Pinion, RadioMode, Version

### Community 135 - "SettingsResetMode"
Cohesion: 0.40
Nodes (3): SettingsResetMode::begin(), SettingsResetMode, _resetDone

### Community 136 - "ShapingRun"
Cohesion: 0.50
Nodes (4): ShapingRun, nowMs, pulseMicros, state

## Ambiguous Edges - Review These
- `Unlabelled large button footprint (left, bottom edge)` → `SW3 BTN_A illuminated button`  [AMBIGUOUS]
  hardware/remote-mainboard/fab/remote-mainboard-assembly-drawing.pdf · relation: references
- `Unlabelled large button footprint (right, bottom edge)` → `SW4 BTN_B illuminated button`  [AMBIGUOUS]
  hardware/remote-mainboard/fab/remote-mainboard-assembly-drawing.pdf · relation: references
- `Navigation map (Boot -> Home -> Menu -> Radio/System)` → `Toggle switch`  [AMBIGUOUS]
  parts.txt · relation: conceptually_related_to

## Knowledge Gaps
- **452 isolated node(s):** `LINKED_REPAINT_INTERVAL_MS`, `UNLINKED_REPAINT_INTERVAL_MS`, `LOSS_WINDOW_MS`, `_shownState`, `_lastRepaintAt` (+447 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 974 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **3 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `VehicleCommandReceiver` connect `Vehicle Command Receiver` to `Esp32Pins.h`, `LinkPhyMode`, `ReceiverLinkRecovery`, `test_loop_gap_monitor.cpp`, `CommandMailbox`, `Firmware Update Request Logic`?**
  _High betweenness centrality (0.022) - this node is a cross-community bridge._
- **Are the 59 inferred relationships involving `Remote main board assembly drawing (component placement)` (e.g. with `C1 4.7uF (charger input)` and `C10 100nF (LSTICK_X filter)`) actually correct?**
  _`Remote main board assembly drawing (component placement)` has 59 INFERRED edges - model-reasoned connections that need verification._
- **What connects `LINKED_REPAINT_INTERVAL_MS`, `UNLINKED_REPAINT_INTERVAL_MS`, `LOSS_WINDOW_MS` to the rest of the system?**
  _452 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `Runtime Settings Storage` be split into smaller, more focused modules?**
  _Cohesion score 0.06246799795186892 - nodes in this community are weakly interconnected._
- **Why does `TelemetryLink` connect `Telemetry Link State` to `Telemetry Data Fields`, `arduino`, `Telemetry Report Window`, `Round Trip Stats Drain`, `ControlConfig.h`?**
  _High betweenness centrality (0.021) - this node is a cross-community bridge._

### Low-confidence Hints
_AMBIGUOUS edges — the extractor was unsure. Verify before acting on these._

- **What is the exact relationship between `Unlabelled large button footprint (left, bottom edge)` and `SW3 BTN_A illuminated button`?**
  _Edge tagged AMBIGUOUS (relation: references) - confidence is low._
- **What is the exact relationship between `Unlabelled large button footprint (right, bottom edge)` and `SW4 BTN_B illuminated button`?**
  _Edge tagged AMBIGUOUS (relation: references) - confidence is low._