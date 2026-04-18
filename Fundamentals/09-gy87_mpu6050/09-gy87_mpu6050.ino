// Ashwin Paudel
// MPU6050 accelerometer, gyroscope, and temperature reader.
// Board: Arduino Uno R4 | Component: GY-87 (MPU6050 only)
// Library: Adafruit MPU6050

#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>

Adafruit_MPU6050 imu;

void setupIMU() {
  if (!imu.begin()) {
    Serial.println("MPU6050 not detected!");
    while (1);
  }
  Serial.println("MPU6050 online.");
  imu.setAccelerometerRange(MPU6050_RANGE_8_G);
  imu.setGyroRange(MPU6050_RANGE_500_DEG);
  imu.setFilterBandwidth(MPU6050_BAND_21_HZ);
  delay(100);
}

void printData() {
  sensors_event_t accel, gyro, temp;
  imu.getEvent(&accel, &gyro, &temp);

  Serial.println("\n--- MPU6050 ---");
  Serial.print("Accel X:"); Serial.print(accel.acceleration.x);
  Serial.print(" Y:");       Serial.print(accel.acceleration.y);
  Serial.print(" Z:");       Serial.print(accel.acceleration.z);
  Serial.println(" m/s²");

  Serial.print("Gyro  X:"); Serial.print(gyro.gyro.x);
  Serial.print(" Y:");       Serial.print(gyro.gyro.y);
  Serial.print(" Z:");       Serial.print(gyro.gyro.z);
  Serial.println(" rad/s");

  Serial.print("Temp:  "); Serial.print(temp.temperature); Serial.println(" °C");
  Serial.println("--- MPU6050 ---");
}

void setup() {
  Serial.begin(9600);
  setupIMU();
}

void loop() {
  printData();
  delay(500);
}
