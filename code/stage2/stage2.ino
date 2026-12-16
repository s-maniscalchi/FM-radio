#include <Wire.h>

#define TEA5767_ADDR 0x60

const int PIN_CLK = 2;
const int PIN_DT  = 3;
const int PIN_SW  = 4;

// Förinställda kanaler i MHz
const float presets[] = {89.3, 99.3, 101.9, 104.8};
const int numPresets = sizeof(presets) / sizeof(presets[0]);
int currentPreset = 0;

float frequencyMHz = presets[0];
bool muted = false;
int lastClkState = HIGH;
unsigned long lastButtonTime = 0;

void setFrequency(float freq, bool isMuted) {
  unsigned int pll = (unsigned int)(((freq * 1000000.0) + 225000.0) / 8192.0);

  byte b1 = (pll >> 8) & 0x3F;
  if (isMuted) {
    b1 |= 0x80; // Mute-bit
  }
  byte b2 = pll & 0xFF;
  byte b3 = 0x10; 
  byte b4 = 0x10; 
  byte b5 = 0x00;

  Wire.beginTransmission(TEA5767_ADDR);
  Wire.write(b1);
  Wire.write(b2);
  Wire.write(b3);
  Wire.write(b4);
  Wire.write(b5);
  byte error = Wire.endTransmission();

  if (error != 0) {
    Serial.print("I2C-fel: ");
    Serial.println(error);
  }
}

void printStatus() {
  Wire.requestFrom(TEA5767_ADDR, 5);
  if (Wire.available() == 5) {
    byte r1 = Wire.read();
    byte r2 = Wire.read();
    byte r3 = Wire.read();
    byte r4 = Wire.read();
    byte r5 = Wire.read();
    (void)r1; (void)r2; (void)r5;

    bool stereo = (r3 & 0x80) != 0;
    int signalLevel = (r4 >> 4) & 0x0F; // 0..15

    Serial.print("Frekvens: ");
    Serial.print(frequencyMHz, 1);
    Serial.print(" MHz | Signal: ");
    Serial.print(signalLevel);
    Serial.print("/15 | Stereo: ");
    Serial.print(stereo ? "Ja" : "Nej");
    Serial.print(" | Mute: ");
    Serial.println(muted ? "På" : "Av");
  }
}

void setup() {
  Serial.begin(9600);
  Wire.begin();

  pinMode(PIN_CLK, INPUT_PULLUP);
  pinMode(PIN_DT, INPUT_PULLUP);
  pinMode(PIN_SW, INPUT_PULLUP);

  lastClkState = digitalRead(PIN_CLK);

  setFrequency(frequencyMHz, muted);
  delay(100);
  printStatus();
}

void loop() {
  // Vridning -> +-0.1 MHz
  int clkState = digitalRead(PIN_CLK);
  if (clkState != lastClkState && clkState == LOW) {
    if (digitalRead(PIN_DT) != clkState) {
      frequencyMHz += 0.1;
      if (frequencyMHz > 108.0) frequencyMHz = 87.5;
    } else {
      frequencyMHz -= 0.1;
      if (frequencyMHz < 87.5) frequencyMHz = 108.0;
    }
    setFrequency(frequencyMHz, muted);
    delay(60);
    printStatus();
  }
  lastClkState = clkState;

  // Kort knapptryck -> nästa förinställda kanal
  if (digitalRead(PIN_SW) == LOW && (millis() - lastButtonTime > 250)) {
    lastButtonTime = millis();
    currentPreset = (currentPreset + 1) % numPresets;
    frequencyMHz = presets[currentPreset];
    setFrequency(frequencyMHz, muted);
    delay(60);
    Serial.print("Preset ");
    Serial.print(currentPreset + 1);
    Serial.print(" -> ");
    printStatus();
  }
}
