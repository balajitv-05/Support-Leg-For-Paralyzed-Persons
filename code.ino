#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <ESP32Servo.h> 
#include <LiquidCrystal_I2C.h>
#include <math.h>

// Initialize MPU6050
Adafruit_MPU6050 mpu;

// Initialize Servo
Servo myServo;
const int servoPin = 2;  // GPIO2 on ESP32

// Initialize LCD - I2C address 0x27, 16 columns x 2 rows
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(115200);

  // Start LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("MPU6050 Servo");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  delay(2000);
  lcd.clear();

  // Start MPU6050
  if (!mpu.begin()) {
    lcd.print("MPU Init Failed");
    while (1) {
      Serial.println("MPU6050 not connected!");
      delay(1000);
    }
  }

  // Setup servo
  myServo.attach(servoPin);

  // Set up accelerometer range
  mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
  mpu.setFilterBandwidth(MPU6050_BAND_5_HZ);
}

void loop() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  // Compute angle using accelX
  float angleRad = -atan2(a.acceleration.x, sqrt(pow(a.acceleration.y, 2) + pow(a.acceleration.z, 2)));
  float angleDeg = angleRad * 180.0 / PI;

  // Map angle from [-90, 90] to [0, 180]
  int servoAngle = constrain((int)(angleDeg + 90), 0, 180);
  myServo.write(servoAngle);

  // Display on LCD
  lcd.setCursor(0, 0);
  lcd.print("Angle: ");
  lcd.print(angleDeg, 1);
  lcd.print((char)223); // degree symbol

  lcd.setCursor(0, 1);
  lcd.print("Servo: ");
  lcd.print(servoAngle);
  lcd.print((char)223); // degree symbol
  lcd.print("       ");  // clear remaining chars

  delay(50);
}
