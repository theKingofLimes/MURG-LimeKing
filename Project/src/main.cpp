#include <Arduino.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>

#define BUTTON 4
#define LIGHT 13

unsigned long pressStart = 0;
unsigned long pressFinish = 0;
String text = "";
bool letterDone = true;

Adafruit_SSD1306 display = Adafruit_SSD1306(128, 32, &Wire);

struct Morse_Code
{
  const char* code;
  char vaartus;
};
Morse_Code sonastik[] = {
  {".-",   'A'}, {"-...", 'B'}, {"-.-.", 'C'}, {"-..",  'D'},
  {".",    'E'}, {"..-.", 'F'}, {"--.",  'G'}, {"....", 'H'},
  {"..",   'I'}, {".---", 'J'}, {"-.-",  'K'}, {".-..", 'L'},
  {"--",   'M'}, {"-.",   'N'}, {"---",  'O'}, {".--.", 'P'},
  {"--.-", 'Q'}, {".-.",  'R'}, {"...",   'S'}, {"-",    'T'},
  {"..-",  'U'}, {"...-", 'V'}, {".--",  'W'}, {"-..-", 'X'},
  {"-.--", 'Y'}, {"--..", 'Z'}
};

char morseToChar(String code) {
  for (auto& pair : sonastik) {
    if (code == pair.code) return pair.vaartus;
  }
  return '?';
}

void setup() {
  Serial.begin(9600);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  delay(100);
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0, 0);
  display.display();

  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(LIGHT, OUTPUT);
  pinMode(BUTTON, INPUT);
  digitalWrite(LED_BUILTIN, LOW);
  digitalWrite(LIGHT, LOW);
}

void loop() {
  int but = digitalRead(BUTTON);

  if (but == 0 && pressStart == 0) {
    pressStart = millis();
    letterDone = false;
  }

  if (but == 1 && pressStart != 0) {
    long longevity = millis() - pressStart;
    if (longevity < 250) text += '.';
    else text += '-';

    Serial.print(text[text.length()-1]);
    pressStart = 0;
    pressFinish = millis();
  }

  if (but == 0 && !letterDone && (millis() - pressFinish > 2000)) {
    if (text != "") {
      char foundLetter = morseToChar(text);
      Serial.print(" -> ");
      Serial.println(foundLetter);

      display.print(foundLetter);
      display.display();
      text = "";
    }
    letterDone = true;
  }
}

/*if (but == 0) {
    digitalWrite(LED_BUILTIN, LOW);
    digitalWrite(LIGHT, LOW);
    display.println("LIGHT OFF");
  } else {
    digitalWrite(LED_BUILTIN, HIGH);
    digitalWrite(LIGHT, HIGH);
    display.println("LIGHT ON");
  }
  display.display();*/