# Motion Sensor

Arduino Nano project using a PIR motion sensor to trigger a WS2812 (NeoPixel) LED strip.

**Behavior:**

- When motion is detected by the PIR sensor:
  - The WS2812 strip turns solid red.
  - It stays on for 10 seconds.
  - After 10 seconds, the strip turns off.
- System then waits for the next motion event.

No buttons; just PIR + LEDs.

---

## Hardware

- Arduino Nano (ATmega328p)
- PIR sensor (HC-SR501 or similar)
- WS2812 / NeoPixel LED strip
- External 5V power supply (recommended for the strip)
- Wires / breadboard
- Optional:
  - 330Ω resistor in series with the NeoPixel data line
  - 1000µF capacitor across +5V and GND near the strip

---

## Pin Connections

### Arduino Nano → PIR (HC-SR501)

- Nano 5V → PIR VCC
- Nano GND → PIR GND
- Nano D2 → PIR OUT

### Arduino Nano → WS2812 LED Strip

- Nano D6 → (optional 330Ω resistor) → LED strip DIN
- External 5V + → LED strip +5V
- External GND → LED strip GND
- **IMPORTANT:** Connect external GND to Nano GND as well.

**All grounds must be common**:
- Nano GND
- PIR GND
- LED strip GND
- External power GND

---

## Sketch

The main logic is in `motion_sensor.ino`:

- Reads PIR on `PIR_PIN` (default: D2).
- When PIR goes HIGH and the effect is not already active:
  - Calls `startEffect()` and records the time.
- In `loop()`, if the effect is active, it checks if 10 seconds have passed:
  - If yes, calls `stopEffect()` and turns the strip off.

You can customize:

- `NUM_LEDS` to match your strip length.
- `BRIGHTNESS` (0–255).
- The color in `startEffect()`:
  - `stripSolidColor(255, 0, 0);` for red.
  - `stripSolidColor(0, 255, 0);` for green.
  - `stripSolidColor(0, 0, 255);` for blue.
  - `stripSolidColor(255, 255, 255);` for white.

---

## Setup Notes

1. Install the **Adafruit NeoPixel** library via Arduino Library Manager.
2. Select **Arduino Nano** in the Arduino IDE.
3. Connect the Nano via USB.
4. Upload `motion_sensor.ino`.
5. Power up the external 5V supply for the strip.
6. Wait 30–60 seconds for the PIR to warm up. It may behave erratically during warm-up.

---

## Troubleshooting

- **No LEDs at all:**
  - Check that `LED_PIN` matches your actual data pin (default: D6).
  - Confirm `NUM_LEDS` ≥ actual number of LEDs.
  - Make sure the LED strip DIN is on the correct side (direction arrows).

- **LEDs random / flickering:**
  - Most likely a **ground problem**. Ensure all grounds are tied together.
  - Check external 5V supply is stable.

- **PIR doesn’t seem to trigger:**
  - Check PIR wiring: 5V, GND, OUT to D2.
  - Give it at least 30–60 seconds after power on.
  - Adjust the sensitivity/time knobs on the PIR module if necessary.

---

## Customization Ideas

- Change color based on time of day or number of triggers.
- Add a button to manually reset or latch the LEDs on.
- Turn this into a “goal light” for a hockey-themed project.
- Add a DFPlayer Mini to play a sound when motion is detected.
