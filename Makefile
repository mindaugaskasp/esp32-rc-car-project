PIO := $(shell command -v pio 2>/dev/null || echo ~/.platformio/penv/bin/pio)

# Cached port assignments — written by set-tx / set-rx, gitignored
-include .ports
TX_PORT ?=
RX_PORT ?=

# PORT= on the command line overrides the cached value for one command only
_TX_PORT := $(or $(PORT),$(TX_PORT))
_RX_PORT := $(or $(PORT),$(RX_PORT))
_TX_UPLOAD := $(if $(_TX_PORT),--upload-port $(_TX_PORT),)
_RX_UPLOAD := $(if $(_RX_PORT),--upload-port $(_RX_PORT),)
_TX_MON    := $(if $(_TX_PORT),--port $(_TX_PORT),)
_RX_MON    := $(if $(_RX_PORT),--port $(_RX_PORT),)

# --fail-on-defect level halts the build when a defect at/above this severity is found.
# Medium is the enforced floor: no medium/high defects may be present to build.
# Override on the command line, e.g. make build-tx FAIL_ON=low
FAIL_ON ?= medium

.PHONY: help test check check-format lint lint-tx lint-rx check-tx check-rx build-tx build-rx upload-tx upload-rx ota-tx ota-rx monitor-tx monitor-rx ports get-device-mac set-tx set-rx release hooks clean

help:
	@echo "Usage: make <target> [PORT=/dev/cu.usbserial-xxx]"
	@echo ""
	@echo "  ports         List USB serial devices and cached assignments"
	@echo "  get-device-mac  Print the plugged-in board's MAC address, ready for WifiConfig.h"
	@echo "  set-tx        Save transmitter port  (make set-tx PORT=...)"
	@echo "  set-rx        Save receiver port     (make set-rx PORT=...)"
	@echo "  test          Run native unit tests"
	@echo "  check         Run formatting + static analysis on both firmwares"
	@echo "  check-format  Check for column-alignment padding (spacing rule)"
	@echo "  lint          Check the code rules of CLAUDE.md on both firmwares (needs: brew install llvm)"
	@echo "  check-tx      Run static analysis on transmitter"
	@echo "  check-rx      Run static analysis on receiver"
	@echo "  build-tx      Static-check, then compile transmitter firmware"
	@echo "  build-rx      Static-check, then compile receiver firmware"
	@echo "  upload-tx     Upload transmitter firmware"
	@echo "  upload-rx     Upload receiver firmware"
	@echo "  ota-tx        Upload transmitter firmware over WiFi (remote in update mode)"
	@echo "  ota-rx        Upload receiver firmware over WiFi (car in update mode)"
	@echo "  monitor-tx    Open serial monitor (transmitter baud)"
	@echo "  monitor-rx    Open serial monitor (receiver baud)"
	@echo "  release       Test, check, then tag a release  (make release VERSION=1.2.0)"
	@echo "  hooks         Install the git hook that keeps graphify-out/ in step with the code"
	@echo "  clean         Remove build artifacts"

ports:
	@echo "Available USB serial ports:"
	@$(PIO) device list | awk '/\/dev\//{port=$$1} /USB/{print "  " port}' | sort -u
	@echo ""
	@echo "Cached assignments (saved in .ports):"
	@echo "  TX: $(or $(TX_PORT),(not set))"
	@echo "  RX: $(or $(RX_PORT),(not set))"

# The address comes from the chip itself, so the board needs no firmware yet. Without a
# PORT the tool tries every port, so only one board may be plugged in.
get-device-mac:
	@$(PIO) pkg exec -p tool-esptoolpy -- esptool.py $(if $(PORT),--port $(PORT),) read_mac 2>&1 | awk \
		'{ said = said $$0 "\n" } /^MAC:/ { mac = toupper($$2) } \
		END { if (mac == "") { printf "%s", said; exit 1 } gsub(":", ", 0x", mac); print "{0x" mac "}" }'

set-tx:
	$(if $(PORT),,$(error PORT is required, e.g. make set-tx PORT=/dev/cu.usbserial-xxx))
	@printf 'TX_PORT := $(PORT)\nRX_PORT := $(RX_PORT)\n' > .ports
	@echo "Transmitter port saved: $(PORT)"

set-rx:
	$(if $(PORT),,$(error PORT is required, e.g. make set-rx PORT=/dev/cu.usbserial-xxx))
	@printf 'TX_PORT := $(TX_PORT)\nRX_PORT := $(PORT)\n' > .ports
	@echo "Receiver port saved: $(PORT)"

test:
	$(PIO) test -e native

check: check-format lint check-tx check-rx

check-format:
	@python3 scripts/check_spacing.py

# The rules are in .clang-tidy. Without clang-tidy they are skipped with a notice, so a
# board can still be built on a computer that has only PlatformIO.
lint: lint-tx lint-rx

lint-tx:
	@python3 scripts/lint_firmware.py transmitter

lint-rx:
	@python3 scripts/lint_firmware.py receiver

check-tx:
	$(PIO) check -e transmitter --fail-on-defect $(FAIL_ON)

check-rx:
	$(PIO) check -e receiver --fail-on-defect $(FAIL_ON)

build-tx: check-format lint-tx check-tx
	$(PIO) run -e transmitter

build-rx: check-format lint-rx check-rx
	$(PIO) run -e receiver

upload-tx: check-format lint-tx check-tx
	$(PIO) run -e transmitter --target upload $(_TX_UPLOAD)

upload-rx: check-format lint-rx check-rx
	$(PIO) run -e receiver --target upload $(_RX_UPLOAD)

# A wireless upload reuses the ordinary environment and its finished build, switching
# only the upload method. The computer is on the board's access point with no internet
# at this point, so nothing here may need a download. 192.168.4.1 is the address of
# that access point — see src/config/FirmwareUpdateConfig.h.
OTA_UPLOAD := --target upload --upload-port 192.168.4.1

ota-tx: check-format lint-tx check-tx
	PLATFORMIO_UPLOAD_PROTOCOL=espota $(PIO) run -e transmitter $(OTA_UPLOAD)

ota-rx: check-format lint-rx check-rx
	PLATFORMIO_UPLOAD_PROTOCOL=espota $(PIO) run -e receiver $(OTA_UPLOAD)

monitor-tx:
	$(PIO) device monitor -e transmitter $(_TX_MON)

monitor-rx:
	$(PIO) device monitor -e receiver $(_RX_MON)

# The tag is what scripts/firmware_version.py stamps into both firmwares, so it is
# only made on a clean main that passes the tests and static analysis. Flash both
# boards after tagging: a build made before the tag still reports the previous one.
release:
	$(if $(VERSION),,$(error VERSION is required, e.g. make release VERSION=1.2.0))
	@echo "$(VERSION)" | grep -Eq '^[0-9]+\.[0-9]+\.[0-9]+$$' || { echo "VERSION must be MAJOR.MINOR.PATCH"; exit 1; }
	@test "$$(git rev-parse --abbrev-ref HEAD)" = main || { echo "Releases are tagged on main"; exit 1; }
	@test -z "$$(git status --porcelain)" || { echo "Commit or stash your changes first"; exit 1; }
	@git fetch --quiet origin main
	@test "$$(git rev-parse HEAD)" = "$$(git rev-parse origin/main)" || { echo "main differs from origin/main: pull or push first"; exit 1; }
	$(MAKE) test check
	git tag -a v$(VERSION) -m "Release v$(VERSION)"
	@echo "Tagged v$(VERSION). Publish it with: git push origin v$(VERSION)"

# Once per clone: git does not version .git/hooks, so point it at the tracked ones.
hooks:
	git config core.hooksPath scripts/hooks
	@echo "Hooks installed from scripts/hooks"

clean:
	$(PIO) run --target clean
