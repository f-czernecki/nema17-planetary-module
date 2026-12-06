#include <Wire.h>

const int SDA_PIN = 21;
const int SCL_PIN = 22;
const uint8_t AS5600_ADDR = 0x36;
const int DIR = 12;
const int STEP = 14;
const int  steps_per_rev = 200;

uint8_t readReg8(uint8_t reg) {
  Wire.beginTransmission(AS5600_ADDR);
  Wire.write(reg);
  Wire.endTransmission(false);
  Wire.requestFrom(AS5600_ADDR, (uint8_t)1);
  return Wire.available() ? Wire.read() : 0;
}
uint16_t readReg12(uint8_t reg) {
  Wire.beginTransmission(AS5600_ADDR);
  Wire.write(reg);
  Wire.endTransmission(false);
  Wire.requestFrom(AS5600_ADDR, (uint8_t)2);
  if (Wire.available() < 2) return 0;
  uint16_t hi = Wire.read();
  uint16_t lo = Wire.read();
  return ((hi << 8) | lo) & 0x0FFF;
}
void setup()
{
  Serial.begin(115200);
  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.beginTransmission(AS5600_ADDR);
  if (Wire.endTransmission() != 0) {
    Serial.println("AS5600 not found at 0x36. Check VCC, GND, SDA and SCL.");
    while (true) delay(1000);
  }
  pinMode(STEP, OUTPUT);
  pinMode(DIR, OUTPUT);
}
void loop()
{

  uint8_t status = readReg8(0x0B);
  bool md = status & 0x20;   // magnet detected
  bool ml = status & 0x10;   // magnet too weak
  bool mh = status & 0x08;   // magnet too strong
  uint16_t raw = readReg12(0x0C);
  float deg = raw * 360.0f / 4096.0f;
  Serial.printf("Angle: %6.2f deg  raw=%4u  magnet:%s%s%s\n", deg, raw,
                md ? " detected" : " NOT detected", ml ? " too weak" : "", mh ? " too strong" : "");
  delay(200);
  digitalWrite(DIR, HIGH);
  Serial.println("Spinning Clockwise...");
  
  for(int i = 0; i<steps_per_rev; i++)
  {
    digitalWrite(STEP, HIGH);
    delayMicroseconds(2000);
    digitalWrite(STEP, LOW);
    delayMicroseconds(2000);
  }
  delay(1000); 
  
  digitalWrite(DIR, LOW);
  Serial.println("Spinning Anti-Clockwise...");

  for(int i = 0; i<steps_per_rev; i++)
  {
    digitalWrite(STEP, HIGH);
    delayMicroseconds(1000);
    digitalWrite(STEP, LOW);
    delayMicroseconds(1000);
  }
  delay(1000);
}