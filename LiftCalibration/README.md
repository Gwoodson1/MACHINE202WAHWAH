# Paired four-bar lift calibration

Upload LiftCalibration.ino to the Mega with servo power disconnected. Open USB
Serial Monitor at **115200 baud** with **Newline** or **Both NL & CR**. Send
one command per line. A blank line saves the active point.

Keep the four-bar assembled and independently supported against a fall.
Verify D8 top and D9 bottom with power off. These follow LiftController.h,
while the main README labels them in reverse. Use a known-good current-limited
supply, monitor each servo's current, and keep a physical power cutoff within
reach. Opening the monitor may reset the Mega. A reset or x stops pulses
and may release the lift. Neither cuts servo power. Closing the terminal
can leave both servos holding indefinitely.

1. Check PREVIEW. First boot shows 1500/2100, the existing controller's down
   command. Later boots preview the highest saved index. Neither tells you the
   actual position. Use `g TOP BOTTOM` with two pulse widths in microseconds
   to match the supported linkage, or `g TOP` to recall a saved pair.
   Top must be a multiple of 5. Both commands are limited to 1500–2100 µs.
   These are software bounds, not verified mechanical limits.
2. Only after confirming a compatible starting pair, send `a`. Both commands
   take effect immediately. If the starting pair is unknown, establish a
   mechanical reference first. The sketch cannot sense the starting angles.
3. Wait at least 250 ms and let the linkage settle. Use `+` or `-` to trim
   the bottom by 1 µs. Check for excess current, binding, drift and heat.
   Stop on abnormal behavior. No automatic current protection is provided.
4. Send `k` or a blank line to record or replace the current pair. Verify
   “saved” before leaving the point. Unsaved changes are not stored.
5. Send `w` to increase top by 5 µs or `s` to decrease it by 5 µs.
   New points carry the trim forward. Already saved points recall their
   bottom value. Changes over 10 µs on the bottom are blocked while active.
   Repeat only over verified travel. Do not force all 121 points.
6. Secure the lift, send `x` to stop pulses, then `p` to print saved pairs
   as C++ in ascending top order. Missing points are omitted, so use the
   top value as the key. Export does not change the robot firmware.

The sketch uses Mega EEPROM bytes 3612–4095. Check for other uses before
saving. Previously saved points remain across uploads and resets. Review
the export before reusing the sketch after mechanical changes.
