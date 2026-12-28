// ESP32 (38-pin) joystick and button tester
// Streams one line per reading over USB serial at 115200 baud:
// J,s1_updown,s1_leftright,s2_leftright,s2_updown,mode,boost,arm,s1_click,s2_click,spare

const int AX[4]  = {34, 32, 35, 33};      // s1 up/down, s1 left/right, s2 left/right, s2 up/down
const int BTN[6] = {27, 26, 25, 14, 13, 4}; // mode, boost, arm, s1 click, s2 click, spare

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);               // readings 0 to 4095
  analogSetAttenuation(ADC_11db);         // full 0 to 3.3 V range
  for (int i = 0; i < 6; i++) pinMode(BTN[i], INPUT_PULLUP);
}

void loop() {
  Serial.print("J");
  for (int i = 0; i < 4; i++) { Serial.print(','); Serial.print(analogRead(AX[i])); }
  for (int i = 0; i < 6; i++) { Serial.print(','); Serial.print(!digitalRead(BTN[i])); }  // 1 = pressed
  Serial.println();
  delay(20);                              // about 50 readings per second
}
