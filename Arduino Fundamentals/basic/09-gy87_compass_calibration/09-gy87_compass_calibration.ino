// Ashwin Paudel
// Calibration tool for the QMC5883L compass inside the GY-87.
// Rotate the sensor in all directions when prompted, then copy
// the printed setCalibration lines into your main sketch.
// Board: Arduino Uno R4 | Component: GY-87
// Libraries: Adafruit MPU6050, QMC5883LCompass

#include <Adafruit_MPU6050.h>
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

void setup() {
  Serial.begin(9600);
  setupIMU();
  imu.setI2CBypass(true);
  mag.init();

  Serial.println("QMC5883L Calibration Utility");
  Serial.println("Move the sensor in all directions when calibration starts.");
  Serial.println("Starting in 5 seconds...");
  delay(5000);

  Serial.println("CALIBRATING — keep moving!");
  mag.calibrate();

  Serial.println("\nDone! Paste these lines into your project:");
  Serial.print("compass.setCalibrationOffsets(");
  Serial.print(mag.getCalibrationOffset(0)); Serial.print(", ");
  Serial.print(mag.getCalibrationOffset(1)); Serial.print(", ");
  Serial.print(mag.getCalibrationOffset(2)); Serial.println(");");

  Serial.print("compass.setCalibrationScales(");
  Serial.print(mag.getCalibrationScale(0)); Serial.print(", ");
  Serial.print(mag.getCalibrationScale(1)); Serial.print(", ");
  Serial.print(mag.getCalibrationScale(2)); Serial.println(");");
}

void loop() {
  delay(1000);
}
