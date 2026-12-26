# Graph Report - esp32-rc-car-project  (2026-12-26)

## Corpus Check
- 230 files · ~72,779 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 22 file(s) not represented in the graph (top: (none) 8, .csv 5, .3mf 3)

## Summary
- 2202 nodes · 4875 edges · 103 communities (97 shown, 6 thin omitted)
- Extraction: 76% EXTRACTED · 24% INFERRED · 0% AMBIGUOUS · INFERRED: 1173 edges (avg confidence: 0.86)
- Token cost: 246,232 input · 0 output

## Graph Freshness
- Built from commit: `376128e7`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- Runtime Settings Storage
- Joystick Calibration Wizard
- U8g2 Screen Driver
- Receiver Link Recovery
- ControlConfig.h
- Remote And Car Diagrams
- MenuCursorLogic.h
- Response Tuning Screen
- Servo Mapping And Calibration
- .show
- Channel Scan Scoring
- RadioLinkMonitor.cpp
- DashboardMode
- Board Charger And Assembly
- Board MCU And Controls
- Home Screen Drawing
- Firmware Update Flow
- test_joystick_send_logic.cpp
- Shared Types And Mode Machine
- Screen Drawing Utilities
- DebugMode.cpp
- Telemetry Link State
- Screen Driver Calls
- Channel Advertise And Sync
- ModeSelectMenu
- Vehicle Command Receiver
- Throttle Test And Commands
- Battery Voltage Logic
- Drive Mode Tests
- Board Boost And Regulators
- Start Kick Throttle Tests
- Board Battery Protection
- Board MCU Support Parts
- CarTelemetry.cpp
- Calibration Flow
- Board Expansion Terminal
- WiFi Ping Mode
- Input Conditioning Tests
- Project Coding Guidelines
- Telemetry Data Fields
- Remote Link Log
- Radio Signal Monitor
- Link Quality Statistics
- PingStats
- TransmitterOperatingMode
- Standstill Estimate
- ThrottleShapingState
- test_input_floor_logic.cpp
- TransmitterMenu.cpp
- ReceiverLinkRecovery
- test_loop_gap_monitor.cpp
- test_session_log_logic.cpp
- Board 3V3 And Screen
- FirmwareUpdateMode.cpp
- Arming Logic
- Status
- Firmware Update Request Logic
- Drive Mode Limits
- Boot Screen
- test_menu_cursor_logic.cpp
- test_navigation_gesture_logic.cpp
- Car Parts And Receiver
- User Journey And Navigation
- NavigationGesture
- LED state table (white, red, green, magenta, blue, cyan)
- Board Power Path
- DriveModeSelector
- Throttle Test Logic
- LinkModeController
- Build And Check Scripts
- main_transmitter.cpp
- Telemetry Receive Handling
- FirmwareUpdateMode
- State
- Firmware Update Screen
- .show
- test_link_mode_logic.cpp
- test_stick_swipe_logic.cpp
- LED States And OTA Docs
- Remote Parts And Controls
- Board USB Input
- Link Mode Screen
- Auto Reverse Sequence
- test_reboot_countdown_logic.cpp
- SettingScreen
- ThrottleShapingLogic.h
- Esp32Pins.h
- Telemetry Report Window
- Testing And Driver Conventions
- Code Patterns & Project Guidelines
- ResponseTuningLogic.h
- Round Trip Stats Drain
- .dispatch
- CarUpdateStage
- .requestExit
- MenuCursorState
- Result
- State
- rampedEscMicros

## God Nodes (most connected - your core abstractions)
1. `Remote main board assembly drawing (component placement)` - 88 edges
2. `Net GND` - 49 edges
3. `ScreenDriver` - 45 edges
4. `TelemetryLink` - 43 edges
5. `NavigationGesture` - 41 edges
6. `VehicleCommandReceiver` - 36 edges
7. `getScreenDriver()` - 36 edges
8. `VehicleData` - 33 edges
9. `JoystickCalibrationScreen` - 33 edges
10. `ReceiverLinkRecovery` - 32 edges

## Surprising Connections (you probably didn't know these)
- `Toggle switch` --conceptually_related_to--> `Navigation map (Boot -> Home -> Menu -> Radio/System)`  [AMBIGUOUS]
  parts.txt → docs/user-journey.md
- `Wireless flashing (OTA via board hotspot, rollback)` --semantically_similar_to--> `Firmware Update (OTA over board hotspot)`  [INFERRED] [semantically similar]
  README.md → docs/user-journey.md
- `Controls: one-button gestures (Rtap, R2x, Rhold)` --semantically_similar_to--> `Gestures: Tap, Double tap, Hold`  [INFERRED] [semantically similar]
  README.md → docs/user-journey.md
- `Reboot screen (5 s countdown, R2x cancels)` --semantically_similar_to--> `Reboot countdown in app/TransmitterModeMachine.cpp`  [INFERRED] [semantically similar]
  docs/user-journey.md → CLAUDE.md
- `Pairing (quietest channel + fixed discovery channel)` --semantically_similar_to--> `Discovery channel fallback and automatic re-link (LinkDiscoveryConfig.h)`  [INFERRED] [semantically similar]
  README.md → docs/status-led.md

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

## Communities (103 total, 6 thin omitted)

### Community 0 - "Runtime Settings Storage"
Cohesion: 0.07
Nodes (47): settingsFieldCount(), dumpSettings(), endServoCalibrationPreview(), initSettingsStore(), loadStoredSettings(), previewServoCalibration(), readAllFields(), resetSettingsToDefaults() (+39 more)

### Community 1 - "Joystick Calibration Wizard"
Cohesion: 0.06
Nodes (36): computeCenterRaw(), isPlausibleRestSample(), suggestDeadzone(), JoystickCalibrationScreen, _centerX, _centerY, _maxX, _maxY (+28 more)

### Community 2 - "U8g2 Screen Driver"
Cohesion: 0.06
Nodes (28): Sh1106ScreenDriver, Ssd1306ScreenDriver, Ssd1309ScreenDriver, U8g2ScreenDriver::clear(), U8g2ScreenDriver::init(), U8g2ScreenDriver::queueFrame(), U8g2ScreenDriver::sendFrameNow(), U8g2ScreenDriver::sendQueuedFrameIfDue() (+20 more)

### Community 3 - "Receiver Link Recovery"
Cohesion: 0.10
Nodes (37): LinkChannelPhase, Discovery, Operational, LinkDiscoveryWindows, campAfterMs, discoveryMs, operationalMs, nextLinkChannelPhase() (+29 more)

### Community 4 - "ControlConfig.h"
Cohesion: 0.07
Nodes (36): initEsc(), setEscNeutral(), setThrottleCommand(), updateEsc(), writeEscMicros(), computeEscMicros(), isEscRequestChangeSignificant(), ActuatorPwmChannel (+28 more)

### Community 5 - "Remote And Car Diagrams"
Cohesion: 0.06
Nodes (54): Remote screens and menu diagram, Boot screen, DEBUG switch on the handset, Drive Mode screen, Firmware Update screen, Remote handset layout, Home screen, car linked (NOT ARMED), Home screen, no car yet (SEARCHING) (+46 more)

### Community 6 - "MenuCursorLogic.h"
Cohesion: 0.15
Nodes (13): applyMenuCursorStep(), firstVisibleMenuRow(), MenuCursorStep, Next, None, Previous, test_a_list_that_fits_is_drawn_from_its_first_row(), test_a_long_list_keeps_the_cursor_on_the_middle_row() (+5 more)

### Community 7 - "Response Tuning Screen"
Cohesion: 0.16
Nodes (13): activeSettings(), tuningAxisTitle(), ResponseTuningScreen, ADJUST_INTERVAL_MS, ADJUST_THRESHOLD_RAW, _axis, CURVE_STEP, _deadzone (+5 more)

### Community 8 - "Servo Mapping And Calibration"
Cohesion: 0.05
Nodes (40): setSteeringCommand(), clampServoPulseMicros(), clampServoTravelMicros(), clampServoTrimMicros(), computeServoCenterMicros(), computeServoMicros(), stepServoTravelMicros(), stepServoTrimMicros() (+32 more)

### Community 9 - ".show"
Cohesion: 0.31
Nodes (6): CarVersionStatus, Known, NotHeard, OtherProtocol, drawCarVersion(), VersionScreen

### Community 10 - "Channel Scan Scoring"
Cohesion: 0.10
Nodes (31): accumulateChannelScores(), addNetworkToScores(), channelQualityName(), ChannelScores, apCount, score, strongestDisturbance, totalApCount (+23 more)

### Community 11 - "RadioLinkMonitor.cpp"
Cohesion: 0.11
Nodes (13): addPeer(), applyTransmitPowerLimit(), enableStandardAndLongRangeReception(), espNowErrorToString(), formatMac(), initEspNow(), printMacAddress(), stopEspNow() (+5 more)

### Community 12 - "DashboardMode"
Cohesion: 0.05
Nodes (45): DashboardMode, _carBatteryLow, _jitterMs, _lastRepaintAt, LINKED_REPAINT_INTERVAL_MS, LOSS_WINDOW_MS, _lossPercent, _lossWindowBase (+37 more)

### Community 13 - "Board Charger And Assembly"
Cohesion: 0.10
Nodes (35): Remote main board assembly drawing (component placement), U3 footprint placement (MCP73831-2-OT Li-ion charger), Unlabelled large button footprint (left, bottom edge), Unlabelled large button footprint (right, bottom edge), C1 4.7uF (charger input), C2 4.7uF (charger output), D2 CHG charge LED (red), D6 ON power LED (yellow-green) (+27 more)

### Community 14 - "Board MCU And Controls"
Cohesion: 0.09
Nodes (34): J7 footprint placement (LSTICK left joystick connector), J8 footprint placement (RSTICK right joystick connector), SW2 footprint placement (DEBUG slide switch), U1 footprint placement (ESP32-S3-WROOM-1U-N8 (MCU module)), U2 footprint placement (USBLC6-2SC6 USB ESD protection), C10 100nF (LSTICK_X filter), C11 100nF (LSTICK_Y filter), C12 100nF (RSTICK_X filter) (+26 more)

### Community 15 - "Home Screen Drawing"
Cohesion: 0.10
Nodes (30): DashboardData, carBatteryLow, carBatteryPercent, carBatteryVoltage, carSignalStrengthDbm, debugMode, jitterMs, latencyMs (+22 more)

### Community 16 - "Firmware Update Flow"
Cohesion: 0.11
Nodes (26): showUploadProgress(), keepAliveDuringUpload(), runCarFirmwareUpdateUntilRestart(), blinkStatusLed(), blinkStatusLedOnChange(), initStatusLed(), setStatusLed(), StatusColor (+18 more)

### Community 17 - "test_joystick_send_logic.cpp"
Cohesion: 0.12
Nodes (23): JoystickSender, _sendState, afterJoystickSend(), isAxisAtRest(), isJoystickAtRest(), shouldSendJoystickSample(), test_crossing_from_forward_to_reverse_sends_immediately(), test_deflected_throttle_keeps_repeating_with_steering_centred() (+15 more)

### Community 18 - "Shared Types And Mode Machine"
Cohesion: 0.18
Nodes (3): CommandRequest, EnterFirmwareUpdate, None

### Community 19 - "Screen Drawing Utilities"
Cohesion: 0.16
Nodes (16): getFlashUsedPercent(), getFreeHeapBytes(), getRamUsedPercent(), ScreenDriver, H, W, drawCalibrationBar(), drawCalibrationMenu() (+8 more)

### Community 20 - "DebugMode.cpp"
Cohesion: 0.16
Nodes (8): DebugMode, Page, PAGE_COUNT, Joystick, PacketTrace, Telemetry, isPacketTraceEnabled(), togglePacketTrace()

### Community 22 - "Telemetry Link State"
Cohesion: 0.07
Nodes (21): TelemetryLink, _freshReport, _lastRejectedAtMs, _lastReportAtMs, _lastSequenceNumber, _latest, _latestLatencyMs, _lostReportCount (+13 more)

### Community 23 - "Screen Driver Calls"
Cohesion: 0.27
Nodes (5): DebugScreen, drawDebugFooter(), drawDebugHeader(), drawScreenHeader(), SettingsResetScreen

### Community 24 - "Channel Advertise And Sync"
Cohesion: 0.09
Nodes (23): advertiseChannelAtStartup(), isCarAnsweringOnLastChannel(), scanForQuietestChannel(), armAdvertisementListener(), ChannelAdvertisementPacket, channel, magic, initChannelBroadcast() (+15 more)

### Community 25 - "ModeSelectMenu"
Cohesion: 0.18
Nodes (10): MenuRow, available, name, value, ModeSelectMenu, _cursor, _cursorState, _rowCount (+2 more)

### Community 26 - "Vehicle Command Receiver"
Cohesion: 0.08
Nodes (21): CommandMailbox, _gapPending, _lastSequenceNumber, _mux, _pending, _pendingAvailable, isCurrentProtocolPacket(), VehicleCommandReceiver (+13 more)

### Community 27 - "Throttle Test And Commands"
Cohesion: 0.11
Nodes (17): makeCommand(), VehicleData, escSpeed, linkMode, protocolVersion, request, sequenceNumber, servoDirectionReversed (+9 more)

### Community 28 - "Battery Voltage Logic"
Cohesion: 0.09
Nodes (34): applyBatteryCalibration(), batteryMillivoltsFromAdc(), batteryPercentFromMillivolts(), smoothBatteryMillivolts(), steadiedBatteryPercent(), updateLowVoltageWarning(), emptyCell(), fullCell() (+26 more)

### Community 29 - "Drive Mode Tests"
Cohesion: 0.16
Nodes (17): driveModeAtIndex(), throttleLimitForDriveMode(), deflectionFor(), test_command_never_falls_as_the_stick_rises(), test_every_limited_mode_keeps_range_above_the_floor(), test_every_mode_is_named(), test_first_command_past_the_deadzone_clears_the_arming_band(), test_floor_lifts_the_first_command_above_the_unfloored_one() (+9 more)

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

### Community 34 - "CarTelemetry.cpp"
Cohesion: 0.17
Nodes (15): cappedUptimeSeconds(), logCarHealthIfDue(), sendCarTelemetry(), getSelectedChannel(), takeCounterIncrease(), getBatteryMillivolts(), getBatteryVoltage(), getLowestBatteryMillivolts() (+7 more)

### Community 35 - "Calibration Flow"
Cohesion: 0.17
Nodes (12): makeNeutralCommand(), CalibrationFlow, _active, _cursor, _cursorState, ITEM_COUNT, ITEM_NAMES, _joystick (+4 more)

### Community 36 - "Board Expansion Terminal"
Cohesion: 0.12
Nodes (21): J9 footprint placement (EXPANSION 9-pin screw terminal), J9 EXPANSION 9-pin screw terminal, Net EXT_IO2 (U1 IO2), Net EXT_IO21 (U1 IO21), Net EXT_IO39 (U1 IO39), Net EXT_IO40 (U1 IO40), Net EXT_IO41 (U1 IO41), Net EXT_IO42 (U1 IO42) (+13 more)

### Community 37 - "WiFi Ping Mode"
Cohesion: 0.12
Nodes (13): WifiPingMode::begin(), WifiPingMode, _deliveryAtBegin, _lastScreenUpdate, _lastSendTime, PING_RTT_UNSET, _prevRtt, _rttSampleTotal (+5 more)

### Community 38 - "Input Conditioning Tests"
Cohesion: 0.16
Nodes (17): conditionAxis(), commandAbove(), commandBelow(), linearAxis(), test_full_power_matches_the_unlimited_conditioning(), test_deadzone_edge_returns_center(), test_expo_preserves_full_deflection(), test_expo_softens_near_center() (+9 more)

### Community 39 - "Project Coding Guidelines"
Cohesion: 0.23
Nodes (9): build_src_filter (platformio.ini board membership), L0 drivers layer (drivers/), L1 comm layer (comm/), L2 app layer (app/), L2 ui layer (ui/), Reboot countdown in app/TransmitterModeMachine.cpp, setStatusLed / blinkStatusLed / updateStatusLed API, Reboot screen (5 s countdown, R2x cancels) (+1 more)

### Community 40 - "Telemetry Data Fields"
Cohesion: 0.10
Nodes (18): TelemetryData, batteryMillivolts, commandNoiseFloorDbm, commandRssiDbm, echoHeldMicros, echoTimestampMicros, failsafeTripCount, firmwareVersion (+10 more)

### Community 41 - "Remote Link Log"
Cohesion: 0.13
Nodes (13): RemoteLinkLog, _carUptimeKnown, _carUptimeSeconds, _healthLoggedAtMs, _heavyLossLogged, _linkChangedAtMs, _linkUp, _loggedDeliveredCount (+5 more)

### Community 42 - "Radio Signal Monitor"
Cohesion: 0.20
Nodes (12): getPeerNoiseFloorDbm(), getPeerSignalStrengthDbm(), isPeerSignalCurrent(), PeerSignal, everHeard, heardAtMs, latestDbm, noiseFloorDbm (+4 more)

### Community 43 - "Link Quality Statistics"
Cohesion: 0.17
Nodes (13): computeRoundTripMicros(), countLostFrames(), hasCarRebooted(), test_a_gap_counts_the_missing_commands(), test_a_repeated_sequence_number_loses_nothing(), test_consecutive_commands_lose_nothing(), test_round_trip_excludes_the_time_the_car_held_the_command(), test_round_trip_is_unknown_without_a_usable_timestamp() (+5 more)

### Community 44 - "PingStats"
Cohesion: 0.17
Nodes (11): drawRttRow(), lossPercentOf(), PingStats, avgRttMs, currentRtt, jitter, maxRtt, minRtt (+3 more)

### Community 45 - "TransmitterOperatingMode"
Cohesion: 0.14
Nodes (15): openTransmitterMenu(), TransmitterOperatingMode, Calibration, Dashboard, Debug, DriveModeSelect, FirmwareUpdate, LinkMode (+7 more)

### Community 46 - "Standstill Estimate"
Cohesion: 0.21
Nodes (16): brakeStoppingFactor(), creditStoppingTime(), escOffsetFromNeutral(), isAtStandstill(), isOutsideEscNeutralBand(), noteBraking(), noteDriving(), shapedEscMicros() (+8 more)

### Community 47 - "ThrottleShapingState"
Cohesion: 0.14
Nodes (13): StartKickState, driving, kicking, kickStartedAtMs, ThrottleShapingState, autoReverse, lastShapedAtMs, standstill (+5 more)

### Community 48 - "test_input_floor_logic.cpp"
Cohesion: 0.18
Nodes (11): shapeDeflection(), test_shape_deflection_endpoint_preserved_with_rate_full(), test_shape_deflection_identity_fast_path(), test_zero_span_is_zero(), flooredAxis(), test_floor_above_rate_is_clamped_to_the_rate(), test_floor_leaves_the_deadzone_exactly_at_center(), test_floor_lifts_the_first_step_above_the_unfloored_curve() (+3 more)

### Community 49 - "TransmitterMenu.cpp"
Cohesion: 0.05
Nodes (42): currentValueText(), entryOpeningPage(), MenuEntry, debugOnly, mode, name, needsCar, opensPage (+34 more)

### Community 50 - "ReceiverLinkRecovery"
Cohesion: 0.12
Nodes (15): ReceiverLinkRecovery, _advertisedChannel, _advertisedChannelPending, _advertisementHeardAt, _appliedLinkMode, _awaitingCommandAfterAdvertisement, _channelPhase, _joinedChannelAt (+7 more)

### Community 51 - "test_loop_gap_monitor.cpp"
Cohesion: 0.22
Nodes (7): LoopGapMonitor, _hasPreviousPass, _previousPassAtMs, test_a_gap_spanning_the_window_boundary_is_still_measured(), test_a_new_window_forgets_the_old_longest_gap(), test_first_pass_has_no_gap_to_measure(), test_longest_gap_is_kept_over_shorter_ones()

### Community 52 - "test_session_log_logic.cpp"
Cohesion: 0.08
Nodes (32): DebugLogger, LogLine, Event, OwnHealthStatus, PeerHealthStatus, StreamSample, logSerial(), statusLineKind() (+24 more)

### Community 53 - "Board 3V3 And Screen"
Cohesion: 0.19
Nodes (17): J3 footprint placement (OLED header (pin order selectable)), J4 footprint placement (SCREEN JST connector), C14 100nF (LED1 decoupling), C4 22uF (3V3 output), C9 100nF (3V3 decoupling), J3 OLED header (pin order selectable), J4 SCREEN JST connector, JP1 PIN1 GND/3V3 solder jumper (+9 more)

### Community 54 - "FirmwareUpdateMode.cpp"
Cohesion: 0.12
Nodes (10): runRemoteFirmwareUpdateUntilRestart(), showRemoteUpdateState(), FirmwareUpdateProgressHandler, FirmwareUpdateState, ComputerJoined, Failed, Receiving, WaitingForUpload (+2 more)

### Community 55 - "Arming Logic"
Cohesion: 0.18
Nodes (13): isArmed(), isNeutralThrottleCommand(), nextArmingCount(), test_armed_state_persists_through_any_command(), test_band_edges_are_neutral(), test_exact_center_is_neutral(), test_full_throttle_and_full_brake_are_not_neutral(), test_held_full_throttle_never_arms() (+5 more)

### Community 56 - "Status"
Cohesion: 0.25
Nodes (7): everReceivedCommand, lastCommandAtMs, lastRejectedAtMs, lostCommandCount, rejectedPacketCount, CommandMailbox::status(), Status

### Community 57 - "Firmware Update Request Logic"
Cohesion: 0.16
Nodes (16): makeFirmwareUpdateRequest(), didCarEnterUpdateMode(), FirmwareUpdateRequestRun, isRunning, startedAtMs, isFirmwareUpdateRequest(), isFirmwareUpdateRequestHeld(), test_a_car_still_sending_telemetry_did_not_enter_update_mode() (+8 more)

### Community 58 - "Drive Mode Limits"
Cohesion: 0.16
Nodes (14): DriveMode, Average, FullPower, Slow, SuperSlow, Turtle, driveModeMaxThrottlePercent(), driveModeName() (+6 more)

### Community 60 - "test_menu_cursor_logic.cpp"
Cohesion: 0.30
Nodes (11): detectMenuCursorStep(), stateWithStickSeenCentred(), stepAfterHolding(), test_a_held_stick_keeps_stepping(), test_a_push_down_steps_to_the_next_row(), test_a_push_up_steps_to_the_previous_row(), test_a_stick_deflected_when_the_list_opens_is_ignored_until_centred(), test_centered_stick_never_steps() (+3 more)

### Community 61 - "test_navigation_gesture_logic.cpp"
Cohesion: 0.25
Nodes (13): click(), sample(), test_double_tap_does_not_also_report_a_tap(), test_long_press_release_produces_no_tap(), test_long_press_reports_only_once_per_hold(), test_long_press_reports_while_still_held(), test_pending_tap_is_discarded_when_the_next_press_becomes_a_long_press(), test_release_alone_reports_nothing_until_the_double_tap_window_closes() (+5 more)

### Community 62 - "Car Parts And Receiver"
Cohesion: 0.16
Nodes (17): Discovery channel fallback and automatic re-link (LinkDiscoveryConfig.h), Green -> red: link lost, RX watchdog trips, ESC forced neutral, 2S LiPo battery, 3650 3900KV brushless motor + 60A ESC set, Car parts (subtotal 232.99), Drivetrain and chassis parts (differentials, gears, shafts, wheels, shocks), ESP32-S3-DevKitC-1 board (WROOM-1U), Steering servo (+9 more)

### Community 63 - "User Journey And Navigation"
Cohesion: 0.22
Nodes (11): CalibrationFlow::updateRunning() swallows Rhold, Drive Mode screen (limit applied on the remote), DriveModeConfig.h (throttle caps and floor), Menu rows that need the car ("no car"), Navigation map (Boot -> Home -> Menu -> Radio/System), Saved settings (remote flash) and Reset Settings, Servo Alignment wizard (trim, direction, left/right limits), ServoConfig.h (SERVO_DEFAULT_TRAVEL_MICROS, travel min/max) (+3 more)

### Community 64 - "NavigationGesture"
Cohesion: 0.10
Nodes (22): isBackGesture(), NavigationGesture, DoubleTap, LongPress, None, SwipeLeft, SwipeRight, Tap (+14 more)

### Community 65 - "LED state table (white, red, green, magenta, blue, cyan)"
Cohesion: 0.17
Nodes (7): ScreenDriver (base contract example), LED state table (white, red, green, magenta, blue, cyan), TRANSMITTER_MAC / RECEIVER_MAC, Magenta blink: packet size / protocol version mismatch, Home screen (car state: SEARCHING, UPDATE, NOT ARMED, LINK LOST), Home screen (battery, signal, latency, car state), MAC addresses in src/config/WifiConfig.h

### Community 66 - "Board Power Path"
Cohesion: 0.23
Nodes (15): Q1 footprint placement (AO3401A P-MOSFET (VBAT to VSYS, gate on VBUS)), Q3 footprint placement (AO3401A P-MOSFET (power switch, VSYS to VSYS_SW)), SW1 footprint placement (POWER slide switch), C17 1uF (VSYS bypass), C18 1uF (VSYS to PWR_GATE, soft start), D1 B5819W Schottky (VBUS to VSYS), Net PWR_GATE, Net PWR_SW (+7 more)

### Community 67 - "DriveModeSelector"
Cohesion: 0.21
Nodes (6): DriveModeSelector::begin(), DriveModeSelector, _cursor, _cursorState, saveDriveMode(), DriveModeScreen

### Community 68 - "Throttle Test Logic"
Cohesion: 0.17
Nodes (11): ThrottleLimit, floorPerMille, ratePerMille, computeThrottleTestCommand(), stepThrottleTestPercent(), test_full_level_in_full_power_reaches_wire_ends(), test_level_clamps_at_both_ends(), test_levels_rise_monotonically() (+3 more)

### Community 69 - "LinkModeController"
Cohesion: 0.13
Nodes (18): LinkModeController, CONFIRM_TIMEOUT_MS, _lastSeenTelemetryCount, REQUEST_GIVE_UP_MS, _requestAt, _switchAt, modeName(), LinkPhyMode (+10 more)

### Community 70 - "Build And Check Scripts"
Cohesion: 0.21
Nodes (4): code_only(), main(), git_output(), version_defines()

### Community 71 - "main_transmitter.cpp"
Cohesion: 0.12
Nodes (19): isCarFirmwareUpdateUnderway(), millisSinceLastVehicleCommand(), currentResetReason(), wasResetUnplanned(), capturePeerSignalStrength(), millisSinceLastDeliveredFrame(), retainedLinkChannel(), retainLinkChannel() (+11 more)

### Community 73 - "FirmwareUpdateMode"
Cohesion: 0.23
Nodes (6): FirmwareUpdateMode::begin(), FirmwareUpdateMode, _carRequestStartedAtMs, _carWasLinkedAtRequest, _cursorState, _remoteSelected

### Community 74 - "State"
Cohesion: 0.50
Nodes (4): State, Menu, ResultPause, Running

### Community 75 - "Firmware Update Screen"
Cohesion: 0.23
Nodes (6): getScreenDriver(), FirmwareUpdateScreen::showCarRequested(), drawPage(), drawPageAndSendNow(), FirmwareUpdateScreen, Screen

### Community 76 - ".show"
Cohesion: 0.24
Nodes (4): BootScreen, clampedPercent(), drawBootScreen(), driveModeName

### Community 77 - "test_link_mode_logic.cpp"
Cohesion: 0.21
Nodes (8): linkModeFromWire(), linkModeToWire(), shouldRevertToStandard(), test_confirmed_long_range_survives_any_silence(), test_no_revert_from_standard(), test_unconfirmed_long_range_reverts_after_the_timeout(), test_wire_round_trip(), test_wire_unknown_value_is_standard()

### Community 78 - "test_stick_swipe_logic.cpp"
Cohesion: 0.11
Nodes (23): detectHeldAxisStep(), heldAxisDirection(), heldAxisStepDueAfterMs(), gestureWithStickSwipes(), StickSwipeState, held, seenCentred, test_hold_waits_for_delay_then_repeats_at_interval() (+15 more)

### Community 79 - "LED States And OTA Docs"
Cohesion: 0.40
Nodes (6): Firmware update mode LED states (blue, cyan, fast cyan, red), Firmware Update (OTA over board hotspot), Rollback / FIRMWARE_PROBATION_MS (30 s), Secrets: LocalSecrets.example.h -> LocalSecrets.h, src/config/LocalSecrets.h, Wireless flashing (OTA via board hotspot, rollback)

### Community 80 - "Remote Parts And Controls"
Cohesion: 0.25
Nodes (8): 1S Li-ion cell, Analog joystick modules, Parts list (EUR), Remote parts (subtotal 59.00), Shared parts (subtotal 15.00), Toggle switch, Voltage sensor modules 30k/7.5k, Waveshare ESP32-S3-DevKitC-1 board

### Community 81 - "Board USB Input"
Cohesion: 0.27
Nodes (10): F1 footprint placement (1.1A resettable fuse (VBUS_CONN to VBUS)), J1 footprint placement (USB-C receptacle), F1 1.1A resettable fuse (VBUS_CONN to VBUS), J1 USB-C receptacle, Net CC1, Net CC2, Net VBUS_CONN, R1 5.1k (CC1 pull-down) (+2 more)

### Community 82 - "Link Mode Screen"
Cohesion: 0.28
Nodes (6): LinkMode::begin(), LinkMode, _lastSendTime, SEND_INTERVAL_MS, _shownApplied, _shownSwitching

### Community 83 - "Auto Reverse Sequence"
Cohesion: 0.27
Nodes (10): autoReverseMicros(), completeReverseSequence(), test_a_forward_pulse_inside_the_neutral_band_does_not_rearm_the_sequence(), test_a_pulse_inside_the_neutral_band_does_not_count_as_braking(), test_a_short_dab_of_brake_never_reaches_reverse(), test_driving_forward_again_rearms_the_sequence(), test_forward_passes_straight_through(), test_once_reversing_the_stick_passes_straight_through() (+2 more)

### Community 84 - "test_reboot_countdown_logic.cpp"
Cohesion: 0.17
Nodes (9): rebootSecondsRemaining(), RebootMode::begin(), RebootMode, _shownSecondsRemaining, _startedAtMs, test_each_second_shows_for_a_whole_second(), test_the_countdown_starts_at_its_full_length(), test_the_last_second_shows_one() (+1 more)

### Community 85 - "SettingScreen"
Cohesion: 0.18
Nodes (13): SettingScreen, _exitRequested, chosenTransmitterMode(), beginMode(), gestureWithSwipes(), readJoystickX(), readJoystickY(), settingScreenFor() (+5 more)

### Community 87 - "ThrottleShapingLogic.h"
Cohesion: 0.22
Nodes (8): AutoReversePhase, Braking, Idle, Releasing, AutoReverseState, nextReverseOnlyBrakes, phase, phaseStartedAtMs

### Community 88 - "Esp32Pins.h"
Cohesion: 0.21
Nodes (4): initButton(), initDebugModeSwitch(), initNavigationInput(), initRemoteHardware()

### Community 89 - "Telemetry Report Window"
Cohesion: 0.25
Nodes (8): TelemetryLink::takeReportWindow(), ReportWindow, carLongestLoopMs, carLowestBatteryMillivolts, longestRoundTripMicros, roundTripSampleCount, roundTripSumMicros, shortestRoundTripMicros

### Community 90 - "Testing And Driver Conventions"
Cohesion: 0.24
Nodes (9): Gestures: Tap, Double tap, Hold, NavigationConfig.h (NAV_LONG_PRESS_MS, NAV_DOUBLE_TAP_WINDOW_MS), NavigationGestureLogic.h (gesture recogniser), Remote user journey, Screen-by-screen gesture table, OLED 2.42" 128x64 I2C SSD1309, Controls: one-button gestures (Rtap, R2x, Rhold), ScreenDriverConfig.h (OLED controller selection) (+1 more)

### Community 91 - "Code Patterns & Project Guidelines"
Cohesion: 0.25
Nodes (5): Code Patterns & Project Guidelines, Make workflow (test, check, build, upload), Quick start (make targets, PlatformIO Core), Release tagging (vMAJOR.MINOR.PATCH via make release), Version stamping from git release tag

### Community 92 - "ResponseTuningLogic.h"
Cohesion: 0.24
Nodes (10): nextTuningParameter(), TuningAxis, Steering, Throttle, TuningParameter, Deadzone, Expo, Rate (+2 more)

### Community 93 - "Round Trip Stats Drain"
Cohesion: 0.29
Nodes (7): TelemetryLink::drainRttStats(), RttDrainResult, lastRtt, maxMs, minMs, sampleCount, sumMs

### Community 94 - ".dispatch"
Cohesion: 0.29
Nodes (3): rxShouldAdopt(), setServoCalibration(), test_rx_adopts_only_on_difference()

### Community 95 - "CarUpdateStage"
Cohesion: 0.40
Nodes (5): CarUpdateStage, NotRequested, Requesting, Unanswered, Underway

### Community 96 - ".requestExit"
Cohesion: 0.17
Nodes (7): SafetyMode::begin(), SafetyMode, _lastSendTime, SEND_INTERVAL_MS, SettingsResetMode::begin(), SettingsResetMode, _resetDone

### Community 98 - "MenuCursorState"
Cohesion: 0.50
Nodes (3): MenuCursorState, held, seenCentred

### Community 100 - "Result"
Cohesion: 0.50
Nodes (4): Result, Exit, None, Selected

### Community 101 - "State"
Cohesion: 0.67
Nodes (3): State, Adjusting, Confirmed

### Community 104 - "rampedEscMicros"
Cohesion: 0.33
Nodes (6): rampedEscMicros(), test_changing_side_ramps_out_from_neutral(), test_no_time_passing_moves_nothing_away_from_neutral(), test_ramp_limits_movement_away_from_neutral(), test_ramp_stops_at_the_target(), test_releasing_the_throttle_is_never_delayed()

## Ambiguous Edges - Review These
- `Unlabelled large button footprint (left, bottom edge)` → `SW3 BTN_A illuminated button`  [AMBIGUOUS]
  hardware/remote-mainboard/fab/remote-mainboard-assembly-drawing.pdf · relation: references
- `Unlabelled large button footprint (right, bottom edge)` → `SW4 BTN_B illuminated button`  [AMBIGUOUS]
  hardware/remote-mainboard/fab/remote-mainboard-assembly-drawing.pdf · relation: references
- `Navigation map (Boot -> Home -> Menu -> Radio/System)` → `Toggle switch`  [AMBIGUOUS]
  parts.txt · relation: conceptually_related_to

## Knowledge Gaps
- **439 isolated node(s):** `LINKED_REPAINT_INTERVAL_MS`, `UNLINKED_REPAINT_INTERVAL_MS`, `LOSS_WINDOW_MS`, `_shownState`, `_lastRepaintAt` (+434 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 632 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **6 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `VehicleData` connect `Throttle Test And Commands` to `Joystick Calibration Wizard`, `Calibration Flow`, `ControlConfig.h`, `Response Tuning Screen`, `Servo Mapping And Calibration`, `test_joystick_send_logic.cpp`, `Shared Types And Mode Machine`, `Channel Advertise And Sync`, `Firmware Update Request Logic`, `Vehicle Command Receiver`, `.dispatch`?**
  _High betweenness centrality (0.034) - this node is a cross-community bridge._
- **Are the 59 inferred relationships involving `Remote main board assembly drawing (component placement)` (e.g. with `C1 4.7uF (charger input)` and `C10 100nF (LSTICK_X filter)`) actually correct?**
  _`Remote main board assembly drawing (component placement)` has 59 INFERRED edges - model-reasoned connections that need verification._
- **What connects `LINKED_REPAINT_INTERVAL_MS`, `UNLINKED_REPAINT_INTERVAL_MS`, `LOSS_WINDOW_MS` to the rest of the system?**
  _439 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `Runtime Settings Storage` be split into smaller, more focused modules?**
  _Cohesion score 0.06957047791893527 - nodes in this community are weakly interconnected._
- **Why does `ResponseTuningScreen` connect `Response Tuning Screen` to `Shared Types And Mode Machine`, `Calibration Flow`, `ResponseTuningLogic.h`, `State`?**
  _High betweenness centrality (0.024) - this node is a cross-community bridge._

### Low-confidence Hints
_AMBIGUOUS edges — the extractor was unsure. Verify before acting on these._

- **What is the exact relationship between `Unlabelled large button footprint (left, bottom edge)` and `SW3 BTN_A illuminated button`?**
  _Edge tagged AMBIGUOUS (relation: references) - confidence is low._
- **What is the exact relationship between `Unlabelled large button footprint (right, bottom edge)` and `SW4 BTN_B illuminated button`?**
  _Edge tagged AMBIGUOUS (relation: references) - confidence is low._