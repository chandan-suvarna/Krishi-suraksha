#include <SoftwareSerial.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// GPS setup
SoftwareSerial gpsSerial(11, 12); // RX, TX pins for GPS

// LCD setup
LiquidCrystal_I2C lcd(0x27, 16, 2); // Adjust address if necessary

// Motor pins
#define IN1 3
#define IN2 4
#define IN3 5
#define IN4 6

// Ultrasonic Sensor 1
#define TRIG1 7
#define ECHO1 8

// Ultrasonic Sensor 2
#define TRIG2 9
#define ECHO2 10

// Buzzer pin
#define BUZZER 13

// Threshold distance in cm
const int threshold = 10;

void setup() {
  Serial.begin(9600);
  gpsSerial.begin(9600);

  lcd.begin(16, 2);
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Initializing...");
  delay(2000);
  lcd.clear();

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(TRIG1, OUTPUT);
  pinMode(ECHO1, INPUT);
  pinMode(TRIG2, OUTPUT);
  pinMode(ECHO2, INPUT);

  pinMode(BUZZER, OUTPUT);
  digitalWrite(BUZZER, LOW);
}

void loop() {
  int distance1 = getDistance(TRIG1, ECHO1);
  delay(50);

  int distance2 = getDistance(TRIG2, ECHO2);
  delay(50);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("S1: ");
  lcd.print(distance1);
  lcd.print(" cm");
  lcd.setCursor(0, 1);
  lcd.print("S2: ");
  lcd.print(distance2);
  lcd.print(" cm");

  if (distance1 > threshold || distance2 > threshold) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Crack Detected!");
    digitalWrite(BUZZER, HIGH);

    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);

    Serial.println("Crack Detected! Motor Stopped.");
  } else {
    lcd.setCursor(0, 1);
    lcd.print("No Crack");
    digitalWrite(BUZZER, LOW);

    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);

    Serial.println("No Crack Detected. Motor Running.");
  }

  while (gpsSerial.available()) {
    char c = gpsSerial.read();
    Serial.print(c);
  }

  delay(1000);
}

int getDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH);
  int distance = duration * 0.034 / 2;
  return distance;
}
