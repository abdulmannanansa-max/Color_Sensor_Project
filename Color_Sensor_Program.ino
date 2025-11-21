#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define S0 D3
#define S1 D4
#define S2 D5
#define S3 D6
#define sensorOut D7

LiquidCrystal_I2C lcd(0x27, 16, 2);

int red = 0, green = 0, blue = 0;
String color = "";

void setup() {
  Serial.begin(9600);  // Start serial monitor
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Color Detector");

  pinMode(S0, OUTPUT);
  pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT);
  pinMode(S3, OUTPUT);
  pinMode(sensorOut, INPUT);

  // Set frequency scaling to 20%
  digitalWrite(S0, HIGH);
  digitalWrite(S1, LOW);

  delay(2000);
  lcd.clear();

  Serial.println("TCS3200 Color Sensor Calibration Mode");
  Serial.println("-------------------------------------");
  Serial.println("Place a color in front of the sensor and observe RGB values");
  Serial.println("Use these values to adjust thresholds in the code.\n");
}

void loop() {
  // ----- Read RED -----
  digitalWrite(S2, LOW);
  digitalWrite(S3, LOW);
  red = pulseIn(sensorOut, LOW);

  // ----- Read GREEN -----
  digitalWrite(S2, HIGH);
  digitalWrite(S3, HIGH);
  green = pulseIn(sensorOut, LOW);

  // ----- Read BLUE -----
  digitalWrite(S2, LOW);
  digitalWrite(S3, HIGH);
  blue = pulseIn(sensorOut, LOW);

  // ----- Display raw readings on Serial -----
  Serial.print("R: ");
  Serial.print(red);
  Serial.print("\tG: ");
  Serial.print(green);
  Serial.print("\tB: ");
  Serial.println(blue);

  // ----- Simple threshold check (for testing) -----
  if (red < 40 && red > 29 && green > 69 && green < 85 && blue > 10 && blue < 25) {
    color = "RED";
  }
  else if (red < 100 && red > 65 && green > 50 && green < 76 && blue > 10 && blue < 25) {
    color = "BLUE";
  }
  else if (red < 65 && red > 55 && green > 40 && green < 55 && blue > 10 && blue < 25) {
    color = "GREEN";
  }
  else if (red < 40 && red > 20 && green > 60 && green < 75 && blue > 10 && blue < 25) {
    color = "PINK";
  }
  else if (red < 30 && red > 15 && green > 25 && green < 45 && blue > 7 && blue < 20) {
    color = "YELLOW";
  }
  else if (red < 35 && red > 20 && green > 50 && green < 70 && blue > 10 && blue < 25) {
    color = "ORANGE";
  }
  else if (red < 60 && red > 50 && green > 75 && green < 90 && blue > 15 && blue < 30) {
    color = "BROWN";
  }
  else if (red < 55 && red > 40 && green > 40 && green < 60 && blue > 10 && blue < 25) {
    color = "GREY";
  }
  else if (red < 30 && red > 15 && green > 15 && green < 30 && blue > 4 && blue < 15) {
    color = "WHITE";
  }
  else {
    color = "Processing...";
  }

  // ----- Display on LCD -----
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("R:");
  lcd.print(red);
  lcd.print(" G:");
  lcd.print(green);
  lcd.print(" B:");
  lcd.print(blue);
  lcd.setCursor(0, 1);
  lcd.print("Color: ");
  lcd.print(color);

  delay(800);
}
