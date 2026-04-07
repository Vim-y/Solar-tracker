#include <Servo.h>

Servo servoX;  // Horizontal servo
Servo servoY;  // Vertical servo

// LDR pins
int LDR_Top = A0;
int LDR_Bottom = A1;
int LDR_Left = A2;
int LDR_Right = A3;

// Servo positions
int posX = 90;
int posY = 90;

void setup() {
  Serial.begin(9600);

  servoX.attach(9);
  servoY.attach(10);

  servoX.write(posX);
  servoY.write(posY);
}

void loop() {

  int topValue = analogRead(LDR_Top);
  int bottomValue = analogRead(LDR_Bottom);
  int leftValue = analogRead(LDR_Left);
  int rightValue = analogRead(LDR_Right);

  // Differences
  int diffVertical = topValue - bottomValue;
  int diffHorizontal = leftValue - rightValue;

  // Lower threshold because values are small
  int threshold = 5;

  // Move vertically
  if (abs(diffVertical) > threshold) {
    if (diffVertical < 0) posY++;  // Move down
    else posY--;                  // Move up
  }

  // Move horizontally
  if (abs(diffHorizontal) > threshold) {
    if (diffHorizontal < 0) posX++;  // Move right
    else posX--;                     // Move left
  }

  // Limit servo angle
  posX = constrain(posX, 30, 150);
  posY = constrain(posY, 30, 150);

  servoX.write(posX);
  servoY.write(posY);

  // Serial debugging
  Serial.print("T:"); Serial.print(topValue);
  Serial.print(" B:"); Serial.print(bottomValue);
  Serial.print(" L:"); Serial.print(leftValue);
  Serial.print(" R:"); Serial.println(rightValue);

  delay(10);
}
