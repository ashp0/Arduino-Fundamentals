// Ashwin Paudel
// Full GY-87 IMU demo: reads MPU6050 (accel/gyro), QMC5883L (compass),
// and BMP180 (barometer/temperature) and prints everything to Serial.
// Board: Arduino Uno R4 | Component: GY-87 IMU Module
// Libraries: Adafruit MPU6050, QMC5883LCompass, Adafruit BMP085

#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>
#include <Adafruit_BMP085.h>
#include <QMC5883LCompass.h>

Adafruit_MPU6050 imu;
Adafruit_BMP085 baro;
QMC5883LCompass mag;

// ---- MPU6050 ----
void setupIMU() {
  if (!imu.begin()) {
    Serial.println("MPU6050 not found!");
    while (1);
  }
  Serial.println("MPU6050 ready.");
  imu.setAccelerometerRange(MPU6050_RANGE_8_G);
  imu.setGyroRange(MPU6050_RANGE_500_DEG);
  imu.setFilterBandwidth(MPU6050_BAND_21_HZ);
  delay(100);
}

void printIMU() {
  sensors_event_t accel, gyro, temp;
  imu.getEvent(&accel, &gyro, &temp);

  Serial.println("\n--- MPU6050 ---");
  Serial.print("Accel  X:"); Serial.print(accel.acceleration.x);
  Serial.print(" Y:");        Serial.print(accel.acceleration.y);
  Serial.print(" Z:");        Serial.print(accel.acceleration.z);
  Serial.println(" m/s²");

  Serial.print("Gyro   X:"); Serial.print(gyro.gyro.x);
  Serial.print(" Y:");        Serial.print(gyro.gyro.y);
  Serial.print(" Z:");        Serial.print(gyro.gyro.z);
  Serial.println(" rad/s");

  Serial.print("Temp:  "); Serial.print(temp.temperature); Serial.println(" °C");
  Serial.println("--- MPU6050 ---");
}

// ---- QMC5883L ----
void setupMag() {
  mag.init();
  // Update these with your own calibration run
  mag.setCalibrationOffsets(-458.00, -310.00, -362.00);
  mag.setCalibrationScales(0.79, 0.79, 2.19);
}

void printMag() {
  mag.read();
  int x = mag.getX(), y = mag.getY(), z = mag.getZ();
  int az = mag.getAzimuth();
  char dir[3];
  mag.getDirection(dir, az);

  Serial.println("\n--- QMC5883L ---");
  Serial.print("X:"); Serial.print(x);
  Serial.print(" Y:"); Serial.print(y);
  Serial.print(" Z:"); Serial.print(z);
  Serial.print(" Az:"); Serial.print(az);
  Serial.print(" Dir:"); Serial.print(dir[0]); Serial.print(dir[1]); Serial.println(dir[2]);
  Serial.println("--- QMC5883L ---");
}

// ---- BMP180 ----
void setupBaro() {
  if (!baro.begin()) {
    Serial.println("BMP180 not found!");
    while (1);
  }
  Serial.println("BMP180 ready.");
}

void printBaro() {
  Serial.println("\n--- BMP180 ---");
  Serial.print("Temp:     "); Serial.print(baro.readTemperature()); Serial.println(" °C");
  Serial.print("Pressure: "); Serial.print(baro.readPressure());    Serial.println(" Pa");
  Serial.print("Altitude: "); Serial.print(baro.readAltitude());    Serial.println(" m");
  Serial.print("Sea Lvl:  "); Serial.print(baro.readSealevelPressure()); Serial.println(" Pa");
  Serial.println("--- BMP180 ---");
}

void setup() {
  Serial.begin(9600);
  setupIMU();
  imu.setI2CBypass(true); // let QMC5883L talk directly on I2C bus
  setupMag();
  setupBaro();
}

void loop() {
  printIMU();
  printMag();
  printBaro();
  delay(500);
}
