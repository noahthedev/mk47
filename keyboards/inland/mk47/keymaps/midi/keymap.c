// Copyright 2024 QMK Contributors
// SPDX-License-Identifier: GPL-2.0-or-later
//
// Inland MK47 — MIDI keymap
//
// All 47 keys send MIDI note-on/note-off messages over USB.
// Notes map chromatically, left-to-right, bottom-to-top:
//
//   Row 0 (top):  C5  C#5 D5  D#5 E5  F5  F#5 G5  G#5 A5  A#5 B5   (MIDI 72-83)
//   Row 1:        C4  C#4 D4  D#4 E4  F4  F#4 G4  G#4 A4  A#4 B4   (MIDI 60-71)
//   Row 2:        C3  C#3 D3  D#3 E3  F3  F#3 G3  G#3 A3  A#3 B3   (MIDI 48-59)
//   Row 3 (bot):  C2  C#2 D2  D#2 E2  [F2 — 2U spacebar]            (MIDI 36-41)
//                                          G2  G#2 A2  A#2 B2       (MIDI 43-47)
//   Note: F#2 (MIDI 42) is not mapped; the spacebar plays F2 (41).
//
// MIDI channel: 1 (index 0 internally)
// Velocity: 127 on press, 0 on release

#include QMK_KEYBOARD_H
#include "qmk_midi.h"

// ---------------------------------------------------------------------------
// Custom keycodes — one per MIDI note, 36 (C2) through 82 (A#5), 47 total
// ---------------------------------------------------------------------------
enum midi_keycodes {
    MN_36 = SAFE_RANGE,  // C2
    MN_37,               // C#2 / Db2
    MN_38,               // D2
    MN_39,               // D#2 / Eb2
    MN_40,               // E2
    MN_41,               // F2
    MN_42,               // F#2 / Gb2
    MN_43,               // G2
    MN_44,               // G#2 / Ab2
    MN_45,               // A2
    MN_46,               // A#2 / Bb2
    MN_47,               // B2

    MN_48,               // C3
    MN_49,               // C#3 / Db3
    MN_50,               // D3
    MN_51,               // D#3 / Eb3
    MN_52,               // E3
    MN_53,               // F3
    MN_54,               // F#3 / Gb3
    MN_55,               // G3
    MN_56,               // G#3 / Ab3
    MN_57,               // A3
    MN_58,               // A#3 / Bb3
    MN_59,               // B3

    MN_60,               // C4  — Middle C
    MN_61,               // C#4 / Db4
    MN_62,               // D4
    MN_63,               // D#4 / Eb4
    MN_64,               // E4
    MN_65,               // F4
    MN_66,               // F#4 / Gb4
    MN_67,               // G4
    MN_68,               // G#4 / Ab4
    MN_69,               // A4  — Concert pitch (440 Hz)
    MN_70,               // A#4 / Bb4
    MN_71,               // B4

    MN_72,               // C5
    MN_73,               // C#5 / Db5
    MN_74,               // D5
    MN_75,               // D#5 / Eb5
    MN_76,               // E5
    MN_77,               // F5  — 2U spacebar
    MN_78,               // F#5 / Gb5
    MN_79,               // G5
    MN_80,               // G#5 / Ab5
    MN_81,               // A5
    MN_82,               // A#5 / Bb5
};

// ---------------------------------------------------------------------------
// Lookup table: index = (keycode - MN_36), value = MIDI note number
// Ordered by physical position: row 0 (top) first, row 3 (bottom) last.
// ---------------------------------------------------------------------------
static const uint8_t midi_note_map[47] = {
    // Row 0 (top): C5–B5 (MIDI 72–83)
    72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83,
    // Row 1: C4–B4 (MIDI 60–71)
    60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71,
    // Row 2: C3–B3 (MIDI 48–59)
    48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59,
    // Row 3 (bottom): C2–F2, G2–B2 (MIDI 36–41, 43–47; 11 keys; spacebar = F2/41)
    36, 37, 38, 39, 40, 41, 43, 44, 45, 46, 47
};

// ---------------------------------------------------------------------------
// Keymap
// LAYOUT_planck_mit takes 47 arguments: 12 + 12 + 12 + 11
// Row 3: 5 left keys, 2U spacebar (MN_77), 5 right keys
// ---------------------------------------------------------------------------
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT_planck_mit(
        // Row 0 (top): → note 72–83 via midi_note_map
        MN_36, MN_37, MN_38, MN_39, MN_40, MN_41, MN_42, MN_43, MN_44, MN_45, MN_46, MN_47,
        // Row 1: → note 60–71
        MN_48, MN_49, MN_50, MN_51, MN_52, MN_53, MN_54, MN_55, MN_56, MN_57, MN_58, MN_59,
        // Row 2: → note 48–59
        MN_60, MN_61, MN_62, MN_63, MN_64, MN_65, MN_66, MN_67, MN_68, MN_69, MN_70, MN_71,
        // Row 3 (bottom): → notes 36–41, 43–47 (11 keys; 2U spacebar = note 41/F2)
        MN_72, MN_73, MN_74, MN_75, MN_76,   MN_77,   MN_78, MN_79, MN_80, MN_81, MN_82
    )
};

// ---------------------------------------------------------------------------
// MIDI note dispatch
// ---------------------------------------------------------------------------
bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (keycode >= MN_36 && keycode <= MN_82) {
        uint8_t note = midi_note_map[keycode - MN_36];
        if (record->event.pressed) {
            midi_send_noteon(&midi_device, 0, note, 127);
        } else {
            midi_send_noteoff(&midi_device, 0, note, 0);
        }
        return false;
    }
    return true;
}
