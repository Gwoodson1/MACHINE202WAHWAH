#pragma once

namespace StatusLed {
enum Color { RED_CHANNEL, GREEN_CHANNEL, BLUE_CHANNEL };
void begin();
void show(int channel);
}
