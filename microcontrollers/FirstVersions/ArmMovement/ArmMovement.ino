/* Sweep
 by BARRAGAN <http://barraganstudio.com>
 This example code is in the public domain.

 modified 8 Nov 2013
 by Scott Fitzgerald
 https://www.arduino.cc/en/Tutorial/LibraryExamples/Sweep
*/

#include <Servo.h>

Servo servo1; 
const int servo1Pin = 8;
int pos1 = 0;    // variable to store the servo position for tip servo
char val;  // dynamic input variable init
String input;  // for command inputs 
bool wHeld = false;
bool sHeld = false;
unsigned long lastMove = 0;

void setup() {
  Serial.begin(9600);
  servo1.attach(servo1Pin);  // servo holding tip
  servo1.write(pos1); // reset to default position when starting
}

void loop() {
  if (Serial.available() > 0) {
    input = Serial.readStringUntil('\n'); // normal read only accepts first char because this thing hates me i think
    input.trim(); // remove stupid whitespaces
    Serial.print("Received: ");
    Serial.println(input);
  }

    // Large predefined movements
 
    if (input == "Full turn") { // move tip upwards fully
      pos1 = 180;
      servo1.write(pos1);
      delay(10);
    }

    else if (input == "3/4 turn") {
      pos1 = 135;
      servo1.write(pos1);
      delay(10);
    }

    else if (input == "Half turn") {
      pos1 = 90;
      servo1.write(pos1);
      delay(10);
    }
    else if (input == "1/4 turn") {
      pos1 = 45;
      servo1.write(pos1);
      delay(10);
    }
   else if (input == "Reset") {
      pos1 = 0;
      servo1.write(pos1);
      delay(10);
    }

  // dynamical movement per servo per direction

  else if (input == "w1") wHeld = true;
  else if (input == "w0") wHeld = false;
  else if (input == "s1") sHeld = true;
  else if (input == "s0") sHeld = false;

  if (millis() - lastMove >= 20) {
  lastMove = millis();

  // all dynamic movement in steps of like 5 degrees, but we can speed it up if we want or slow it down. doesnt matter
  if (wHeld && pos1 < 180) {
    pos1 += 3;
    if (pos1 > 180) {pos1 = 180; wHeld = false;}
    servo1.write(pos1);
  }

  if (sHeld && pos1 > 0) {
    pos1 -= 3;
    if (pos1 < 0) {pos1 = 0; sHeld = false;}
    servo1.write(pos1);
  }

  }
  }



