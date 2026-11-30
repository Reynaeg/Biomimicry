/* Sweep
 by BARRAGAN <http://barraganstudio.com>
 This example code is in the public domain.

 modified 8 Nov 2013
 by Scott Fitzgerald
 https://www.arduino.cc/en/Tutorial/LibraryExamples/Sweep
*/

#include <Servo.h>

Servo servo1; 
Servo servo2;
const int servo1Pin = 6; 
const int servo2Pin = 7;
int pos1 = 90;    // variable to store the servo position for tip servo
int pos2 = 90;    // variable to store servo position from body servo
char val;  // dynamic input variable init
String input;  // for command inputs 
bool wHeld = false;
bool sHeld = false;
bool aHeld = false;
bool dHeld = false;
unsigned long lastMove = 0;

void setup() {
  Serial.begin(9600);
  servo1.attach(servo1Pin);  // servo holding tip, attached to pin6
  servo2.attach(servo2Pin); // servo holding servo, attached to pin7
  servo1.write(pos1); // reset to default position when starting
  servo2.write(pos2);
}

void loop() {
  if (Serial.available() > 0) {
    input = Serial.readStringUntil('\n'); // normal read only accepts first char because this thing hates me i think
    input.trim(); // remove stupid whitespaces
    Serial.print("Received: ");
    Serial.println(input);
  }

    // Large predefined movements
    else if (input == "X axis reset") {
      pos2 = 90;
      servo2.write(pos2);
      delay(10);
    }

    else if (input == "X axis full turn 1") { // this may actually be right yk and not left, itll need to be attached to the bar for us to know lol
      pos2 = 180;  // bug at 147 atm
      servo2.write(pos2);
      delay(10);
    }
    
    else if (input == "X axis half turn 1") {
      pos2 = 135;
      servo2.write(pos2);
      delay(10);
    }

    else if (input == "X axis half turn 2") {
      pos2 = 45;
      servo2.write(pos2);
      delay(10);
    }

    else if (input == "X axis full turn 2") {
      pos2 = 0;
      servo2.write(pos2);
      delay(10);
    }

    // TIP ONLY CONTROLS
  
     else if (input == "Y axis reset") {
      pos2 = 90;
      servo2.write(pos2);
      delay(10);
    }

    else if (input == "Y axis full turn 1") { // move tip upwards fully
      pos1 = 180;
      servo1.write(pos1);
      delay(10);
    }

       else if (input == "Y axis half turn 1") {
      pos1 = 135;
      servo1.write(pos1);
      delay(10);
    }

    else if (input == "Y axis half turn 2") {
      pos1 = 45;
      servo1.write(pos1);
      delay(10);
    }
   else if (input == "Y axis full turn 1") {
      pos1 = 0;
      servo1.write(pos1);
      delay(10);
    }
      // DEFAULT POSITION
    else if (input == "Reset") { // reset to default position (0,0)
      pos1 = 90;
      pos2 = 90;
      servo1.write(pos1);
      servo2.write(pos2);
      delay(10);
    
  }

  // dynamical movement per servo per direction

  else if (input == "w1") wHeld = true;
  else if (input == "w0") wHeld = false;
  else if (input == "s1") sHeld = true;
  else if (input == "s0") sHeld = false;
  else if (input == "a1") aHeld = true;
  else if (input == "a0") aHeld = false;
  else if (input == "d1") dHeld = true;
  else if (input == "d0") dHeld = false;

  if (millis() - lastMove >= 20) {
  lastMove = millis();

  // all dynamic movement in steps of like 5 degrees, but we can speed it up if we want or slow it down. doesnt matter
  if (wHeld && pos1 < 180) {
    pos1 += 5;
    if (pos1 > 180) {pos1 = 180; wHeld = false;}
    servo1.write(pos1);
  }

  if (sHeld && pos1 > 0) {
    pos1 -= 5;
    if (pos1 < 0) {pos1 = 0; sHeld = false;}
    servo1.write(pos1);
  }

  if (aHeld && pos2 < 147) { // bug at 147, change back to 180 later
    pos2 += 5;
    if (pos2 > 147) {pos2 = 147; aHeld = false;}
    servo2.write(pos2);
  }

  if (dHeld && pos2 > 0) {
    pos2 -= 5;
    if (pos2 < 0) {pos2 = 0; dHeld = false;}
    servo2.write(pos2);
  }
  }
  }
  // else if (input.length() == 1) {
  //   val = input[0];
  //   Serial.print("Received: ");
  //   Serial.println(val);

  //   // tip movement
  //   if (val == 'w' && pos1 < 180) {
  //     pos1 += 15;
  //     if (pos1 > 180) pos1 = 180;
  //     servo1.write(pos1);
  //     Serial.print("Current pos1 position: ");
  //     Serial.println(pos1);
  //     delay(1);
  //   }
  //   if (val == 's'&& pos1 > 0) {
  //     pos1 -= 15; 
  //     if (pos1 < 0) pos1 = 0;
  //     servo1.write(pos1);
  //     Serial.print("Current pos1 position: ");
  //     Serial.println(pos1);
  //     delay(1);
  //   }
  //   // body movement
  //   if (val == 'a'&& pos2 < 180) {
  //     pos2 += 15; 
  //     if (pos2 > 180) pos2 = 180;
  //     servo2.write(pos2);
  //     Serial.print("Current pos2 position: ");
  //     Serial.println(pos2);
  //     delay(1);
  //   }
  //   if (val == 'd'&& pos2 > 0) {
  //     pos2 -= 15; 
  //     if (pos2 < 0) pos2 = 0;
  //     servo2.write(pos2);
  //     Serial.print("Current pos2 position: ");
  //     Serial.println(pos2);
  //     delay(1);
  //   }



