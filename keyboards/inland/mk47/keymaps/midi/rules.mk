# MIDI over USB — required for note sending
MIDI_ENABLE = yes

# Disable RGB matrix: not needed for MIDI-only use, reduces firmware size
# and avoids I2C peripheral initialization overhead.
RGB_MATRIX_ENABLE = no

# Disable audio (not present on MK47 hardware)
AUDIO_ENABLE = no

# Console and command not needed in production MIDI firmware
CONSOLE_ENABLE = no
COMMAND_ENABLE = no
