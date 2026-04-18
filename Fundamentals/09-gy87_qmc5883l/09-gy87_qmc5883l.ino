// Ashwin Paudel
// QMC5883L magnetometer reader (via GY-87 I2C bypass).
// Board: Arduino Uno R4 | Component: GY-87 (QMC5883L only)
// Libraries: Adafruit MPU6050, QMC5883LCompass

#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>
#include <QMC5883LCompass.h>

Adafruit_MPU6050 imu;
QMC5883LCompass  mag;

void setupIMU() {
  if (!imu.begin()) {
    Serial.println("MPU6050 not found!");
    while (1);
  }
  imu.setAccelerometerRange(MPU6050_RANGE_8_G);
  imu.setGyroRange(MPU6050_RANGE_500_DEG);
  imu.setFilterBandwidth(MPU6050_BAND_21_HZ);
  delay(100);
}

void setupMag() {
  mag.init();
  // Replace with values from the calibration sketch
  mag.setCalibrationOffsets(-549.00, -66.00, 160.00);
  mag.setCalibrationScales(0.97, 1.02, 1.02);
}

void printMag() {
  mag.read();
  int x = mag.getX(), y = mag.getY(), z = mag.getZ();
  int az = mag.getAzimuth();
  char dir[3];
  mag.getDirection(dir, az);

  Serial.println("\n--- QMC5883L ---");
  Serial.print("X:");  Serial.print(x);
  Serial.print(" Y:"); Serial.print(y);
  Serial.print(" Z:"); Serial.print(z);
  Serial.print(" Azimuth:"); Serial.print(az);
  Serial.print(" Dir:"); Serial.print(dir[0]); Serial.print(dir[1]); Serial.println(dir[2]);
  Serial.println("--- QMC5883L ---");
}

void setup() {
  Serial.begin(9600);
  setupIMU();
  imu.setI2CBypass(true);
  setupMag();
}

void loop() {
  printMag();
  delay(500);
}
