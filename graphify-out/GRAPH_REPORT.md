# Graph Report - esp32-rc-car-project  (2026-12-27)

## Corpus Check
- 235 files · ~75,994 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 22 file(s) not represented in the graph (top: (none) 8, .csv 5, .3mf 3)

## Summary
- 2270 nodes · 5000 edges · 109 communities (101 shown, 8 thin omitted)
- Extraction: 76% EXTRACTED · 24% INFERRED · 0% AMBIGUOUS · INFERRED: 1203 edges (avg confidence: 0.86)
- Token cost: 246,232 input · 0 output

## Graph Freshness
- Built from commit: `1fb2a735`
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
- arduino
- Telemetry Link State
- Screen Driver Calls
- Channel Advertise And Sync
- ModeSelectMenu
- Vehicle Command Receiver
- ThrottleTestScreen.cpp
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
- TransmitterMenu.cpp
- ReceiverLinkRecovery
- DebugLogger.cpp
- test_session_log_logic.cpp
- Board 3V3 And Screen
- FirmwareUpdateMode.cpp
- Arming Logic
- CommandMailbox
- Firmware Update Request Logic
- Drive Mode Limits
- Boot Screen
- test_menu_cursor_logic.cpp
- batteryPercentFromMillivolts
- Car Parts And Receiver
- User Journey And Navigation
- NavigationGestureState
- LogLine
- Board Power Path
- DriveModeSelector
- Throttle Test Logic
- LinkModeController
- Build And Check Scripts
- FirmwareRollback.cpp
- Telemetry Receive Handling
- FirmwareUpdateMode
- State
- Firmware Update Screen
- .show
- LinkPhyMode
- test_stick_swipe_logic.cpp
- LED States And OTA Docs
- Remote Parts And Controls
- Board USB Input
- Link Mode Screen
- Auto Reverse Sequence
- unity
- NavigationGesture
- ThrottleShapingLogic.h
- Esp32Pins.h
- Telemetry Report Window
- Gestures: Tap, Double tap, Hold
- Make workflow (test, check, build, upload)
- .show
- Round Trip Stats Drain
- RadioLinkMonitor.cpp
- ControlConfig.h
- SettingsStore.h
- StatusLedDriver (src/drivers/debug)
- State
- EscDriver.cpp
- Item
- HomeState
- rampedEscMicros
- BatteryToCharge
- TransmitterMenuResult
- builtFirmwareVersion
- ResetReason.cpp

## God Nodes (most connected - your core abstractions)
1. `Remote main board assembly drawing (component placement)` - 88 edges
2. `Net GND` - 49 edges
3. `ScreenDriver` - 45 edges
4. `TelemetryLink` - 43 edges
5. `NavigationGesture` - 42 edges
6. `getScreenDriver()` - 37 edges
7. `VehicleCommandReceiver` - 36 edges
8. `VehicleData` - 33 edges
9. `JoystickCalibrationScreen` - 33 edges
10. `ReceiverLinkRecovery` - 32 edges

## Surprising Connections (you probably didn't know these)
- `Controls: one-button gestures (Rtap, R2x, Rhold)` --semantically_similar_to--> `Gestures: Tap, Double tap, Hold`  [INFERRED] [semantically similar]
  README.md → docs/user-journey.md
- `Toggle switch` --conceptually_related_to--> `Navigation map (Boot -> Home -> Menu -> Radio/System)`  [AMBIGUOUS]
  parts.txt → docs/user-journey.md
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

## Communities (109 total, 8 thin omitted)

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
Cohesion: 0.07
Nodes (51): Remote screens and menu diagram, Boot screen, DEBUG switch on the handset, Drive Mode screen, Firmware Update screen, Remote handset layout, Home screen, car linked (NOT ARMED), Home screen, no car yet (SEARCHING) (+43 more)

### Community 6 - "steps"
Cohesion: 0.07
Nodes (26): concurrency, cancel-in-progress, group, environment, runs-on, steps, name, url (+18 more)

### Community 7 - "Response Tuning Screen"
Cohesion: 0.09
Nodes (26): activeSettings(), nextTuningParameter(), TuningAxis, Steering, Throttle, tuningAxisTitle(), TuningParameter, Deadzone (+18 more)

### Community 8 - "Servo Mapping And Calibration"
Cohesion: 0.05
Nodes (40): ActuatorPwmChannel, outputSignal, timer, ActuatorPwmOutput, Esc, Servo, channelOf(), initActuatorPwm() (+32 more)

### Community 9 - "VersionMode"
Cohesion: 0.17
Nodes (10): VersionMode::begin(), currentCarVersionStatus(), VersionMode, _shownCarStatus, _shownCarVersion, CarVersionStatus, Known, NotHeard (+2 more)

### Community 10 - "Channel Scan Scoring"
Cohesion: 0.10
Nodes (31): accumulateChannelScores(), addNetworkToScores(), channelQualityName(), ChannelScores, apCount, score, strongestDisturbance, totalApCount (+23 more)

### Community 11 - "EspNowDriver.cpp"
Cohesion: 0.15
Nodes (16): wasResetUnplanned(), addPeer(), applyTransmitPowerLimit(), enableStandardAndLongRangeReception(), espNowErrorToString(), formatMac(), initEspNow(), printMacAddress() (+8 more)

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
Cohesion: 0.10
Nodes (28): isCarLinkedIn(), chargeReminder(), DashboardData, carBatteryLow, carBatteryPercent, carBatteryVoltage, carSignalStrengthDbm, debugMode (+20 more)

### Community 16 - "Firmware Update Flow"
Cohesion: 0.14
Nodes (24): showUploadProgress(), keepAliveDuringUpload(), runCarFirmwareUpdateUntilRestart(), blinkStatusLed(), blinkStatusLedOnChange(), initStatusLed(), setStatusLed(), StatusColor (+16 more)

### Community 17 - "test_joystick_send_logic.cpp"
Cohesion: 0.07
Nodes (31): DebugMode, Page, PAGE_COUNT, Joystick, PacketTrace, Telemetry, JoystickSender, _sendState (+23 more)

### Community 19 - "Screen Drawing Utilities"
Cohesion: 0.16
Nodes (16): getFlashUsedPercent(), getFreeHeapBytes(), getRamUsedPercent(), ScreenDriver, H, W, drawCalibrationBar(), drawCalibrationMenu() (+8 more)

### Community 20 - "test_home_state_logic.cpp"
Cohesion: 0.16
Nodes (14): signalBarCount(), batteryToCharge(), homeStateFor(), test_a_car_never_heard_is_being_searched_for(), test_a_car_on_another_protocol_is_named_whether_or_not_it_was_heard_before(), test_a_car_that_went_quiet_is_a_lost_link(), test_a_linked_car_is_ready_once_armed(), test_a_low_car_asks_for_a_charge_only_while_linked() (+6 more)

### Community 21 - "arduino"
Cohesion: 0.21
Nodes (3): CommandRequest, EnterFirmwareUpdate, None

### Community 22 - "Telemetry Link State"
Cohesion: 0.07
Nodes (21): TelemetryLink, _freshReport, _lastRejectedAtMs, _lastReportAtMs, _lastSequenceNumber, _latest, _latestLatencyMs, _lostReportCount (+13 more)

### Community 23 - "Screen Driver Calls"
Cohesion: 0.21
Nodes (8): DebugScreen, drawDebugFooter(), drawDebugHeader(), drawScreenHeader(), SettingsResetScreen, drawCarVersion(), drawRttRow(), lossPercentOf()

### Community 24 - "Channel Advertise And Sync"
Cohesion: 0.12
Nodes (18): advertiseChannelAtStartup(), scanForQuietestChannel(), armAdvertisementListener(), ChannelAdvertisementPacket, channel, magic, initChannelBroadcast(), onAdvertisementPacket() (+10 more)

### Community 25 - "ModeSelectMenu"
Cohesion: 0.13
Nodes (14): MenuRow, available, name, value, ModeSelectMenu, _cursor, _cursorState, Result (+6 more)

### Community 26 - "Vehicle Command Receiver"
Cohesion: 0.09
Nodes (15): VehicleCommandReceiver, _armingCount, _echoReceivedAtMicros, _echoTimestampMicros, _failsafeAppliedAfter, _failsafeTripCount, _lastTelemetryAtMs, _loggedRejectedPacketCount (+7 more)

### Community 27 - "ThrottleTestScreen.cpp"
Cohesion: 0.36
Nodes (3): ThrottleTestScreen, _levelPercent, _stepState

### Community 28 - "Battery Voltage Logic"
Cohesion: 0.12
Nodes (24): applyBatteryCalibration(), batteryMillivoltsFromAdc(), smoothBatteryMillivolts(), steadiedBatteryPercent(), updateLowVoltageWarning(), test_a_full_hysteresis_step_moves_the_shown_value_either_way(), test_an_estimate_hovering_within_the_hysteresis_does_not_move_the_shown_value(), test_calibration_scales_per_mille() (+16 more)

### Community 29 - "Drive Mode Tests"
Cohesion: 0.13
Nodes (24): driveModeAtIndex(), throttleLimitForDriveMode(), deflectionFor(), test_a_limited_mode_keeps_its_floor_when_its_cap_reaches_the_whole_scale(), test_caps_increase_with_the_menu_order(), test_caps_never_decrease_with_the_menu_order_on_any_pinion(), test_center_stays_neutral_for_the_receivers_arming_check(), test_command_never_falls_as_the_stick_rises() (+16 more)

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
Cohesion: 0.21
Nodes (11): cappedUptimeSeconds(), logCarHealthIfDue(), sendCarTelemetry(), getSelectedChannel(), takeCounterIncrease(), getBatteryMillivolts(), getLowestBatteryMillivolts(), startLowestBatteryWindow() (+3 more)

### Community 35 - "Calibration Flow"
Cohesion: 0.16
Nodes (13): makeNeutralCommand(), CalibrationFlow, _active, _cursor, _cursorState, _joystick, LISTED_ITEM_COUNT, LISTED_ITEM_NAMES (+5 more)

### Community 36 - "Board Expansion Terminal"
Cohesion: 0.12
Nodes (21): J9 footprint placement (EXPANSION 9-pin screw terminal), J9 EXPANSION 9-pin screw terminal, Net EXT_IO2 (U1 IO2), Net EXT_IO21 (U1 IO21), Net EXT_IO39 (U1 IO39), Net EXT_IO40 (U1 IO40), Net EXT_IO41 (U1 IO41), Net EXT_IO42 (U1 IO42) (+13 more)

### Community 37 - "WiFi Ping Mode"
Cohesion: 0.09
Nodes (20): WifiPingMode::begin(), WifiPingMode, _deliveryAtBegin, _lastScreenUpdate, _lastSendTime, PING_RTT_UNSET, _prevRtt, _rttSampleTotal (+12 more)

### Community 38 - "Input Conditioning Tests"
Cohesion: 0.10
Nodes (28): conditionAxis(), shapeDeflection(), commandAbove(), commandBelow(), linearAxis(), test_full_power_matches_the_unlimited_conditioning(), test_deadzone_edge_returns_center(), test_expo_preserves_full_deflection() (+20 more)

### Community 39 - "Code Patterns & Project Guidelines"
Cohesion: 0.15
Nodes (10): build_src_filter (platformio.ini board membership), Code Patterns & Project Guidelines, L1 comm layer (comm/), L2 app layer (app/), L2 ui layer (ui/), ScreenDriver (base contract example), OLED 2.42" 128x64 I2C SSD1309, Layout and configuration (src/ by altitude, src/config tuning) (+2 more)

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
Cohesion: 0.14
Nodes (17): computeLossPercent(), computeRoundTripMicros(), countLostFrames(), hasCarRebooted(), test_a_gap_counts_the_missing_commands(), test_a_repeated_sequence_number_loses_nothing(), test_consecutive_commands_lose_nothing(), test_counter_increase_is_the_growth_since_the_previous_reading() (+9 more)

### Community 44 - "detectHeldAxisStep"
Cohesion: 0.16
Nodes (9): detectHeldAxisStep(), heldAxisDirection(), heldAxisStepDueAfterMs(), test_hold_waits_for_delay_then_repeats_at_interval(), test_push_steps_once_held_past_minimum(), test_release_and_push_again_starts_over(), test_rest_never_steps(), test_single_sample_glitch_never_steps() (+1 more)

### Community 45 - "ServoCalibrationScreen.cpp"
Cohesion: 0.27
Nodes (4): barValueWithinRange(), ServoCalibrationScreen, _calibration, _stepState

### Community 46 - "Standstill Estimate"
Cohesion: 0.21
Nodes (16): brakeStoppingFactor(), creditStoppingTime(), escOffsetFromNeutral(), isAtStandstill(), isOutsideEscNeutralBand(), noteBraking(), noteDriving(), shapedEscMicros() (+8 more)

### Community 47 - "ThrottleShapingState"
Cohesion: 0.14
Nodes (13): StartKickState, driving, kicking, kickStartedAtMs, ThrottleShapingState, autoReverse, lastShapedAtMs, standstill (+5 more)

### Community 48 - "formatFirmwareVersion"
Cohesion: 0.21
Nodes (8): formatFirmwareVersion(), isReleaseBuild(), isSameFirmwareVersion(), test_a_build_past_a_release_shows_how_far_past(), test_a_release_is_shown_as_its_tag(), test_only_an_unchanged_tagged_build_is_a_release(), test_the_longest_version_fits_the_text_buffer(), test_versions_differing_in_any_field_are_different()

### Community 49 - "TransmitterMenu.cpp"
Cohesion: 0.06
Nodes (43): chosenTransmitterMode(), currentValueText(), entryOpeningPage(), MenuEntry, debugOnly, mode, name, needsCar (+35 more)

### Community 50 - "ReceiverLinkRecovery"
Cohesion: 0.12
Nodes (15): ReceiverLinkRecovery, _advertisedChannel, _advertisedChannelPending, _advertisementHeardAt, _appliedLinkMode, _awaitingCommandAfterAdvertisement, _channelPhase, _joinedChannelAt (+7 more)

### Community 52 - "test_session_log_logic.cpp"
Cohesion: 0.18
Nodes (15): afterSessionLogAppend(), isValidSessionLogIndex(), SessionLogIndex, lineCount, nextSlot, sessionLogSlotForAge(), appendTimes(), test_corrupt_index_is_rejected() (+7 more)

### Community 53 - "Board 3V3 And Screen"
Cohesion: 0.19
Nodes (17): J3 footprint placement (OLED header (pin order selectable)), J4 footprint placement (SCREEN JST connector), C14 100nF (LED1 decoupling), C4 22uF (3V3 output), C9 100nF (3V3 decoupling), J3 OLED header (pin order selectable), J4 SCREEN JST connector, JP1 PIN1 GND/3V3 solder jumper (+9 more)

### Community 54 - "FirmwareUpdateMode.cpp"
Cohesion: 0.11
Nodes (11): runRemoteFirmwareUpdateUntilRestart(), showRemoteUpdateState(), currentNavigationGesture(), FirmwareUpdateProgressHandler, FirmwareUpdateState, ComputerJoined, Failed, Receiving (+3 more)

### Community 55 - "Arming Logic"
Cohesion: 0.20
Nodes (12): isArmed(), isNeutralThrottleCommand(), nextArmingCount(), test_armed_state_persists_through_any_command(), test_band_edges_are_neutral(), test_exact_center_is_neutral(), test_full_throttle_and_full_brake_are_not_neutral(), test_held_full_throttle_never_arms() (+4 more)

### Community 56 - "CommandMailbox"
Cohesion: 0.12
Nodes (14): CommandMailbox, _gapPending, _lastSequenceNumber, _mux, _pending, _pendingAvailable, everReceivedCommand, lastCommandAtMs (+6 more)

### Community 57 - "Firmware Update Request Logic"
Cohesion: 0.09
Nodes (30): makeCommand(), makeFirmwareUpdateRequest(), VehicleData, escSpeed, linkMode, protocolVersion, request, sequenceNumber (+22 more)

### Community 58 - "Drive Mode Limits"
Cohesion: 0.16
Nodes (19): clampPinionTeeth(), DriveMode, Average, FullPower, Slow, SuperSlow, Turtle, driveModeName() (+11 more)

### Community 59 - "Boot Screen"
Cohesion: 0.13
Nodes (5): driveModeMaxThrottlePercent(), DriveModeScreen, GearingScreen, LinkModeScreen, SafetyScreen

### Community 60 - "test_menu_cursor_logic.cpp"
Cohesion: 0.11
Nodes (27): applyMenuCursorStep(), detectMenuCursorStep(), firstVisibleMenuRow(), MenuCursorState, held, seenCentred, MenuCursorStep, Next (+19 more)

### Community 61 - "batteryPercentFromMillivolts"
Cohesion: 0.27
Nodes (10): batteryPercentFromMillivolts(), emptyCell(), fullCell(), test_a_pack_reads_as_its_cells_do(), test_a_pack_with_no_cells_reads_empty(), test_empty_and_full_are_always_reached(), test_percent_is_pinned_at_both_ends_of_the_curve(), test_percent_lies_between_neighbouring_points() (+2 more)

### Community 62 - "Car Parts And Receiver"
Cohesion: 0.17
Nodes (15): Discovery channel fallback and automatic re-link (LinkDiscoveryConfig.h), Green -> red: link lost, RX watchdog trips, ESC forced neutral, 2S LiPo battery, 3650 3900KV brushless motor + 60A ESC set, Car parts (subtotal 232.99), Drivetrain and chassis parts (differentials, gears, shafts, wheels, shocks), ESP32-S3-DevKitC-1 board (WROOM-1U), Steering servo (+7 more)

### Community 63 - "User Journey And Navigation"
Cohesion: 0.14
Nodes (18): Status LED (onboard WS2812), CalibrationFlow::updateRunning() swallows Rhold, Drive Mode screen (limit applied on the remote), DriveModeConfig.h (throttle caps and floor), Menu rows that need the car ("no car"), Navigation map (Boot -> Home -> Menu -> Radio/System), Remote user journey, Saved settings (remote flash) and Reset Settings (+10 more)

### Community 64 - "NavigationGestureState"
Cohesion: 0.29
Nodes (7): NavigationGestureState, longPressReported, pressedAtMs, secondPressPending, tapAwaitingSecond, tapReleasedAtMs, wasPressed

### Community 65 - "LogLine"
Cohesion: 0.20
Nodes (10): LogLine, Event, OwnHealthStatus, PeerHealthStatus, StreamSample, statusLineKind(), retainLatestStatusLine(), StatusLineSlot (+2 more)

### Community 66 - "Board Power Path"
Cohesion: 0.23
Nodes (15): Q1 footprint placement (AO3401A P-MOSFET (VBAT to VSYS, gate on VBUS)), Q3 footprint placement (AO3401A P-MOSFET (power switch, VSYS to VSYS_SW)), SW1 footprint placement (POWER slide switch), C17 1uF (VSYS bypass), C18 1uF (VSYS to PWR_GATE, soft start), D1 B5819W Schottky (VBUS to VSYS), Net PWR_GATE, Net PWR_SW (+7 more)

### Community 67 - "DriveModeSelector"
Cohesion: 0.16
Nodes (8): DriveModeSelector::begin(), DriveModeSelector, _cursor, _cursorState, SafetyMode::begin(), SafetyMode, _lastSendTime, SEND_INTERVAL_MS

### Community 68 - "Throttle Test Logic"
Cohesion: 0.16
Nodes (11): ThrottleLimit, floorPerMille, ratePerMille, computeThrottleTestCommand(), stepThrottleTestPercent(), test_full_level_in_full_power_reaches_wire_ends(), test_level_clamps_at_both_ends(), test_levels_rise_monotonically() (+3 more)

### Community 69 - "LinkModeController"
Cohesion: 0.18
Nodes (9): LinkModeController, CONFIRM_TIMEOUT_MS, _lastSeenTelemetryCount, REQUEST_GIVE_UP_MS, _requestAt, _switchAt, modeName(), setOutgoingLinkMode() (+1 more)

### Community 70 - "Build And Check Scripts"
Cohesion: 0.21
Nodes (4): code_only(), main(), git_output(), version_defines()

### Community 71 - "FirmwareRollback.cpp"
Cohesion: 0.15
Nodes (8): initEsc(), startFirmwareProbation(), initLoopWatchdog(), setLoopWatchdogTimeout(), holdActuatorsSafe(), setup(), setup(), startLinkServices()

### Community 73 - "FirmwareUpdateMode"
Cohesion: 0.15
Nodes (11): FirmwareUpdateMode::begin(), FirmwareUpdateMode, _carRequestStartedAtMs, CarUpdateStage, NotRequested, Requesting, Unanswered, Underway (+3 more)

### Community 74 - "State"
Cohesion: 0.50
Nodes (4): State, Menu, ResultPause, Running

### Community 75 - "Firmware Update Screen"
Cohesion: 0.37
Nodes (5): getScreenDriver(), FirmwareUpdateScreen::showCarRequested(), drawPage(), drawPageAndSendNow(), FirmwareUpdateScreen

### Community 76 - ".show"
Cohesion: 0.52
Nodes (3): BootScreen, clampedPercent(), drawBootScreen()

### Community 77 - "LinkPhyMode"
Cohesion: 0.13
Nodes (19): linkModeFromWire(), linkModeToWire(), LinkPhyMode, LongRange, Standard, rxShouldAdopt(), shouldRevertToStandard(), toggledLinkMode() (+11 more)

### Community 78 - "test_stick_swipe_logic.cpp"
Cohesion: 0.25
Nodes (14): gestureWithStickSwipes(), StickSwipeState, held, seenCentred, centredState(), gesture(), pushAndHold(), test_a_brief_glitch_does_not_swipe() (+6 more)

### Community 79 - "LED States And OTA Docs"
Cohesion: 0.24
Nodes (9): Firmware update mode LED states (blue, cyan, fast cyan, red), LED state table (white, red, green, magenta, blue, cyan), Magenta blink: packet size / protocol version mismatch, Firmware Update (OTA over board hotspot), Home screen (car state: SEARCHING, UPDATE, NOT ARMED, LINK LOST), Rollback / FIRMWARE_PROBATION_MS (30 s), Secrets: LocalSecrets.example.h -> LocalSecrets.h, src/config/LocalSecrets.h (+1 more)

### Community 80 - "Remote Parts And Controls"
Cohesion: 0.22
Nodes (8): 1S Li-ion cell, Analog joystick modules, Parts list (EUR), Remote parts (subtotal 59.00), Shared parts (subtotal 15.00), Toggle switch, Voltage sensor modules 30k/7.5k, Waveshare ESP32-S3-DevKitC-1 board

### Community 81 - "Board USB Input"
Cohesion: 0.27
Nodes (10): F1 footprint placement (1.1A resettable fuse (VBUS_CONN to VBUS)), J1 footprint placement (USB-C receptacle), F1 1.1A resettable fuse (VBUS_CONN to VBUS), J1 USB-C receptacle, Net CC1, Net CC2, Net VBUS_CONN, R1 5.1k (CC1 pull-down) (+2 more)

### Community 82 - "Link Mode Screen"
Cohesion: 0.15
Nodes (13): LinkMode::begin(), LinkMode, _lastSendTime, SEND_INTERVAL_MS, _shownApplied, _shownSwitching, isCarAnsweringOnLastChannel(), isCarFirmwareUpdateUnderway() (+5 more)

### Community 83 - "Auto Reverse Sequence"
Cohesion: 0.27
Nodes (10): autoReverseMicros(), completeReverseSequence(), test_a_forward_pulse_inside_the_neutral_band_does_not_rearm_the_sequence(), test_a_pulse_inside_the_neutral_band_does_not_count_as_braking(), test_a_short_dab_of_brake_never_reaches_reverse(), test_driving_forward_again_rearms_the_sequence(), test_forward_passes_straight_through(), test_once_reversing_the_stick_passes_straight_through() (+2 more)

### Community 84 - "unity"
Cohesion: 0.07
Nodes (29): rebootSecondsRemaining(), RebootMode::begin(), RebootMode, _shownSecondsRemaining, _startedAtMs, LoopGapMonitor, _hasPreviousPass, _previousPassAtMs (+21 more)

### Community 85 - "NavigationGesture"
Cohesion: 0.09
Nodes (30): SettingScreen, _exitRequested, updateTransmitterMenu(), beginMode(), gestureWithSwipes(), readJoystickX(), readJoystickY(), settingScreenFor() (+22 more)

### Community 87 - "ThrottleShapingLogic.h"
Cohesion: 0.22
Nodes (8): AutoReversePhase, Braking, Idle, Releasing, AutoReverseState, nextReverseOnlyBrakes, phase, phaseStartedAtMs

### Community 88 - "Esp32Pins.h"
Cohesion: 0.12
Nodes (10): initButton(), initDebugModeSwitch(), initNavigationInput(), appendSessionLog(), clearSessionLog(), dumpRetainedSessionLog(), dumpRetainedStatusLines(), initSessionLog() (+2 more)

### Community 89 - "Telemetry Report Window"
Cohesion: 0.25
Nodes (8): TelemetryLink::takeReportWindow(), ReportWindow, carLongestLoopMs, carLowestBatteryMillivolts, longestRoundTripMicros, roundTripSampleCount, roundTripSumMicros, shortestRoundTripMicros

### Community 90 - "Gestures: Tap, Double tap, Hold"
Cohesion: 0.43
Nodes (3): Gestures: Tap, Double tap, Hold, NavigationConfig.h (NAV_LONG_PRESS_MS, NAV_DOUBLE_TAP_WINDOW_MS), NavigationGestureLogic.h (gesture recogniser)

### Community 91 - "Make workflow (test, check, build, upload)"
Cohesion: 0.33
Nodes (6): Make workflow (test, check, build, upload), TRANSMITTER_MAC / RECEIVER_MAC, Quick start (make targets, PlatformIO Core), Release tagging (vMAJOR.MINOR.PATCH via make release), Version stamping from git release tag, MAC addresses in src/config/WifiConfig.h

### Community 92 - ".show"
Cohesion: 0.24
Nodes (6): driveModeName, drawBatteryReading(), ReadingPart, font, text, readingWidth()

### Community 93 - "Round Trip Stats Drain"
Cohesion: 0.29
Nodes (7): TelemetryLink::drainRttStats(), RttDrainResult, lastRtt, maxMs, minMs, sampleCount, sumMs

### Community 94 - "RadioLinkMonitor.cpp"
Cohesion: 0.24
Nodes (7): initRadioLinkMonitor(), isBroadcastAddress(), millisSinceLastDeliveredFrame(), notePeerFrame(), onFrameSent(), onPromiscuousFrame(), updateLinkHealth()

### Community 95 - "ControlConfig.h"
Cohesion: 0.28
Nodes (3): initBatteryMonitor(), readBatteryMillivolts(), updateBatteryMonitor()

### Community 96 - "SettingsStore.h"
Cohesion: 0.16
Nodes (7): GearingSelector::begin(), GearingSelector, _pinionTeeth, _stepState, SettingsResetMode::begin(), SettingsResetMode, _resetDone

### Community 98 - "StatusLedDriver (src/drivers/debug)"
Cohesion: 0.29
Nodes (6): L0 drivers layer (drivers/), Reboot countdown in app/TransmitterModeMachine.cpp, STATUS_LED_USES_RGB_ORDER (per-board WS2812 byte order), setStatusLed / blinkStatusLed / updateStatusLed API, StatusLedDriver (src/drivers/debug), Reboot screen (5 s countdown, R2x cancels)

### Community 100 - "State"
Cohesion: 0.29
Nodes (7): State, AlignCenter, Complete, Direction, LeftLimit, RightLimit, TrimCenter

### Community 101 - "EscDriver.cpp"
Cohesion: 0.60
Nodes (4): setEscNeutral(), setThrottleCommand(), updateEsc(), writeEscMicros()

### Community 102 - "Item"
Cohesion: 0.33
Nodes (6): Item, JoystickAxis, ServoAlignment, SteeringFeel, ThrottleFeel, ThrottleTest

### Community 103 - "HomeState"
Cohesion: 0.33
Nodes (6): HomeState, Incompatible, LinkLost, NotArmed, Ready, Searching

### Community 104 - "rampedEscMicros"
Cohesion: 0.33
Nodes (6): rampedEscMicros(), test_changing_side_ramps_out_from_neutral(), test_no_time_passing_moves_nothing_away_from_neutral(), test_ramp_limits_movement_away_from_neutral(), test_ramp_stops_at_the_target(), test_releasing_the_throttle_is_never_delayed()

### Community 105 - "BatteryToCharge"
Cohesion: 0.40
Nodes (5): BatteryToCharge, Both, Car, None, Remote

### Community 106 - "TransmitterMenuResult"
Cohesion: 0.50
Nodes (4): TransmitterMenuResult, Closed, ModeChosen, StillOpen

## Ambiguous Edges - Review These
- `Unlabelled large button footprint (left, bottom edge)` → `SW3 BTN_A illuminated button`  [AMBIGUOUS]
  hardware/remote-mainboard/fab/remote-mainboard-assembly-drawing.pdf · relation: references
- `Unlabelled large button footprint (right, bottom edge)` → `SW4 BTN_B illuminated button`  [AMBIGUOUS]
  hardware/remote-mainboard/fab/remote-mainboard-assembly-drawing.pdf · relation: references
- `Navigation map (Boot -> Home -> Menu -> Radio/System)` → `Toggle switch`  [AMBIGUOUS]
  parts.txt · relation: conceptually_related_to

## Knowledge Gaps
- **452 isolated node(s):** `LINKED_REPAINT_INTERVAL_MS`, `UNLINKED_REPAINT_INTERVAL_MS`, `LOSS_WINDOW_MS`, `_shownState`, `_lastRepaintAt` (+447 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 664 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **8 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `TelemetryData` connect `Telemetry Data Fields` to `Telemetry Receive Handling`, `arduino`, `Telemetry Link State`, `Screen Driver Calls`?**
  _High betweenness centrality (0.033) - this node is a cross-community bridge._
- **Are the 59 inferred relationships involving `Remote main board assembly drawing (component placement)` (e.g. with `C1 4.7uF (charger input)` and `C10 100nF (LSTICK_X filter)`) actually correct?**
  _`Remote main board assembly drawing (component placement)` has 59 INFERRED edges - model-reasoned connections that need verification._
- **What connects `LINKED_REPAINT_INTERVAL_MS`, `UNLINKED_REPAINT_INTERVAL_MS`, `LOSS_WINDOW_MS` to the rest of the system?**
  _452 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `Runtime Settings Storage` be split into smaller, more focused modules?**
  _Cohesion score 0.061507936507936505 - nodes in this community are weakly interconnected._
- **Why does `TelemetryLink` connect `Telemetry Link State` to `Telemetry Data Fields`, `Telemetry Receive Handling`, `test_joystick_send_logic.cpp`, `main_transmitter.cpp`, `Telemetry Report Window`, `Round Trip Stats Drain`?**
  _High betweenness centrality (0.032) - this node is a cross-community bridge._

### Low-confidence Hints
_AMBIGUOUS edges — the extractor was unsure. Verify before acting on these._

- **What is the exact relationship between `Unlabelled large button footprint (left, bottom edge)` and `SW3 BTN_A illuminated button`?**
  _Edge tagged AMBIGUOUS (relation: references) - confidence is low._
- **What is the exact relationship between `Unlabelled large button footprint (right, bottom edge)` and `SW4 BTN_B illuminated button`?**
  _Edge tagged AMBIGUOUS (relation: references) - confidence is low._