# AERIX-20x20 firmware

The board runs Betaflight. Betaflight added RP2350 support in 2025.12, and
the RP2354A is the same RP2350A (QFN-60, 30 GPIO) with 2 MB of flash inside
the package, so it uses the RP2350A target.

## What gets flashed

`betaflight/config.h` is the target definition for this board, written in
the same format as the targets in the `betaflight/config` repository. It
sets up:

| Function | Pins |
| --- | --- |
| Gyro ICM-40609-D (SPI0) | SCK GPIO10, MOSI GPIO11, MISO GPIO12, CS GPIO13, INT GPIO9 |
| Blackbox flash W25Q128 (SPI1) | SCK GPIO18, MOSI GPIO19, MISO GPIO20, CS GPIO21 |
| Baro DPS368 (I2C0) | SDA GPIO4, SCL GPIO5 |
| VTX UART (UART0) | TX GPIO0 -> `VTX_RX` pad, RX GPIO1 -> `VTX_TX` pad |
| ELRS receiver (UART1) | TX GPIO26 -> `ELRS_TX` pad, RX GPIO27 -> `ELRS_RX` pad |
| ESC telemetry | RX GPIO3 -> `ESC_TLM` pad |
| SmartAudio | TX GPIO14 -> `SMARTAUDIO` pad |
| Motors | M1 GPIO22, M2 GPIO23, M3 GPIO24, M4 GPIO25 |
| RGB LEDs | data GPIO8 |
| Status LED | GPIO2 |
| Beeper | gate GPIO17 (N-MOSFET, high = sound) |

There is no battery voltage divider or current sensor on this revision, so
Betaflight will not show pack voltage or current. If you need those you have
to add a divider on one of the spare ADC pins (GPIO28/GPIO29).

## How to build / flash it

1. Put `betaflight/config.h` into the `betaflight/config` repository under
   `configs/<manufacturer>/AERIX_20X20/config.h` and build the target with
   the Betaflight build system, or use the Cloud Build with the same config.
   The output is a `.uf2` for RP2350.
2. Unplug the board. Hold the BOOT button (`SW1`) and plug in USB-C. The
   RP2354A shows up as an `RPI-RP2` drive.
3. Copy the `.uf2` onto that drive. The board reboots and Betaflight should
   show up over USB.

If you only want to try the hardware before building a target, flash the
generic `PICO2_2350A` build and remap the pins with the Betaflight CLI
(`resource ...` commands). `betaflight/cli.txt` has the basic settings to
apply after flashing.

For SWD debugging the test points are TP1 (SWCLK), TP2 (SWDIO), TP3 (RUN),
TP4 (GND) and TP5 (3V3).

## OSD

This board has no analog OSD chip and no camera-in / video-out pads. There
is nothing for a MAX7456-style OSD or Betaflight's 2026.6 RP2350 pixel OSD
to connect to, because the pixel OSD needs three video pins (video, video
out and sync detect) that are not wired on `fc-v1`.

For now the OSD options are:

- a digital VTX on UART0 (VTX `TX`/`RX` pads) using MSP DisplayPort, where
  the VTX draws the OSD from the flight controller data, or
- add the analog OSD/video circuit on the next revision of the board.

The `osd` feature is enabled in `betaflight/cli.txt` but will only show
anything if a display port (digital VTX) is connected.
