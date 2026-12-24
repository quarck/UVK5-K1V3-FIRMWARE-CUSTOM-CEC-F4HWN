# Stats

![Alt](https://repobeats.axiom.co/api/embed/6ade85424d6a28615a40ff35a1bd0127903a6239.svg "Repobeats analytics image")

# CECHWN Firmware

CECHWN is the F4HWN Fusion-based firmware edition for the UV-K1 and UV-K5 V3
radios, with CEC's HF receiver features integrated. The current firmware
version is **v8.1**. It is not intended for the UV-K5 V1.

## Features

- CEC HF mode, opened with `F` + `0`, with AM, LSB, USB and CW reception.
- Fine HF tuning in 100 Hz steps and PTT-controlled scanning in 15 kHz steps.
- CW receive tone selection from 300 to 1100 Hz with `SetCW`.
- Normal-VFO demodulation selection (`SetDemo`) and selectable 16, 48 or
  72 MHz CPU clock (`SetCLK`).
- Audio output selection for radios with a Bluetooth module whose active-high
  enable is wired to PC13 (the former flashlight pin): speaker (`SPKR`), both
  (`BT+SP`) or Bluetooth only (`BTONL`). Assign `AUDIO OUTPUT` to `F1Long` or
  `F2Long`. The choice is kept across power-off, and the enable is high only
  while there is audio to play.
- Keypad lock that covers every key, PTT and side keys included; hold `F` to
  unlock. It does not exist inside HF mode and the overlay apps.
- Background APRS reception (`AprsRx`, `AprsAk` and `AprsBn` menus, off by
  default), paused in HF mode. The APRS app shows and sends the messages.
- No VOX, to make room in flash.
- CECHWN status-bar and menu styling, plus the F4HWN overlay-app platform.
- F4HWN Spectrum analyzer launched with `F` + `5` after installing its overlay
  app. The resident analyzer is disabled to keep the firmware within the
  radio's internal flash capacity.

See [RELEASE_NOTES.md](RELEASE_NOTES.md) for version history and details.

## Build the firmware

Build from the repository root with CMake and the ARM GNU toolchain available:

```sh
cmake --preset CECHWN
cmake --build --preset CECHWN
```

The firmware image is written to:

```text
build/CECHWN/f4hwn.cechwn.bin
```

## Build and install the Spectrum app

It draws one bar per measured bin and starts at 128 bins of 12.5 kHz. In manual dB
a dotted outline holds the maximum of the last 5 to 10 seconds. Hold `MENU` in it
for the key reference.

The Spectrum analyzer is a separately installed overlay app. Building it with
the repository helper requires Docker:

```sh
./compile-app.sh spectrum
```

This creates `build/Apps/Spectrum.app`. Install it over the radio's USB serial
connection (replace `COMx` with the radio's port):

```sh
python App/apps/install_app.py COMx build/Apps/Spectrum.app --verify
```

The APRS app is built and installed the same way (`./compile-app.sh aprs`).

The installer requires Python's `pyserial` package. Once installed, open the
Spectrum analyzer with `F` + `5`.

## Flash the firmware

1. Confirm the image is for a UV-K1 or UV-K5 V3.
2. Back up the radio's calibration data before flashing.
3. Put the radio in DFU/flash mode and flash
   `build/CECHWN/f4hwn.cechwn.bin` with [UV Studio](https://armel.github.io/uvstudio/).
4. Do not disconnect power or the programming cable while flashing.

Use the firmware at your own risk, and check local regulations before
transmitting. Incorrect firmware or an interrupted flash can make the radio
unusable.
