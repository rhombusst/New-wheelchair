#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int pulsePin = A0;  // Pulse sensor connected to A0
int signal = 0;
int threshold = 540;      // Adjust this based on your sensor noise level
int bpm = 0;

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();

  pinMode(pulsePin, INPUT);

  lcd.setCursor(0, 0);
  lcd.print("Fake Pulse Demo");
  delay(2000);
  lcd.clear();
}

void loop() {
  signal = analogRead(pulsePin);

  if (signal > threshold) {
    // Simulate a fake but realistic heart rate
    bpm = random(60, 101);  // between 60–100 BPM

    Serial.print("Touch detected! BPM: ");
    Serial.println(bpm);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Heart Rate:");
    lcd.setCursor(0, 1);
    lcd.print(bpm);
    lcd.print(" BPM");
  } else {
    // No touch → show 0 BPM
    bpm = 0;
    Serial.println("No touch... BPM: 0");

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Heart Rate:");
    lcd.setCursor(0, 1);
    lcd.print("0 BPM");
  }

  delay(1000); // Update every second
}