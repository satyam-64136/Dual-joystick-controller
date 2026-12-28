// ESP32 (38-pin) joystick and button tester
// Streams one line per reading over USB serial at 115200 baud:
// J,s1_updown,s1_leftright,s2_leftright,s2_updown,mode,boost,arm,s1_click,s2_click,spare
// Stick 1 is the physical left stick, stick 2 is the right stick.

const int AX[4]  = {35, 33, 34, 32};        // left up/down, left left/right, right left/right, right up/down
const int BTN[6] = {27, 26, 25, 13, 14, 4}; // mode, boost, arm, left click, right click, spare

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);               // readings 0 to 4095
  analogSetAttenuation(ADC_11db);         // full 0 to 3.3 V range
  for (int i = 0; i < 6; i++) pinMode(BTN[i], INPUT_PULLUP);
}

void loop() {
  Serial.print("J");
  for (int i = 0; i < 4; i++) {
    int v = analogRead(AX[i]);
    if (i == 0 || i == 3) v = 4095 - v;   // invert up/down on both sticks
    Serial.print(','); Serial.print(v);
  }
  for (int i = 0; i < 6; i++) { Serial.print(','); Serial.print(!digitalRead(BTN[i])); }  // 1 = pressed
  Serial.println();
  delay(20);                              // about 50 readings per second
}