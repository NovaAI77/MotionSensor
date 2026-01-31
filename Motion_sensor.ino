#include <Adafruit_NeoPixel.h>

// -------- PIN SETUP --------
#define PIR_PIN    2    // PIR OUT pin
#define LED_PIN    6    // WS2812 data pin

// -------- STRIP CONFIG --------
#define NUM_LEDS       30    // <-- CHANGE THIS to your strip length
#define BRIGHTNESS     120   // 0–255

Adafruit_NeoPixel strip(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

// -------- TIMER / STATE --------
const unsigned long EFFECT_DURATION = 10000UL; // 10 seconds in ms
bool effectActive = false;
unsigned long effectStartTime = 0;

void setup() {
  pinMode(PIR_PIN, INPUT);

  strip.begin();
  strip.setBrightness(BRIGHTNESS);
  stripShowOff(); // all OFF

  // Optional: Serial debug
  Serial.begin(9600);
  Serial.println("motion_sensor: PIR + WS2812 starting...");
  Serial.println("Note: PIR needs 30-60 seconds to warm up.");
}

void loop() {
  int pirState = digitalRead(PIR_PIN);

  if (!effectActive) {
    // Not currently running the 10s effect
    if (pirState == HIGH) {
      Serial.println("Motion detected -> starting LED effect.");
      startEffect();
    }
  } else {
    // Effect is active, check timer
    unsigned long now = millis();
    if (now - effectStartTime >= EFFECT_DURATION) {
      Serial.println("Effect duration over -> turning LEDs off.");
      stopEffect();
    }
  }
}

// ----------------------
// Effect Control
// ----------------------
void startEffect() {
  effectActive = true;
  effectStartTime = millis();
  // Solid red for the full duration
  stripSolidColor(255, 0, 0);  // RED
}

void stopEffect() {
  effectActive = false;
  stripShowOff();
}

// ----------------------
// Strip Helper Functions
// ----------------------
void stripSolidColor(uint8_t r, uint8_t g, uint8_t b) {
  for (uint16_t i = 0; i < NUM_LEDS; i++) {
    strip.setPixelColor(i, strip.Color(r, g, b));
  }
  strip.show();
}

void stripShowOff() {
  stripSolidColor(0, 0, 0); // all OFF
}
