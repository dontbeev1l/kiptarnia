#include <SPI.h>
#include <max6675.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define SCK_PIN   13
#define CS1_PIN   9
#define CS2_PIN   10
#define SO1_PIN   11
#define SO2_PIN   12
#define POT_PIN   A0
#define RELAY1_PIN 4
#define RELAY2_PIN 5
#define BUTTON_1 2
#define BUTTON_2 3

MAX6675 thermo1(SCK_PIN, CS1_PIN, SO1_PIN);
MAX6675 thermo2(SCK_PIN, CS2_PIN, SO2_PIN);
LiquidCrystal_I2C lcd(0x27, 20, 4);

void setup() {
  pinMode(RELAY1_PIN, OUTPUT);
  pinMode(RELAY2_PIN, OUTPUT);

  digitalWrite(RELAY1_PIN, HIGH);
  digitalWrite(RELAY2_PIN, HIGH);

  pinMode(BUTTON_1, INPUT_PULLUP);
  pinMode(BUTTON_2, INPUT_PULLUP);

   

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Hello, Andrii!");

  delay(7000);
}

bool canActivateRele = true;
float relayUnblockTemp = 0;

void loop() {
  double t1 = thermo1.readCelsius();
  double t2 = thermo2.readCelsius();

  if (isnan(t1) ) {
    lcd.clear();
    lcd.setCursor(0, 0);


    lcd.print("Temp1: not working");

    digitalWrite(RELAY1_PIN, HIGH);
    digitalWrite(RELAY2_PIN, HIGH);

    delay(500);
    return;
  } 
  


  int pot = 1023 - analogRead(POT_PIN);
  float threshold = map(pot, 0, 1023, 0, 120);
  relayUnblockTemp = threshold - 5;


  if (!canActivateRele && t1 < relayUnblockTemp) {
    canActivateRele = true;
  }

  bool isOverTreshold = t1 >= threshold;

  bool relayState = canActivateRele && !isOverTreshold;

  if (isOverTreshold) {
    canActivateRele = false;
  }




  bool btn1Active = digitalRead(BUTTON_1) == LOW;
  bool btn2Active = digitalRead(BUTTON_2) == LOW;

  bool heat1Active = btn1Active && relayState;
  bool heat2Active = btn2Active && relayState;

  digitalWrite(RELAY1_PIN, heat1Active ? LOW : HIGH);
  digitalWrite(RELAY2_PIN, heat2Active ? LOW : HIGH);


  lcd.setCursor(0, 0);
  lcd.print("TEN1: ");
  lcd.print(heat2Active ? "on " : "off");
  lcd.print(" TEN2: ");
  lcd.print(heat1Active ? "on " : "off");



  lcd.setCursor(0, 1);
  lcd.print("Set Temp: ");
  lcd.print(String(threshold, 1));
  lcd.print("C     ");


  lcd.setCursor(0, 2);
  lcd.print("Inside: ");
  lcd.print(isnan(t1) ? "ERR     " : String(t1, 1) + "C   ");



  lcd.setCursor(0, 3);
  lcd.print("Food: ");
  lcd.print(isnan(t2) ? "ERR     " : String(t2, 1) + "C     ");


  delay(500);
}
