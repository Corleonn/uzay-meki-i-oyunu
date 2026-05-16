#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

Adafruit_MPU6050 mpu;

float roll = 0, pitch = 0, yaw = 0;
unsigned long lastTime = 0;
const float alpha = 0.96;

void setup() {
  Serial.begin(115200);
  while (!Serial) delay(10);

  if (!mpu.begin()) {
    while (1) delay(10);
  }

  mpu.setAccelerometerRange(MPU6050_RANGE_2_G);
  mpu.setGyroRange(MPU6050_RANGE_250_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
  lastTime = millis();
  delay(100);
}

void loop() {
  sensors_event_t accel, gyro, temp;
  mpu.getEvent(&accel, &gyro, &temp);

  unsigned long now = millis();
  float dt = (now - lastTime) / 1000.0;
  lastTime = now;

  float ax = accel.acceleration.x;
  float ay = accel.acceleration.y;
  float az = accel.acceleration.z;

  float accelRoll = atan2(ay, az) * 180.0 / PI;
  float accelPitch = atan2(-ax, sqrt(ay * ay + az * az)) * 180.0 / PI;

  float gyroRollRate = gyro.gyro.x * 180.0 / PI;
  float gyroPitchRate = gyro.gyro.y * 180.0 / PI;
  float gyroYawRate = gyro.gyro.z * 180.0 / PI;

  // Complementary filter
  roll = alpha * (roll + gyroRollRate * dt) + (1.0 - alpha) * accelRoll;
  pitch = alpha * (pitch + gyroPitchRate * dt) + (1.0 - alpha) * accelPitch;
  yaw += gyroYawRate * dt;

  // CSV: roll,pitch,yaw
  Serial.print(roll, 2);
  Serial.print(",");
  Serial.print(pitch, 2);
  Serial.print(",");
  Serial.println(yaw, 2);

  delay(20); // 50Hz
}