
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int buttonPin = 2;
const int redPin = 9;
const int greenPin = 10;
const int bluePin = 11;

int score = 0;
int reactionTime = 0;

unsigned long startTime;
unsigned long waitTime;

bool gameActive = false;
bool ready = false;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);

  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);

  lcd.init();
  lcd.backlight();

  randomSeed(analogRead(A0));

  lcd.setCursor(0, 0);
  lcd.print("Reaction Game");
  lcd.setCursor(0, 1);
  lcd.print("Press to Start");

  setColor(0, 0, 255);
}

void loop() {
  if (!gameActive && digitalRead(buttonPin) == LOW) {
    delay(200);

    gameActive = true;
    ready = false;

    lcd.clear();
    lcd.print("Wait for Green");

    setColor(255, 0, 0);

    waitTime = random(2000, 5000);
    unsigned long waitStart = millis();

    while (millis() - waitStart < waitTime) {
      if (digitalRead(buttonPin) == LOW) {
        lcd.clear();
        lcd.print("Too Early!");
        gameActive = false;
        setColor(255, 0, 0);
        delay(1500);
        showStart();
        return;
      }
    }

    setColor(0, 255, 0);
    lcd.clear();
    lcd.print("PRESS NOW!");

    startTime = millis();
    ready = true;
  }

  if (gameActive && ready && digitalRead(buttonPin) == LOW) {
    reactionTime = millis() - startTime;
    score += max(0, 1000 - reactionTime);

    lcd.clear();
    lcd.print("Time: ");
    lcd.print(reactionTime);
    lcd.print(" ms");

    lcd.setCursor(0, 1);
    lcd.print("Score: ");
    lcd.print(score);

    setColor(0, 0, 255);

    delay(2000);

    gameActive = false;
    ready = false;
    showStart();
  }
}

void setColor(int r, int g, int b) {
  analogWrite(redPin, r);
  analogWrite(greenPin, g);
  analogWrite(bluePin, b);
}

void showStart() {
  lcd.clear();
  lcd.print("Reaction Game");
  lcd.setCursor(0, 1);
  lcd.print("Press to Start");
}
