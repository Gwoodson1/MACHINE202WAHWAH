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
| Y / H | Decrease / increase the coin lift pulse by 10 µs per keystroke |
| B | Center the coin lift (1200 µs) |
| C / O | Close / open the claw gradually |
| X or Space | Stop driving, release all keys and cancel pending coin lift movement |

The coin lift starts centered. Tap T or G once to move all the way to an
endpoint. Press X or Space to hold midway, or tap Y or H to switch to fine
adjustments. Y raises the coin lift and H lowers it. Watch the reported
coin lift pulse in the serial terminal as you adjust it.

Drive, main lift and claw keys stay active for 150 ms per character. Use
keyboard auto-repeat to sustain motion. In Arduino Serial Monitor, send
`wr` to drive forward and raise the main lift together for one interval.
Line endings are ignored. Drive power is capped at 30%.

Keyboard mode runs on the Mega alone. The throw sequence and ESP32 sensor
controls are unavailable in this mode.

## PS4 controls

Flash `ESP32/ESP32.ino` to the ESP32 and `sketch_nov29a/sketch_nov29a.ino`
to the Mega 2560. Drive power is capped at 60%.

> **L1 can start an automatic throw.** If the main lift pulse is below
> 1100 µs, pressing L1 drives the robot forward and raises the main lift.
> At 1100 µs the claw opens and the robot stops. Releasing L1
> does **not** cancel the throw. Manual driving, main lift
> and claw inputs are ignored until the throw finishes or times out.
> Disconnecting the controller cancels the throw.

| Control | Action |
| --- | --- |
| Left stick up / down | Drive forward / backward |
| Left stick left / right | Strafe left / right |
| Right stick left / right | Turn left / right |
| Triangle / Cross (hold) | Raise / lower the main lift |
| Square / Circle (hold) | Close / open the claw gradually |
| L1 (press) | Start a throw if the main lift is below the release threshold |
| D-pad Up / Down (hold) | Raise / lower the coin lift |
| D-pad Left / Right (hold) | Close / open the coin clamp gradually |
| R1 (press) | Check for magnetic metal |
| R1 (double press) | Recalibrate the magnetometer |
| R2 (press) | Scan one NFC tag |

During manual control, each lift and the claw hold position when you release
their buttons or press both opposing buttons together. If the connection
times out, the drivetrain stops and the servos hold their positions.

The coin lift starts centered (1200 µs) and the claw starts closed (2000 µs).
The coin clamp on Mega pin 12 starts closed (900 µs), opens to 1500 µs
and holds its position when released.
The main lift uses Mega pins 8 and 9, the claw uses pin 10 and the coin lift
uses pin 11. Use a shared ground and an appropriate servo power supply.

### Magnetic metal check (R1)

Connect the QMC5883P to ESP32 SDA **GPIO 21**, SCL **GPIO 22**, 3.3 V and
ground. The firmware checks for ID `0x80` at I²C address `0x2C`. Keep the
target away and the robot still during startup while it averages five readings.
To recalibrate, remove the target and press R1 twice within 350 ms. Keep the
robot still while the LED is solid yellow (about 400 ms). The average of five
new readings replaces the baseline. A failed reading or controller disconnect
leaves the previous baseline intact. Single scans wait 350 ms for a second press.

Press R1 once per check. The ESP32 reads the latest 50 Hz sample. Green means
a change in magnetic field strength suggests magnetic metal. Red means no
such change was detected. Aluminum and copper can go undetected. Motors,
magnets and robot orientation can also change the field. Scan with motors
stopped and use the same orientation as at startup for best results.

Compare the logged `delta` with and without a known target at the intended
distance. Set `threshold` in `ESP32/Magnetometer.cpp` between the two ranges
(default 150 counts). The firmware scales readings to 1090 counts per gauss to preserve the previous threshold.

### NFC tag scan (R2)

NFC reads run on the ESP32's background task so the reader's timeout does not
pause driving updates. Holding R2 does not repeat reads; release and press it
again to read the same tag again. Rapid presses during a read coalesce into
one pending read. Results appear on the **ESP32 serial monitor at 115200 baud**.

### ESP32 status LED

The ESP32 RGB LED shows the last successful magnetic
check or recognized NFC tag. If a scan fails because the tag is
unknown, missing or unreadable, or the reader is unavailable, the LED
immediately flashes yellow three times and turns off. This works even
when the LED starts off. A new recognized tag or successful magnetic
check overrides the blink. The serial monitor shows the reason for failure.

| Colour | ESP32 GPIO | Magnetic check (R1) | NFC tag (R2) |
| --- | --- | --- | --- |
| 🔴 Red | 25 | Field change below threshold | First UID · `04:51:0D:3B:31:02:89` |
| 🟢 Green | 26 | Field change at or above threshold | Second UID · not configured yet |
| 🔵 Blue | 27 | Unused | Third UID · `04:31:86:A5:31:02:89` |

To assign a tag, copy the UID after `Tag detected:` into the corresponding
entry in `TAG_UIDS` in `ESP32/RfidSensor.cpp`. Keep the quotes, uppercase
hex digits, leading zeros and colons. Re-upload the ESP32 sketch.

The LED uses active-high outputs. All three pins start LOW, and only the
selected colour goes HIGH. See [RGB LED wiring](#rgb-leds) for both boards.

Three yellow blinks means the NFC tag reader failed.
Three red blinks means the metal detector read failed.
Blue blinking means the ESP32 has not yet paired to a controller.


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
| 12               | yellow    | Coin clamp servo control |

### NFC Reader (PN532)

Model is an Elechouse Board V3 for the PN532
NFC reader takes 5V intput on Vcc.

| ESP32 Label | PN532   |
| ---         | ---     |
| D5          |	SS / CS |
| D18         | SCK     |
| D19         | MISO    |
| D23         | MOSI    |
| GND         | GND     |

### Magnetometer ("Metal Detector")

| ESP32 | QMC5883P |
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

### RGB LEDs

| Colour | Arduino Mega digital pin | ESP32 status LED GPIO |
| --- | --- | --- |
| 🔴 Red | 50 | 25 |
| 🟢 Green | 51 | 26 |
| 🔵 Blue | 52 | 27 |

## Common Issues

> Always turn serial monitor off before flashing.

> Never use a USB hub. Use a cable that connects directly to your computer.

### ESP32

Do not use unpowered USB hubs to program the ESP32.

If the Serial monitor begins outputting unrecogniable characters after flashing, press the `EN` button on the ESP32. The expected output should appear immediately.

When write fails and you're not using a USB hub, make sure that all serial monitors are turned off.


### Magnetometer

Our model uses the QMC5883P NOT the HMC5883L, even if the datasheet for the GY-271 module says it's using an HMC5883L. This can apprently happen in clones. This is completely different and requires different libraries to run.
