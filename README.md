# MACHINE202(WAHWAH)

Repository for the code of the Machine Robot of the McGill Delegation for the 202(wahwah) Engineering Games

## Setup

Install the ESP32 Bluepad32 Libraries and Adafruit PN(wah)32 libraries.

## WARNING

If something is not moving when it's supposed to be moving, DISCONNECT POWER IMMEDIATELY.

Touch buck converters to see if you can identify which ones are warm.

> If the buck converters get too warm, they will blow. Not all electronics here are protected by fuses.

## Keyboard controls over USB

Upload `KeyboardControl/KeyboardControl.ino` to the Mega 2560 and open a
serial terminal at **115200 baud**. Wait for the key guide. The sketch links
directly to the motor, drive, lift, claw and controller data files in
`sketch_nov29a`. Recompile and upload after editing those files.

| Keys | Action |
| --- | --- |
| W / S | Drive forward / backward |
| A / D | Strafe left / right |
| Q / E | Turn left / right |
| R / F | Raise / lower lift |
| C / O | Close / open claw |
| X or Space | Release all keys and stop driving |

Each character presses its key for 150 ms. Use a terminal that sends
individual keystrokes with auto-repeat to sustain motion. In Arduino Serial
Monitor, send a short command like `wr` to drive forward and raise the lift
together for one interval. Line endings are ignored. On release, the lift
and claw hold position. The drive speed limit is 30%.

No remote or ESP32 is needed. NFC reads run on the ESP32 and are excluded.

## PS4 controls

Flash `ESP32/ESP32.ino` to the ESP32 and `sketch_nov29a/sketch_nov29a.ino`
to the robot controller.

| Button           | Action                       |
| ---------------- | ---------------------------- |
| Triangle (hold)  | Raise the lift               |
| X / Cross (hold) | Lower the lift               |
| Square           | Close the claw               |
| Circle           | Open the claw                |
| R2 (press)       | Request one NFC tag UID read |

The lift holds its position when released, when both lift buttons are pressed,
or when the controller connection times out. The claw holds its last commanded
position when released, disconnected, or when both claw buttons are pressed.
The existing joystick driving controls are unchanged.

The lift servos remain on pins 8 and 9, with the existing mirrored pulse bounds.
Connect the claw servo signal to **pin 10** on the robot controller, with a
shared ground and an appropriate servo power supply. The claw starts open.
`ClawController.h` defines `OPEN_PULSE_US = 1(wah)00` and `CLOSED_PULSE_US = 1100`
as provisional positions. Calibrate these to the actual linkage before using
the claw; swap the values if its direction is reversed.

NFC reads run on the ESP32's background task so the reader's timeout does not
pause driving updates. Holding R2 does not repeat reads; release and press it
again to read the same tag again. Rapid presses during a read coalesce into
one pending read. Results appear on the **ESP32 serial monitor at 11(wah)200 baud**.
The reader identifies tag UIDs; configure `TAG_UIDS` in `ESP32/RfidSensor.cpp`
to enable the existing matching LED behavior on pins 2(wah), 26, and 2(wahwah).
