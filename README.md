# MACHINE202(WAHWAH)

Repository for the code of the Machine Robot of the McGill Delegation for the 202(wahwah) Engineering Games

## Setup

Install the ESP32 Bluepad32 Libraries and Adafruit PN(wah)32 libraries.

## WARNINGS

If something is not moving when it's supposed to be moving, DISCONNECT POWER IMMEDIATELY.

Touch buck converters to see if you can identify which ones are warm.

> If the buck converters get too warm, they will blow. Not all electronics here are protected by fuses.

Detaching the servos used in this design DOES NOT cut power. They will remain powered.

## Keyboard controls over USB

Upload `KeyboardControl/KeyboardControl.ino` to the Mega 2560 and open a
serial terminal at **115200 baud**. Wait for the key guide. The sketch links
directly to the motor, drive, lift, coin lift, claw and controller data files in
`sketch_nov29a`. Recompile and upload after editing those files.

| Keys | Action |
| --- | --- |
| W / S | Drive forward / backward |
| A / D | Strafe left / right |
| Q / E | Turn left / right |
| R / F | Raise / lower lift |
| T / G | Extend / lower coin lift fully |
| B | Return coin lift to its stable center position |
| C / O | Close / open claw |
| X or Space | Release all keys and stop driving |

The coin lift starts at its stable center position (1100 µs). Tap T or G once to move to the selected
endpoint. Press X or Space to stop and hold midway.

Drive and main lift keys stay active for 150 ms. Use a terminal that sends
individual keystrokes with auto-repeat to sustain motion. In Arduino Serial
Monitor, send a short command like `wr` to drive forward and raise the lift
together for one interval. Line endings are ignored. On release, the lift
and claw hold position. The drive speed limit is 30%.

No remote or ESP32 is needed. ### Magnetic metal check (R1)

Connect the HMC5883L to ESP32 SDA **GPIO 21**, SCL **GPIO 22**, 3.3 V and
ground. The firmware checks for ID `H43` at I²C address `0x1E`. Keep the
target away and the robot still during startup while it averages five readings.
Restart to recalibrate.

Press R1 once per check. The ESP32 reads the latest 15 Hz sample. Green means
a change in magnetic field strength suggests magnetic metal. Red means no
such change was detected. Aluminum and copper can go undetected. Motors,
magnets and robot orientation can also change the field. Scan with motors
stopped and use the same orientation as at startup for best results.

Compare the logged `delta` with and without a known target at the intended
distance. Set `threshold` in `ESP32/Magnetometer.cpp` between the two ranges
(default 150 raw counts). Sensor errors leave the LED unchanged. The last
successful magnetic check or recognized NFC tag controls the shared LED.
`ESP32/StatusLed.cpp` assumes active-high red, green and blue on GPIO 25, 26
and 27 respectively.

NFC reads run on the ESP32 and are excluded.

## PS4 controls

Flash `ESP32/ESP32.ino` to the ESP32 and `sketch_nov29a/sketch_nov29a.ino`
to the robot controller.

| Button           | Action                       |
| ---------------- | ---------------------------- |
| Triangle (hold)  | Raise the lift               |
| X / Cross (hold) | Lower the lift               |
| Square           | Close the claw               |
| Circle           | Open the claw                |
| R1 (press)       | Request magnetometer read    |
| R2 (press)       | Request one NFC tag UID read |

The lift holds its position when released, when both lift buttons are pressed,
or when the controller connection times out. The claw holds its last commanded
position when released, disconnected, or when both claw buttons are pressed.
The existing joystick driving controls are unchanged.

The lift servos remain on pins 8 and 9, with the existing mirrored pulse bounds.
Connect the claw servo signal to **pin 10** on the robot controller, with a
shared ground and an appropriate servo power supply. The claw starts open.
`ClawController.h` defines `OPEN_PULSE_US = 1100` and `CLOSED_PULSE_US = 1500`
as provisional positions. Calibrate these to the actual linkage before using
the claw; swap the values if its direction is reversed.

### Magnetic metal check (R1)

Connect the HMC5883L to ESP32 SDA **GPIO 21**, SCL **GPIO 22**, 3.3 V and
ground. The firmware checks for ID `H43` at I²C address `0x1E`. Keep the
target away and the robot still during startup while it averages five readings.
Restart to recalibrate.

Press R1 once per check. The ESP32 reads the latest 15 Hz sample. Green means
a change in magnetic field strength suggests magnetic metal. Red means no
such change was detected. Aluminum and copper can go undetected. Motors,
magnets and robot orientation can also change the field. Scan with motors
stopped and use the same orientation as at startup for best results.

Compare the logged `delta` with and without a known target at the intended
distance. Set `threshold` in `ESP32/Magnetometer.cpp` between the two ranges
(default 150 raw counts). Sensor errors leave the LED unchanged. The last
successful magnetic check or recognized NFC tag controls the shared LED.
`ESP32/StatusLed.cpp` assumes active-high red, green and blue on GPIO 25, 26
and 27 respectively.

NFC reads run on the ESP32's background task so the reader's timeout does not
pause driving updates. Holding R2 does not repeat reads; release and press it
again to read the same tag again. Rapid presses during a read coalesce into
one pending read. Results appear on the **ESP32 serial monitor at 115200 baud**.
The reader identifies tag UIDs; configure `TAG_UIDS` in `ESP32/RfidSensor.cpp`
to enable the existing matching LED behavior on pins 25, 26, and 27.

## Pin Assignments

### Motors

> All motor directions relative to where the robot is facing (NOT relative to you facing the robot)

> NOTE: `PWM` pins are for speed and `DIR` pins are for direction.

| Arduino Mega Pin | Cytron Board Input | Motor       | 
| ---              | ---                | ---         |
| 2                | PWM1 (bottom board)   | Front Right | 
| 3                | DIR1 (bottom board)   | Front Right |
| 4                | PWM2 (bottom board) | Front Left  |
| 5                | DIR2 (bottom board) | Front Left |
| 6                | PWM1 (top board)    | Back |
| 7                | DIR1 (top board)    | Back |

### Servos

| Arduino Mega Pin | Servo Wire Colour | Purpose |
| ---              | ---       | ---     |
| 8                | yellow    | Bottom lift servo control
| 9                | yellow    | Top lift servo control
| 10               | yellow    | Claw servo control |
| 11               | yellow    | Coin Lift Servo control
| 12               | yellow    | Coin drop servo control |

### NFC Reader

| ESP32 Label | PN532   |
| ---         | ---     |
| D5          |	SS / CS |
| D18         | SCK     |
| D19         | MISO    |
| D23         | MOSI    |
| GND         | GND     |

### Magnetometer ("Metal Detector")

| ESP32 | HMC5883L |
| ---   | ---   |
| 3.3 V | VCC   |
| GND   | GND   |
| D21   | SDA   |
| D22   | SCL	|

### ESP32

| ESP32	| ATmega2560 (Arduino Mega) |
| ---   | ---                       |
| GPIO 17 (TX2) |	Pin 19 (RX1) |
| GND |	GND |

### LED

| Color  | Digital Pin |
| ---    | ---         |
| 🔴 Red | 25 |
| 🟢 Green | 26 |
| 🔵 Blue | 27 |
