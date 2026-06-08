// LEDs
int LEDS[7] = {13, 12, 11, 10, 9, 8, 7};
int LED2 = 10;            // target LED
// Potentiometer
int POT = A0;
int speed = 0;
// Button
int BUTTON = 2;
// Buzzer
int BUZZER = 4;

int melody[] = {523, 659, 784, 1047};
int noteDurations[] = {200, 200, 200, 400};

int currentLED = 0;
unsigned long lastLED = 0;

void checkPOT() {
  int val = analogRead(POT);
  speed = map(val, 0, 1023, 100, 1000);
  if (speed <=300){
    Serial.println("EASY MODE");
  }
  if (speed >=600){
    Serial.println("HARD MODE");
  }
  else{
    Serial.println("NORMAL MODE");
  }
}

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < 7; i++) {
    pinMode(LEDS[i], OUTPUT);
  }
  pinMode(BUTTON, INPUT_PULLUP);
  pinMode(BUZZER, OUTPUT);  // FIX 2: added missing buzzer setup
}

void loop() {
  checkPOT();

  // Chase the LEDs
  if (millis() - lastLED >= speed) {
    digitalWrite(LEDS[currentLED], LOW);
    currentLED = (currentLED + 1) % 7;
    digitalWrite(LEDS[currentLED], HIGH);
    lastLED = millis();
  }

  // Check button
  if (digitalRead(BUTTON) == HIGH) {
    if (digitalRead(LED2) == HIGH) {
      Serial.println("YOU WIN");
        // blink all LEDs and play tune at the same time
  for (int i = 0; i < 4; i++) {
    // turn all LEDs on
    for (int j = 0; j < 7; j++) {
      digitalWrite(LEDS[j], HIGH);  // FIX 1: use LEDS[j] not j
    }
    tone(BUZZER, melody[i], noteDurations[i]); // play note
    delay(noteDurations[i]);                    // wait for note

    // turn all LEDs off
    for (int j = 0; j < 7; j++) {
      digitalWrite(LEDS[j], LOW);   // FIX 1: use LEDS[j] not j
    }
    delay(50); // small gap between notes
  }
  noTone(BUZZER);
}
 else {
      Serial.println("YOU LOSE");
      tone(BUZZER, 200, 500);
      delay(500);
      noTone(BUZZER);
    }
    while(true);                          
  }
}
