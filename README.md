# Inland MK47 — QMK MIDI Firmware

Turns the Inland MK47 47-key ortholinear keyboard into a USB MIDI instrument.
All 47 keys send MIDI note-on/note-off messages on channel 1, mapped chromatically
across nearly 4 octaves.

## Note Layout

```
Row 0 (top):
  C2   C#2  D2   D#2  E2   F2   F#2  G2   G#2  A2   A#2  B2
  36   37   38   39   40   41   42   43   44   45   46   47

Row 1:
  C3   C#3  D3   D#3  E3   F3   F#3  G3   G#3  A3   A#3  B3
  48   49   50   51   52   53   54   55   56   57   58   59

Row 2:
  C4   C#4  D4   D#4  E4   F4   F#4  G4   G#4  A4   A#4  B4
  60   61   62   63   64   65   66   67   68   69   70   71
  ^
  Middle C

Row 3 (bottom):
  C5   C#5  D5   D#5  E5   [F5 — 2U spacebar]   F#5  G5   G#5  A5   A#5
  72   73   74   75   76         77              78   79   80   81   82
```

- **MIDI channel:** 1
- **Velocity:** 127 on press, 0 on release

## Prerequisites

1. **QMK firmware** source tree — clone from <https://github.com/qmk/qmk_firmware>
   and run `qmk setup` to install the build toolchain.

2. **WB32 DFU Toolbox** — the standard QMK Toolbox **does not** support the WB32FQ95
   MCU used in the MK47. Download the WB32-compatible toolbox from:
   <https://github.com/WestberryTech/wb32-dfu-updater>

## Installation

Copy this repository's keyboard definition into your QMK tree:

```bash
cp -r keyboards/inland  /path/to/qmk_firmware/keyboards/
```

The `keyboards/inland/mk47/` directory already exists in recent QMK releases.
If it does, only the keymap needs to be copied:

```bash
cp -r keyboards/inland/mk47/keymaps/midi \
      /path/to/qmk_firmware/keyboards/inland/mk47/keymaps/
```

## Build

From the root of your QMK firmware directory:

```bash
qmk compile -kb inland/mk47 -km midi
```

Or with `make` directly:

```bash
make inland/mk47:midi
```

Output file: `inland_mk47_midi.bin`

## Flash

### Step 1 — Enter bootloader mode

Hold the **ESC key** (top-left corner, MIDI note 36 / C2) while plugging the
keyboard into USB. The keyboard will enumerate as a WB32 DFU device.

### Step 2 — Flash

**GUI (Windows/macOS) — WB32 DFU Toolbox:**
1. Open WB32 DFU Toolbox.
2. Click **Open File** and select `inland_mk47_midi.bin`.
3. Click **Download**.

**Command-line (Linux/macOS) — if `wb32-dfu-updater` is on your PATH:**
```bash
qmk flash -kb inland/mk47 -km midi
```

### Step 3 — Verify

Unplug and replug the keyboard (without holding ESC). Open a MIDI monitor:

| OS      | Tool                        |
|---------|-----------------------------|
| macOS   | MIDI Monitor (Snoize)       |
| Windows | MIDI-OX                     |
| Linux   | `aseqdump -p "MK47"`        |

Pressing any key should send a **Note On** message on channel 1 with the note
number shown in the layout above. Releasing sends **Note Off**.

## Customization

### Change MIDI channel
In `keymaps/midi/keymap.c`, change the channel argument (second parameter) in
both `midi_send_noteon` and `midi_send_noteoff` calls:
- `0` = channel 1, `1` = channel 2, …, `15` = channel 16

### Change velocity
Replace `127` (press velocity) in `midi_send_noteon` with any value 1–127.

### Transpose the note range
Change the starting value in `midi_note_map` and update the keycodes in the
keymap array accordingly. The note range 36–82 spans C2–A#5; shifting the
entire map up by 12 would give C3–A#6 (notes 48–94).

### Re-enable RGB lighting
Remove (or comment out) `RGB_MATRIX_ENABLE = no` from `keymaps/midi/rules.mk`.
You will also need to add the RGB matrix configuration (LED positions, driver
settings) to `keyboard.json`.

## Hardware Reference

| Property    | Value                          |
|-------------|--------------------------------|
| MCU         | WestBerry WB32FQ95 (Cortex-M4)|
| Bootloader  | wb32-dfu                       |
| Matrix      | 4 rows × 12 cols, ROW2COL      |
| Row pins    | C6, C7, C8, C9                 |
| Column pins | C1, C2, C3, A0–A7, C4         |
| Layout      | Planck MIT (47 keys, 2U space) |
| RGB driver  | SNLED27351 via I2C1            |
| Flash       | WB32 QSPI (B3/B4/B5, CS:C12)  |
