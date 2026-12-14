const int pinCLK = 2;
const int pinDT  = 3;
const int pinSW  = 4;

int lastCLK;
float frequency = 99.4; 

unsigned long lastButtonTime = 0;
const unsigned long debounceDelay = 200; // ms

void setup() {
  Serial.begin(9600);

  pinMode(pinCLK, INPUT_PULLUP);
  pinMode(pinDT, INPUT_PULLUP);
  pinMode(pinSW, INPUT_PULLUP);

  lastCLK = digitalRead(pinCLK);

  Serial.println("=== KY-040 Test startad ===");
  Serial.println("Vrid ratten for att andra frekvens, tryck in knappen for att testa SW.");
  printFreq();
}

void loop() {
  int currentCLK = digitalRead(pinCLK);

  if (currentCLK != lastCLK) {
    delayMicroseconds(500);
    currentCLK = digitalRead(pinCLK);

    if (currentCLK != lastCLK) {
      if (digitalRead(pinDT) != currentCLK) {
        frequency += 0.1;
        if (frequency > 108.0) frequency = 87.5;
        Serial.print("Medurs (+0.1 MHz) -> ");
      } else {
        frequency -= 0.1;
        if (frequency < 87.5) frequency = 108.0;
        Serial.print("Moturs (-0.1 MHz) -> ");
      }
      printFreq();
    }
    lastCLK = currentCLK;
  }

  if (digitalRead(pinSW) == LOW) {
    unsigned long now = millis();
    if (now - lastButtonTime > debounceDelay) {
      lastButtonTime = now;
      Serial.print("Knapp tryckt (SW)! Aktuell frekvens: ");
      Serial.print(frequency, 1);
      Serial.println(" MHz");
    }
  }
}

void printFreq() {
  Serial.print("Frekvens: ");
  Serial.print(frequency, 1);
  Serial.println(" MHz");
}
