#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "led.h"

#define LED_PIN 2
#define LEDS 8
#define BUTTON1_PIN 15
#define BUTTON2_PIN 33
#define POT_PIN 34
#define OLED_MOSI 23
#define OLED_CLK 18
#define OLED_DC 17
#define OLED_CS 5
#define OLED_RESET 16

Led leds(LED_PIN, LEDS);
Adafruit_SSD1306 display(128, 64, &SPI, OLED_DC, OLED_RESET, OLED_CS);

void setup()
{
  display.begin(SSD1306_SWITCHCAPVCC);
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("System ready.\nPress button 2 to change mode.");
  display.display();
  Serial.begin(115200);
  delay(5000);

  leds.init();
  leds.set_brightness(255, display);

  pinMode(BUTTON1_PIN, INPUT_PULLUP);
  pinMode(BUTTON2_PIN, INPUT_PULLUP);;
}

void loop()
{
  display.clearDisplay();
  static int counter = 0;

  if (digitalRead(BUTTON2_PIN) == LOW)
  {
    counter = (counter + 1) % 4;
    while (digitalRead(BUTTON2_PIN) == LOW)
      ;
    delay(300);
  }

  switch (counter)
  {
  case 0:
    leds.set_static_rainbow(display);
    display.setCursor(0, 20);
    display.println("Mode: Static rainbow");
    display.display();
    break;

  case 1:
    leds.change_smooth(POT_PIN, display);
    display.setCursor(0, 20);
    display.println("Mode: Smooth hue");
    display.display();
    break;

  case 2:
    leds.set_static(BUTTON1_PIN, display);
    display.setCursor(0, 20);
    display.println("Mode: Static color (Button1)");
    display.display();
    break;

  case 3:
    leds.setup(POT_PIN, BUTTON1_PIN, display);
    display.setCursor(0, 20);
    display.println("Mode: RGB adjust (Potentiometer+Button1)");
    display.display();
    break;
  }

  delay(50);
}
