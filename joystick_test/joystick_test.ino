// ESP32 (38-pin) joystick and button tester
// Streams one line per reading over USB serial at 115200 baud:
// J,s1_updown,s1_leftright,s2_leftright,s2_updown,mode,boost,arm,s1_click,s2_click,spare

const int AX[4]  = {33, 35, 32, 34};        // left stick up/down, left/right, right stick left/right, up/down
const int BTN[6] = {27, 26, 25, 13, 14, 4}; // mode, boost, arm, left stick click, right stick click, spare

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);               // readings 0 to 4095
  analogSetAttenuation(ADC_11db);         // full 0 to 3.3 V range
  for (int i = 0; i < 6; i++) pinMode(BTN[i], INPUT_PULLUP);
}

void loop() {
  Serial.print("J");
  for (int i = 0; i < 4; i++) { Serial.print(','); Serial.print(4095 - analogRead(AX[i])); }
  for (int i = 0; i < 6; i++) { Serial.print(','); Serial.print(!digitalRead(BTN[i])); }  // 1 = pressed
  Serial.println();
  delay(20);                              // about 50 readings per second
}
