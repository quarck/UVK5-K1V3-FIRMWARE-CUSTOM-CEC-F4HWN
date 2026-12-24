# CECHWN v7.2.2 for UV-K5 V3
<img width="3000" height="4000" alt="1796577673256" src="https://github.com/user-attachments/assets/8374cfeb-c663-4ab6-812b-10128cb3e84f" />
<img width="3000" height="4000" alt="1796577673289" src="https://github.com/user-attachments/assets/613129c2-1571-40b8-b799-11bf1d36d1b0" />

CECHWN is an experimental firmware build for the UV-K5 V3. It combines F4HWN
Fusion features and its built-in spectrum analyzer with CEC's SI4735-based HF
receiver. `F` + `5` opens the F4HWN spectrum analyzer with an ApeX-style
16-row waterfall history. It is intended for the UV-K5 V3/PY32F071 build in
this source tree; verify the target before flashing.
The Main VFO status line shows the CPU clock beside the CECHWN label. The
`Radio` menu's `SetCLK` option selects 16, 48 or 72 MHz and applies the saved
selection on the next reboot. The 16 and 72 MHz settings may affect USB
recognition; 48 MHz remains the default.

## Build

From this directory, configure and build the CECHWN preset:

```sh
cmake --preset CECHWN
cmake --build --preset CECHWN --parallel
```

On Windows, install CMake, Ninja, and the Arm GNU Toolchain, and make sure
`cmake`, `ninja`, and `arm-none-eabi-gcc` are available on `PATH`. Then run
`compile-windows.bat` from Command Prompt or PowerShell to build and verify the
CECHWN image.

With the Docker-based `compile-firmware.sh`, pass `CECHWN` to build this edition;
`All` builds every release preset.

The firmware image is generated at:

```text
build/CECHWN/f4hwn.cechwn.bin
```

`SetFnt` remains available through the normal display settings menu.

Back up the radio's calibration data before flashing. Use a firmware image
built for your exact radio hardware.

## Bluetooth audio output

For radios with a Bluetooth module whose enable, active high, is wired to PC13 (the
former flashlight pin). Assign `AUDIO OUTPUT` to `F1Long` or `F2Long`; each long
press, in HF mode too, selects the speaker (`SPKR`), both (`BT+SP`) or Bluetooth
only (`BTONL`). The status bar shows the current output in place of the CECHWN
label, and it is kept across power-off. The enable is high only while there is
audio to play, like the speaker amplifier.

VOX is removed from this branch to make room in flash.

## HF screen controls

- From the normal VFO screen, press `0` to enter HF. Press `EXIT` on the HF
  screen to save and return.
- `MENU` cycles the highlighted field: `BND` → `STP` → `LNA` → `BW` → `BFO`.
- `UP` / `DOWN` tune by the selected step. `*` selects the previous step; in
  SSB/CW it also selects the final 100 Hz digit, which `UP` / `DOWN` adjust.
- Short `F` toggles `FM`/`AM`; in sideband modes it cycles `LSB` → `USB` → `CW`
  → `LSB`. Hold `F` for about 1.2 seconds to switch `FM`/`AM` to `USB`, or
  sideband/CW to `AM`.
- `SIDE1` and `SIDE2` adjust the highlighted field:

  | Field | `SIDE1` | `SIDE2` |
  | --- | --- | --- |
  | `BND` | Next band | Previous band |
  | `STP` | Increase step | Decrease step |
  | `LNA` | Advance gain/AGC cycle | Advance gain/AGC cycle |
  | `BW` | Next bandwidth | Previous bandwidth |
  | `BFO` | +5 Hz | -5 Hz |

- Step values are `1`, `5`, `10`, `50`, `100`, `500` and `1000` kHz.
- Bandwidth values cycle through `1.2`, `2.2`, `3.0`, `4.0`, `0.5` and
  `1.0` kHz. LNA cycles through attenuation `0`, `1`, `5`, `15`, `26`, then
  `AGC`.
- `4` launches the HF `CW Decode` overlay in AM or SSB/CW mode. It samples the
  SI4735 RSSI envelope and returns to the HF screen on `EXIT`; it does not
  retune or transmit through the normal VFO. This requires `CWDecode.app`
  version 1.3 or later (API level 5) installed in an external Apps slot. Build
  it separately with `./compile-app.sh cwdecode`; see
  [the CW Decode app notes](App/apps/cwdecode/README.md) for installation and
  controls. The app is not embedded in the firmware image.
- `1` adjusts BFO by +10 Hz where BFO adjustment is available.
- `0` opens the HF band list. `1`–`7` select the visible row; `0` advances
  pages and closes the list after the final page. `EXIT` closes it.
- Direct frequency entry starts with `2`, `3` or `5`–`9`; after it starts, all
  digits can be entered. In AM/SSB/CW, press `1` (when the BFO field is not
  selected) to start a sub-10 MHz entry such as `01.3854`, then enter the
  remaining digits. The decimal point is inserted automatically, and `EXIT`
  cancels an incomplete entry. `0` opens the band list; `1` adjusts BFO on FM
  or when the BFO field is selected.
- AM and SSB/CW entry accepts one additional digit after the decimal point
  (for example, enter `01.3854` for 1.3854 MHz). SSB/CW applies the 100 Hz
  remainder with the BFO; AM rounds to the nearest 1 kHz because the SI4735
  AM tuner cannot tune in 100 Hz steps. FM entry is unchanged.

See [RELEASE_NOTES.md](./RELEASE_NOTES.md) for changes in v7.2.2.

> [!NOTE]
> In `FM` mode, pressing either side key currently returns from the HF screen.
> Switch to `AM` or use the band list to change bands.

The signal meter uses the SI4735 RSSI reading; the numeric display reports
`dBuV`, with SNR shown separately. The green LED turns on at 34 dBuV (S9) or
stronger and turns off below that threshold.

The CECHWN menu includes the Fusion `SetFnt` display setting. It changes both
the small text font and the large frequency-digit font. The selection is saved
in the active configuration bank. Font 13 uses the Minecraft typeface for
small system text, large labels and frequency digits, and is labeled
`MINECRAFT`. Font 14 uses the supplied custom glyph tables for small text,
large labels and frequency digits, and is labeled `FONT 14`.
The `SetCLK` setting is stored outside the multiboot configuration banks, so it
remains in effect when switching banks.

## Credits and licensing

This is a derivative firmware tree. Attribution:

- [Armel / F4HWN](https://github.com/armel/uv-k1-k5v3-firmware-custom) and
  [Muzkr](https://github.com/muzkr) — F4HWN firmware and UV-K1/UV-K5 V3 work.
- [Egzumer](https://github.com/egzumer/uv-k5-firmware-custom) — firmware
  foundation and contributions.
- [DualTachyon](https://github.com/DualTachyon/uv-k5-firmware) — original
  open-source UV-K5 firmware foundation.
- `fastenaught-byte` — CECHWN integration, porting and project-specific
  HF changes.

The project `LICENSE` identifies Apache License 2.0 for this firmware tree;
third-party components may have separate licenses. Keep the existing license,
copyright and attribution notices when redistributing. These credits do not
transfer copyright or create a separate license grant on behalf of any named
contributor.
