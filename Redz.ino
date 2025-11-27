// ===============================
// MULTI LED CONTROLLER (ESP32)
// Advanced Pattern Engine
// ===============================

struct LED {
  int pin;
  int mode; 
  unsigned long interval;
  unsigned long lastToggle;
  bool state;
  int pwmValue;
  int pwmDir;
};

const int LED_COUNT = 10;

// MODE:
// 0 = blink biasa
// 1 = blink cepat
// 2 = pulse PWM naik-turun
// 3 = random blink

LED leds[LED_COUNT] = {
  {23, 0, 400, 0, false, 0, 1},
  {22, 1, 100, 0, false, 0, 1},
  {21, 2, 5,   0, false, 0, 1},
  {19, 3, 120, 0, false, 0, 1},
  {18, 0, 250, 0, false, 0, 1},
  {5,  1, 80,  0, false, 0, 1},
  {4,  2, 4,   0, false, 0, 1},
  {2,  3, 150, 0, false, 0, 1},
  {15, 0, 600, 0, false, 0, 1},
  {13, 2, 3,   0, false, 0, 1}
};

void setup() {
  for (int i = 0; i < LED_COUNT; i++) {
    pinMode(leds[i].pin, OUTPUT);
  }
}

void loop() {
  unsigned long now = millis();

  for (int i = 0; i < LED_COUNT; i++) {
    LED &L = leds[i];

    switch (L.mode) {

      // BLINK NORMAL
      case 0:
        if (now - L.lastToggle >= L.interval) {
          L.lastToggle = now;
          L.state = !L.state;
          digitalWrite(L.pin, L.state);
        }
        break;

      // BLINK CEPAT
      case 1:
        if (now - L.lastToggle >= L.interval) {
          L.lastToggle = now;
          L.state = !L.state;
          digitalWrite(L.pin, L.state);
        }
        break;

      // PULSE (PWM FADE IN–OUT)
      case 2:
        L.pwmValue += L.pwmDir;
        if (L.pwmValue >= 255 || L.pwmValue <= 0) {
          L.pwmDir *= -1;
        }
        ledcAttachPin(L.pin, i);     // channel = index LED
        ledcWrite(i, L.pwmValue);
        delay(L.interval);
        break;

      // RANDOM BLINK
      case 3:
        if (now - L.lastToggle >= L.interval) {
          L.lastToggle = now;
          L.state = random(0, 2);
          digitalWrite(L.pin, L.state);
        }
        break;
    }
  }
}
