# Spectrum

Paged overlay port of the resident RF spectrum analyser. It requires API
level 5 (paged loading and the radio operations, settled RSSI and RX state
included) and the app pool: its code takes as many 4 KiB pages as it
needs.

The 4 KiB executable overlay is split into a resident root and seven leaves:

1. bars and max-hold outline renderer;
2. cached labels, channel-name lookup and status line;
3. key handling and settings changes (spectrum view);
4. still-frequency RSSI meter and gain menu;
5. still-mode and frequency-input keys, frequency-input screen;
6. start-up (defaults, register backup, radio set-up), exit (register
   restore) and the key reference;
7. scan/listen transition paths (restart, peak decision, sweep finish and
   listen measurement).

The root owns the per-measurement scan hot path and the listen countdown.
Large mutable buffers live in the `app_main` stack frame, not in the
executable overlay. The labels and gain tables of leaves 2 and 4 are read-only
assets (`gen_assets.py`), read when those screens are drawn. Only the
curve leaf is loaded during steady scanning; the text leaf is loaded when a
label changes or the status line is due, in the same render pass. Like the
resident analyser, the app shows no screen saver.

This version draws one solid bar per measured bin. In manual dB a dotted outline
holds the maximum of the last 5 to 10 seconds. Nothing is saved: every run starts
at 128 bins of 12.5 kHz. Hold MENU for the key reference.

It advertises the `spectrum` shortcut, used by the K1 F+5 path (when NOAA is
absent) and the K10 Spectrum key. UP/DOWN follow the SetNav setting
(`nav_dir`) on the UV-K1, like the resident analyser did; the K10 keeps them
fixed.

Build and install (performed by Armel):

```bash
./compile-app.sh spectrum
python3 App/apps/install_app.py /dev/cu.usbmodemXXXX build/Apps/Spectrum.app --verify
```

The installer takes any free slot of the app pool. The Fusion and CECHWN presets
use `ENABLE_SPECTRUM=false`, so Spectrum must be installed for its shortcut
keys to work. On CECHWN, `F + 5` launches this overlay app.
