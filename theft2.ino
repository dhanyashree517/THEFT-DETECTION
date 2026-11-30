#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD address: commonly 0x27 or 0x3F
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Ultrasonic sensor
const int trigPin = 9;
const int echoPin = 10;

// Buzzer and LED
const int buzzerPin = 8;
const int ledPin = 7;

const int alertDistance = 20;

long duration;
int distance;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(buzzerPin, OUTPUT);
  pinMode(ledPin, OUTPUT);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("THEFT DETECTOR");

  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  delay(2000);

  lcd.clear();
}

void loop() {
  // Ultrasonic pulse
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  // Measure echo
  duration = pulseIn(echoPin, HIGH, 30000);

  distance = duration * 0.034 / 2;

  lcd.setCursor(0, 0);
  lcd.print("Distance:");
  lcd.print(distance);
  lcd.print("cm");

  if (distance > 0 && distance < alertDistance) {
    digitalWrite(ledPin,HIGH);
    digitalWrite(buzzerPin,HIGH);

    lcd.setCursor(0, 1);
    lcd.print("THEFT ALERT!");
  }
  else {
    digitalWrite(ledPin, LOW);
    digitalWrite(buzzerPin, LOW);

    lcd.setCursor(0, 1);
    lcd.print("SYSTEM SECURE");
  }

  delay(200);
}
