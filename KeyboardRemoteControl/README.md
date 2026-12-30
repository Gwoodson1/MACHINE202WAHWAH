# KeyboardRemoteControl

The Mac sends held keys over BLE to the ESP32. The ESP32 sends the same
six-field UART packets as the gamepad firmware. This replaces gamepad and
NFC operation while installed. Upload ESP32/ESP32.ino to restore them.

1. With power off, connect ESP32 TX2 (GPIO 17) to Mega RX1 (19) and GND to GND.
   Leave Mega TX1 disconnected. Use USB power for each board during testing.
2. Keep sketch_nov29a on the Mega. Upload KeyboardRemoteControl.ino to the
   ESP32 using ESP32 Dev Module from esp32 by Espressif Systems (3.x).
   BLE comes with that package. No Bluepad32 library is needed here.
3. With the wheels raised and lift supported, open remote.html in desktop
   Chrome on the Mac. Allow Bluetooth access and select WAHWAH from Connect
   via Bluetooth. Use the page directly without pairing in System Settings.
4. Tap W and verify the wheels stop on release before testing combinations.
   X or space clears held keys. The lift and claw hold position on release.
   Keep a physical power cutoff accessible. The BLE service has no authentication.
   Use it only in a controlled environment.

The page sends the full held-key set every 40 ms while active. The ESP32
clears stale input after 150 ms. The Mega independently times out after
200 ms without UART packets. These are software timeouts, not emergency stops.

ControllerData.h links to sketch_nov29a/ControllerData.h. Rebuild both boards
after changing shared definitions. Motor and servo changes only need a Mega
rebuild. KeyboardControl also links to those same controller sources.
The USB sketch embeds its key mapping directly, so changes to bindings must
also be reflected in this sketch and remote.html.
