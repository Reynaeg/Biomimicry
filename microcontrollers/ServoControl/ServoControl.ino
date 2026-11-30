// this one is a combined version of the arm and gimbal code. I used chatgpt to combine them. 
#include <Servo.h>

Servo servo1; // big arm servo
Servo servo2; // gimbal holding tip
Servo servo3; // gimbal holding servo

const int servo1Pin = 8; 
const int servo2Pin = 6;
const int servo3Pin = 7;

int pos1 = 0;
int pos2 = 90;
int pos3 = 90;

String input;

bool upHeld = false;
bool downHeld = false;
bool wHeld = false;
bool sHeld = false;
bool aHeld = false;
bool dHeld = false;

unsigned long lastMove = 0;

void setup() {
  Serial.begin(9600);

  servo1.attach(servo1Pin);
  servo2.attach(servo2Pin);
  servo3.attach(servo3Pin);

  servo1.write(pos1);
  servo2.write(pos2);
  servo3.write(pos3);
}

void loop() {

  if (Serial.available() > 0) {
    input = Serial.readStringUntil('\n');
    input.trim();

    // BIG SERVO PRESETS

    if (input == "Full turn") {
      pos1 = 180;
      servo1.write(pos1);
    }
    else if (input == "3/4 turn") {
      pos1 = 135;
      servo1.write(pos1);
    }
    else if (input == "Half turn") {
      pos1 = 90;
      servo1.write(pos1);
    }
    else if (input == "1/4 turn") {
      pos1 = 45;
      servo1.write(pos1);
    }
    else if (input == "Reset") {
      pos1 = 0;
      servo1.write(pos1);
    }

    // X AXIS PRESETS

    else if (input == "X axis reset") {
      pos3 = 90;
      servo3.write(pos3);
    }
    else if (input == "X axis full turn 1") {
      pos3 = 180;
      servo3.write(pos3);
    }
    else if (input == "X axis half turn 1") {
      pos3 = 135;
      servo3.write(pos3);
    }
    else if (input == "X axis half turn 2") {
      pos3 = 45;
      servo3.write(pos3);
    }
    else if (input == "X axis full turn 2") {
      pos3 = 0;
      servo3.write(pos3);
    }

    // Y AXIS PRESETS

    else if (input == "Y axis reset") {
      pos2 = 90;
      servo2.write(pos2);
    }
    else if (input == "Y axis full turn 1") {
      pos2 = 180;
      servo2.write(pos2);
    }
    else if (input == "Y axis half turn 1") {
      pos2 = 135;
      servo2.write(pos2);
    }
    else if (input == "Y axis half turn 2") {
      pos2 = 45;
      servo2.write(pos2);
    }
    else if (input == "Y axis full turn 2") {
      pos2 = 0;
      servo2.write(pos2);
    }

    // GIMBAL RESET

    else if (input == "GIMBALReset") {
      pos2 = 90;
      pos3 = 90;
      servo2.write(pos2);
      servo3.write(pos3);
    }

    // BIG SERVO KEYBOARD

    else if (input == "UP1") upHeld = true;
    else if (input == "UP0") upHeld = false;
    else if (input == "DOWN1") downHeld = true;
    else if (input == "DOWN0") downHeld = false;

    // SMALL SERVO KEYBOARD

    else if (input == "w1") wHeld = true;
    else if (input == "w0") wHeld = false;
    else if (input == "s1") sHeld = true;
    else if (input == "s0") sHeld = false;
    else if (input == "a1") aHeld = true;
    else if (input == "a0") aHeld = false;
    else if (input == "d1") dHeld = true;
    else if (input == "d0") dHeld = false;
  }

  // MOVEMENT

  if (millis() - lastMove >= 20) {
    lastMove = millis();

    if (upHeld && pos1 < 180) {
      pos1 += 3;
      if (pos1 > 180) pos1 = 180;
      servo1.write(pos1);
    }

    if (downHeld && pos1 > 0) {
      pos1 -= 3;
      if (pos1 < 0) pos1 = 0;
      servo1.write(pos1);
    }

    if (wHeld && pos2 < 180) {
      pos2 += 5;
      if (pos2 > 180) pos2 = 180;
      servo2.write(pos2);
    }

    if (sHeld && pos2 > 0) {
      pos2 -= 5;
      if (pos2 < 0) pos2 = 0;
      servo2.write(pos2);
    }

    if (aHeld && pos3 < 147) {
      pos3 += 5;
      if (pos3 > 147) pos3 = 147;
      servo3.write(pos3);
    }

    if (dHeld && pos3 > 0) {
      pos3 -= 5;
      if (pos3 < 0) pos3 = 0;
      servo3.write(pos3);
    }
  }
}
