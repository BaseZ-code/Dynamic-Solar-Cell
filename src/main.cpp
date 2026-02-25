#include <Arduino.h>
#include <ESP32Servo.h>

constexpr int Servo_X = 18; // Pin connected to Servo X-axis
constexpr int Servo_Y = 19; // Pin connected to Servo Y-axis
constexpr int LDR_TL = 34; // Pin connected to the LDR 
constexpr int LDR_TR = 35; // Pin connected to the LDR
constexpr int LDR_BL = 32; // Pin connected to the LDR
constexpr int LDR_BR = 33; // Pin connected to the LDR
constexpr int tolerance = 100; // for  

Servo servoX;
Servo servoY;

/*
WORKFLOW
if vT > vB -> move toward vT
differntation: 5 - 10 unit
*/

struct LDRs {
  int vT;
  int vB;
  int hL;
  int hR;
};

LDRs data_sanitization(int Tl, int Tr, int Bl, int Br){
  LDRs data;
  // analog reading LDRs
  const int TopL = analogRead(Tl);
  const int TopR = analogRead(Tr);
  const int ButtomL = analogRead(Bl);
  const int ButtomR = analogRead(Br);

  // averaging each axises
  data.vT = (TopL + TopR) / 2;
  data.vB = (ButtomL + ButtomR) / 2;
  data.hL = (TopL + ButtomL) / 2;
  data.hR = (TopR + ButtomR) / 2;

  return data;
}

// Adjusting servo angles
bool servo_movement_correction(int v1, int v2, Servo& myServo){
  if (abs(v1 - v2) < tolerance){ // Tolerance limitting
    myServo.write(90); // Stop the Servo
    return true; // Right Position

  } else if (v1 > v2){
    myServo.write(125); // Continuous Servo move CCW direction
    delay(100);
    myServo.write(90); // Stop the Servo
    return false;

  } else {
    myServo.write(45); // Continuous Servo move CW direction
    delay(100);
    myServo.write(90); // Stop the Servo
    return false;

  }
}

void setup() {
  Serial.begin(9600);
  pinMode(LDR_TL, INPUT);
  pinMode(LDR_TR, INPUT);
  pinMode(LDR_BL, INPUT);
  pinMode(LDR_BR, INPUT);

  servoX.attach(18);
  servoY.attach(19);
}

void loop() {
  LDRs myData = data_sanitization(LDR_TL, LDR_TR, LDR_BL, LDR_BR);
  Serial.println("    ");
  Serial.print("vertical T: ");
  Serial.println(myData.vT);
  Serial.print("vertical B: ");
  Serial.println(myData.vB);
  Serial.print("horizontal L: ");
  Serial.println(myData.hL);
  Serial.print("horizontal R: ");
  Serial.println(myData.hR);

  if (!servo_movement_correction(myData.vT, myData.vB, servoY)){
    return;
  } else if (!servo_movement_correction(myData.hL, myData.hR, servoX)) {
    return;
  } else {
    // Succesfully Adjusted
    Serial.println("The solar panel succesfully facing the sun");
  }
  delay(50);
  }