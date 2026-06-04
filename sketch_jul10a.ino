#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <RTClib.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
RTC_DS1307 rtc;

// BUTTON
int nextButton = 2;
int upButton = 3;
int downButton = 4;
int settingButton = 9;
int alarmButton = 10;

// OUTPUT
int buzzer = 5;

// IR SENSOR
int ir1 = 6;
int ir2 = 7;
int ir3 = 8;

// VARIABLES
int screen = 0;
int dose = 1;

int alarmHour = 8;
int alarmMinute = 0;

bool alarmOn = true;
bool settingMode = false;
bool setMinute = false;

void setup() {
  pinMode(nextButton, INPUT_PULLUP);
  pinMode(upButton, INPUT_PULLUP);
  pinMode(downButton, INPUT_PULLUP);
  pinMode(settingButton, INPUT_PULLUP);
  pinMode(alarmButton, INPUT_PULLUP);

  pinMode(buzzer, OUTPUT);

  pinMode(ir1, INPUT);
  pinMode(ir2, INPUT);
  pinMode(ir3, INPUT);

  lcd.begin();
  lcd.backlight();

  rtc.begin();

  // Upload sekali je untuk set masa, lepas tu comment line ni
  rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
}

void loop() {
  DateTime now = rtc.now();

  // D2: NEXT / pilih Hour-Minute masa setting
  if (digitalRead(nextButton) == LOW) {
    if (settingMode) {
      setMinute = !setMinute;
    } else {
      screen++;
      if (screen > 2) screen = 0;
    }
    delay(300);
  }

  // D3: UP
  if (digitalRead(upButton) == LOW) {
    if (settingMode) {
      if (setMinute) {
        alarmMinute++;
        if (alarmMinute > 59) alarmMinute = 0;
      } else {
        alarmHour++;
        if (alarmHour > 23) alarmHour = 0;
      }
    } else {
      dose++;
      if (dose > 5) dose = 1;
    }
    delay(300);
  }

  // D4: DOWN
  if (digitalRead(downButton) == LOW) {
    if (settingMode) {
      if (setMinute) {
        alarmMinute--;
        if (alarmMinute < 0) alarmMinute = 59;
      } else {
        alarmHour--;
        if (alarmHour < 0) alarmHour = 23;
      }
    } else {
      dose--;
      if (dose < 1) dose = 5;
    }
    delay(300);
  }

  // D9: masuk/keluar setting
  if (digitalRead(settingButton) == LOW) {
    settingMode = !settingMode;
    delay(300);
  }

  // D10: alarm ON/OFF
  if (digitalRead(alarmButton) == LOW) {
    alarmOn = !alarmOn;
    delay(300);
  }

  String statusText = "EMPTY";

  if (screen == 0) {
    if (digitalRead(ir1) == 0) statusText = "FULL";
  } else if (screen == 1) {
    if (digitalRead(ir2) == 0) statusText = "FULL";
  } else {
    if (digitalRead(ir3) == 0) statusText = "FULL";
  }

  // Alarm bunyi bila hour + minute sama
  if (alarmOn && now.hour() == alarmHour && now.minute() == alarmMinute) {
    digitalWrite(buzzer, HIGH);
  } else {
    digitalWrite(buzzer, LOW);
  }

  lcd.clear();

  if (settingMode) {
    lcd.setCursor(0, 0);
    lcd.print("Set Alarm");

    lcd.setCursor(0, 1);
    if (setMinute) {
      lcd.print("Min : ");
      lcd.print(alarmMinute);
    } else {
      lcd.print("Hour: ");
      lcd.print(alarmHour);
    }
  } else {
    lcd.setCursor(0, 0);
    lcd.print("T ");
    lcd.print(now.hour());
    lcd.print(":");
    lcd.print(now.minute());
    lcd.print(" ");
    lcd.print(alarmOn ? "ON" : "OFF");

    lcd.setCursor(0, 1);
    if (screen == 0) lcd.print("Med1 ");
    else if (screen == 1) lcd.print("Med2 ");
    else lcd.print("Med3 ");

    lcd.print("D:");
    lcd.print(dose);
    lcd.print(" ");
    lcd.print(statusText);
  }

  delay(100);
}