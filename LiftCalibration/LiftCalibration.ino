// Arduino Mega, assembled four-bar lift. See README.md before powering servos.
// Positions are commands, not measurements. Secure the lift independently.
#include <Arduino.h>
#include <Servo.h>
#include <EEPROM.h>
#include <util/atomic.h>

constexpr byte topPin = 8, bottomPin = 9;  // Verify against physical wiring.
constexpr int lowUs = 1500, highUs = 2100, stepUs = 5;
constexpr int count = (highUs - lowUs) / stepUs + 1;
constexpr unsigned long settleMs = 250;
Servo topServo, bottomServo;
int saved[count];  // Zero means no recorded bottom pulse at this index.
int indexNow = 0, bottomUs = highUs;
bool active = false;
unsigned long lastMove;

int topAt(int i) { return lowUs + stepUs * i; }
bool inRange(int us) { return us >= lowUs && us <= highUs; }

// Reserve the final 484 EEPROM bytes. Each point has an index-specific tag
// and a check byte. Invalidate first and commit last to detect torn writes.
int slot(int i) { return EEPROM.length() - 4 * (count - i); }
byte checkByte(int i, int us) { return 0x59 ^ i ^ lowByte(us) ^ highByte(us); }

void restore() {
  for (int i = 0; i < count; ++i) {
    const int addr = slot(i);
    int us;
    EEPROM.get(addr + 1, us);
    if (EEPROM.read(addr) == 0x80 + i && inRange(us) &&
        EEPROM.read(addr + 3) == checkByte(i, us)) {
      saved[i] = us;
      indexNow = i; // Preview highest recorded point. Never auto-attach.
      bottomUs = us;
    }
  }
}

void savePoint() {
  if (saved[indexNow] == bottomUs) return;
  const int addr = slot(indexNow);
  EEPROM.update(addr, 0);
  EEPROM.put(addr + 1, bottomUs);
  EEPROM.update(addr + 3, checkByte(indexNow, bottomUs));
  EEPROM.update(addr, 0x80 + indexNow);
  saved[indexNow] = bottomUs;
}

void statusLine() {
  Serial.print(active ? F("ACTIVE ") : F("PREVIEW "));
  Serial.print(indexNow);
  Serial.print(F("/120 top D8="));
  Serial.print(topAt(indexNow));
  Serial.print(F(" bottom D9="));
  Serial.print(bottomUs);
  Serial.print(F(" us trim="));
  Serial.print(bottomUs - (highUs - indexNow * stepUs));
  Serial.println(saved[indexNow] == bottomUs ? F(" saved") : F(" unsaved"));
}

void help() {
  Serial.println(F("115200 baud, Newline. Support lift; use current limiting."));
  Serial.println(F("g 1500 2100 = preview top/bottom us; g 1500 = recall saved pair"));
  Serial.println(F("a activate preview | x stop pulses (does not cut power)"));
  Serial.println(F("w/s step up/down 5 us | +/- bottom trim 1 us"));
  Serial.println(F("blank line or k save active pair | p export detached | ? help"));
}

void stopPulses() {
  if (active) {
    topServo.detach();
    bottomServo.detach();
  }
  digitalWrite(topPin, LOW);
  digitalWrite(bottomPin, LOW);
  active = false;
}

void drivePair() {
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
    if (!active) {
      topServo.attach(topPin);
      bottomServo.attach(bottomPin);
    }
    topServo.writeMicroseconds(topAt(indexNow));
    bottomServo.writeMicroseconds(bottomUs);
  }
  active = true;
  lastMove = millis();
}

void exportTable() {
  Serial.println(F("struct LiftPosition { int topUs, bottomUs; };"));
  Serial.println(F("const LiftPosition calibration[] = {"));
  int recorded = 0;
  for (int i = 0; i < count; ++i) {
    if (!saved[i]) continue;
    ++recorded;
    Serial.print(F("  {"));
    Serial.print(topAt(i));
    Serial.print(F(", "));
    Serial.print(saved[i]);
    Serial.println(F("},"));
  }
  if (!recorded) Serial.println(F("  // Empty: no points saved"));
  Serial.print(F("}; // Saved pairs: "));
  Serial.print(recorded);
  Serial.println(F("/121. Missing points omitted."));
}

// Accept exactly four digits per pulse. No arbitrary jumps while attached.
int parsePulse(const char* digits) {
  int us = 0;
  for (byte i = 0; i < 4; ++i) {
    if (!isDigit(digits[i])) return 0;
    us = us * 10 + digits[i] - '0';
  }
  return us;
}

void preview(const char* line) {
  const size_t len = strlen(line);
  if ((len != 6 && len != 11) || line[1] != ' ' || (len == 11 && line[6] != ' ')) {
    Serial.println(F("Use g TOP or g TOP BOTTOM in us."));
    return;
  }
  const int top = parsePulse(line + 2);
  if (!inRange(top) || (top - lowUs) % stepUs) {
    Serial.println(F("Top must be 1500..2100 in steps of 5."));
    return;
  }
  const int i = (top - lowUs) / stepUs;
  const int bottom = len == 6 ? saved[i] : parsePulse(line + 7);
  if (!inRange(bottom)) {
    Serial.println(F("Missing point or bottom outside 1500..2100."));
    return;
  }
  indexNow = i;
  bottomUs = bottom;
}

void command(const char* line) {
  if (*line == 'g') {
    if (active) Serial.println(F("Stop pulses before selecting a pair."));
    else preview(line);
    return;
  }
  if (strlen(line) > 1) {
    Serial.println(F("One command per line."));
    return;
  }
  const char key = *line;
  if (key == '?') return help();
  if (key == 'p') {
    if (active) Serial.println(F("Support lift and stop pulses before export."));
    else exportTable();
    return;
  }
  if (key == 'a') {
    if (!active) drivePair();
    return;
  }
  if (active && millis() - lastMove < settleMs) {
    Serial.println(F("Wait 250 ms after moving. Command ignored."));
    return;
  }
  if (!key || key == 'k') {
    if (active) savePoint();
    else Serial.println(F("Preview only. Nothing saved."));
    return;
  }
  int next = indexNow, bottom = bottomUs;
  if (key == 'w' || key == 's') {
    const int direction = key == 'w' ? 1 : -1;
    next += direction;
    if (next < 0 || next >= count) {
      Serial.println(F("Top limit."));
      return;
    }
    // Carry trim into unrecorded points. Reuse prior calibration on return.
    bottom = saved[next] ? saved[next] : bottomUs - direction * stepUs;
    if (active && abs(bottom - bottomUs) > 10) {
      Serial.println(F("Saved neighbor differs by >10 us. Check alignment before proceeding."));
      return;
    }
  } else if (key == '+' || key == '-') {
    bottom += key == '+' ? 1 : -1;
  } else {
    Serial.println(F("Unknown command. Send ? for help."));
    return;
  }
  if (!inRange(bottom)) {
    Serial.println(F("Bottom limit. Pair unchanged."));
    return;
  }
  indexNow = next;
  bottomUs = bottom;
  if (active) drivePair();
}

void setup() {
  pinMode(topPin, OUTPUT);
  pinMode(bottomPin, OUTPUT);
  stopPulses();
  Serial.begin(115200);
  restore();
  help();
  statusLine();
}

void loop() {
  static char line[16];
  static byte length;
  static bool discard;
  if (!Serial.available()) return;
  const char ch = Serial.read();
  if (ch == 'x' || ch == 'X') {
    stopPulses();
    discard = true;
    statusLine();
  } else if (ch == '\n') {
    if (!discard) {
      line[length] = 0;
      command(line);
      statusLine();
    }
    length = 0;
    discard = false;
  } else if (ch != '\r' && !discard) {
    if (length < sizeof(line) - 1 && ch >= ' ' && ch <= '~') line[length++] = ch;
    else discard = true;
  }
}
