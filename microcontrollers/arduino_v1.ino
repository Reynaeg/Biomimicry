#define FORCE_SENSOR_PIN A0
#define MOT_PIN 6
#define THRESHOLD 300
#define VIBRATION_DURATION 5000 // x seconds, 1000 = 1
#define MOTOR_STRENGTH 15 // PWM strength (0 = 0%(off), 255 = 100%(same as pin 8))
#define KICKSTART_MS 50 // milliseconds at 100%, to get motor started


unsigned long vibrationStartTime = 0;
bool motorActive = false;
bool previouslyPressed = false;

void setup() {
  pinMode(MOT_PIN, OUTPUT);
  analogWrite(MOT_PIN, 0);

  Serial.begin(9600);
}

void loop() {

  // only detect if vib motor is inactive
  if (!motorActive) {

    int analogReading = analogRead(FORCE_SENSOR_PIN);
    Serial.println(analogReading);

    bool currentlyPressed = analogReading > THRESHOLD;

    // threshold reached!
    if (currentlyPressed && !previouslyPressed) {
      motorActive = true;
      vibrationStartTime = millis();

      analogWrite(MOT_PIN, 255);
      delay(KICKSTART_MS);
      analogWrite(MOT_PIN, MOTOR_STRENGTH);
    }

    previouslyPressed = currentlyPressed;
  }

  // duration of vibration motor active state
  if (motorActive) {

    if (millis() - vibrationStartTime >= VIBRATION_DURATION) {

      analogWrite(MOT_PIN, 0);
      motorActive = false;

      // detect again
      previouslyPressed = false;
    }
  }

  delay(100);
}
