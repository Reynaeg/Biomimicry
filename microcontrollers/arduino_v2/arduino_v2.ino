#define FORCE_SENSOR_PIN A0
#define MOT_PIN 6
#define THRESHOLD 300
#define VIBRATION_DURATION 5000 // x seconds, 1000 = 1
#define MOTOR_STRENGTH 15 // PWM strength (0 = 0%(off), 255 = 100%(same as pin 8))
#define FULL_POWER_DURATION 50 // milliseconds at 100%, to get motor started
#define SEARCH_TIMEOUT 20000 // time waiting for the FSR sensor to be pressed before returning MISS

// sets MOT_PIN(vibrator) as output and connects with pi
void setup() {
  pinMode(MOT_PIN, OUTPUT);
  analogWrite(MOT_PIN, 0);
  Serial.begin(9600);
}

// waits for message from pi to start pollinating
void loop() {
  if (Serial.available()) {
    String command = Serial.readStringUntil('\n');
    if (command == "GO") {
      Serial.println(pollinate());
    }
  }
}

// starts pollinating, returns MISS if time runs out without FSR sensor being pressed
// returns DONE if every function within pollinate() ran 
String pollinate() {
  extendArm();
  unsigned long start = millis();
  while (analogRead(FORCE_SENSOR_PIN) < THRESHOLD) {
    if (millis() - start > SEARCH_TIMEOUT) {
      stopArm();
      retractArm();
      return "MISS";
    }
  }
  stopArm();
  vibrate();
  retractArm();
  return "DONE";
}

void vibrate() {
  analogWrite(MOT_PIN, 255);
  delay(FULL_POWER_DURATION);
  analogWrite(MOT_PIN, MOTOR_STRENGTH);
  delay(VIBRATION_DURATION);
  analogWrite(MOT_PIN, 0);
}

void extendArm() {}
void stopArm() {}
void retractArm() {}
