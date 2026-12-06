#include <AccelStepper.h>
#include <Wire.h>

const int pinStep = ;
const int pinDirection = ;

AS5600 as5600;
AccelStepper Testerek(1, pinStep, pinDirection);

void setup() {
  Wire.begin();
  Serial.begin(9600);
  as5600.begin();                      
  Serial.println(as5600.isConnected() ? "AS5600 connected" : "AS5600 NOT found");
  Serial.print("Magnet: ");
  Serial.println(as5600.magnetDetected() ? "detected" : "none");

  testerek.setMaxSpeed(200)
}

void motor_logic() {
  while (Serial.available() > 0) {
  string targetPosition = Serial.readStringUntil('\n');
  x.trim(); 
  }
  Testerek.moveTo(targetPosition);
  Testerek.run();
}

void loop() {
  motor_logic();
  if millis() - lastSensorTime >= 50 {
    lastSensorTime = millis();
    float deg = as5600.readAngle() * AS5600_RAW_TO_DEGREES;
  }
  if millis() - lastSensorTime >= 200 {
    lastSensorTime = millis();
    Serial.print("Angle: ");
    Serial.print(deg, 1);
    Serial.println(" deg");
  }
}