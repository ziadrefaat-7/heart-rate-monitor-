#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <PulseSensorPlayground.h>

const int pulsePin = A0;
const int threshold = 550;

LiquidCrystal_I2C lcd(0x27, 16, 2);
PulseSensorPlayground pulseSensor;

void setup() {
  Serial.begin(9600);

  lcd.init();
  lcd.backlight();

  pulseSensor.analogInput(pulsePin);
  pulseSensor.setThreshold(threshold);

  if (pulseSensor.begin()) {
    lcd.setCursor(0, 0);
    lcd.print("Heart Monitor");
  }
}

void loop() {
  int bpm = pulseSensor.getBeatsPerMinute();

  if (pulseSensor.sawNewBeat()) {
    lcd.setCursor(0, 1);
    lcd.print("BPM: ");
    lcd.print(bpm);
    lcd.print("    ");

    Serial.println(bpm);
  }

  delay(20);
}
