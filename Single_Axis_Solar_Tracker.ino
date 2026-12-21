/*
  Single-axis solar tracker (Arduino Uno/Nano)
  Hardware:
    - 2 x LDR (light sensors), each with a 10k resistor as a voltage divider
        LDR_EAST  -> A0
        LDR_WEST  -> A1
    - 1 x SG90 / MG90 servo signal -> D9 (power from external 5V, common GND)
  Wiring of each divider: 5V -> LDR -> analog pin -> 10k -> GND
  Mount the two LDRs on opposite edges of the panel, with a divider
  (small opaque plate) between them so each is shaded when the panel
  is not facing the sun.
*/
#include <Servo.h>

const int LDR_EAST = A0;
const int LDR_WEST = A1;
const int SERVO_PIN = 9;

const int TOLERANCE   = 30;    // dead band (ADC counts) to avoid jitter
const int STEP        = 1;     // degrees moved per update
const int MIN_ANGLE   = 10;    // mechanical limits
const int MAX_ANGLE   = 170;
const int NIGHT_LEVEL = 100;   // both LDRs below this = dark
const int UPDATE_MS   = 50;    // loop delay (smaller = faster tracking)

Servo panel;
int angle = 90;                // start facing straight up

int readAvg(int pin) {         // average 8 readings to reduce noise
  long sum = 0;
  for (int i = 0; i < 8; i++) sum += analogRead(pin);
  return sum / 8;
}

void setup() {
  Serial.begin(9600);
  panel.attach(SERVO_PIN);
  panel.write(angle);
  delay(500);
}

void loop() {
  int east = readAvg(LDR_EAST);
  int west = readAvg(LDR_WEST);
  int diff = east - west;

  Serial.print("East: "); Serial.print(east);
  Serial.print("  West: "); Serial.print(west);
  Serial.print("  Angle: "); Serial.println(angle);

  if (east < NIGHT_LEVEL && west < NIGHT_LEVEL) {
    // Night: hold the last position (or set angle = 90 to reset)
  }
  else if (abs(diff) > TOLERANCE) {
    // Swap the signs if the panel turns away from the light
    if (diff > 0) angle -= STEP;   // more light on east side
    else          angle += STEP;   // more light on west side
    angle = constrain(angle, MIN_ANGLE, MAX_ANGLE);
    panel.write(angle);
  }
  delay(UPDATE_MS);
}
