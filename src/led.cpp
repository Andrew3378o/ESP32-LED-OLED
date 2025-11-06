#include "led.h"
#include <Arduino.h>

Led::Led(int pin, int num)
    : leds(num, pin, NEO_GRB + NEO_KHZ800) {}

void Led::init()
{
    leds.begin();
    leds.show();
}

void Led::set_color(int r, int g, int b, Adafruit_SSD1306 &display)
{
    leds.fill(leds.Color(r, g, b));
    display.setCursor(0, 0);
    display.printf("R=%d G=%d B=%d\n", r, g, b);
    leds.show();
}

void Led::set_color(uint32_t value, Adafruit_SSD1306 &display)
{
    leds.fill(value);
    int r = (value >> 16) & 0xFF;
    int g = (value >> 8) & 0xFF;
    int b = value & 0xFF;
    display.setCursor(0, 0);
    display.printf("R=%d G=%d B=%d\n", r, g, b);
    leds.show();
}

void Led::set_static_rainbow(Adafruit_SSD1306 &display)
{
    static const uint32_t rainbow_colors[8] = {
        Color(255, 0, 0),
        Color(255, 127, 0),
        Color(255, 255, 0),
        Color(0, 255, 0),
        Color(0, 0, 255),
        Color(75, 0, 130),
        Color(148, 0, 211),
        Color(255, 0, 127)};

    for (int i = 0; i < leds.numPixels(); i++)
    {
        leds.setPixelColor(i, rainbow_colors[i % 8]);
    }
    leds.show();
}

void Led::set_brightness(int value, Adafruit_SSD1306 &display)
{
    leds.setBrightness(value);
    leds.show();
}

uint32_t Led::Color(uint8_t r, uint8_t g, uint8_t b)
{
    return leds.Color(r, g, b);
}

void Led::set_static(int button, Adafruit_SSD1306 &display)
{
    static int counter = 0;

    static const uint32_t rainbow_colors[8] = {
        Color(255, 0, 0),
        Color(255, 127, 0),
        Color(255, 255, 0),
        Color(0, 255, 0),
        Color(0, 0, 255),
        Color(75, 0, 130),
        Color(148, 0, 211),
        Color(255, 0, 127)};

    if (digitalRead(button) == LOW)
    {
        counter = (counter + 1) % 8;
    }
    set_color(rainbow_colors[counter], display);
    delay(100);
}

void Led::change_smooth(int pot, Adafruit_SSD1306 &display)
{
    int pot_value = analogRead(pot);
    int hue = map(pot_value, 0, 4095, 0, 65535);
    uint32_t color = leds.gamma32(leds.ColorHSV(hue));

    set_color(color, display);
    leds.show();
}

void Led::setup(int pot, int button, Adafruit_SSD1306 &display)
{
    static int counter = 0;
    int pot_value = analogRead(pot);

    if (digitalRead(button) == LOW)
    {
        counter = (counter + 1) % 3;
        while (digitalRead(button) == LOW);
        delay(300);
    }

    static int r = 0, g = 0, b = 0;
    switch (counter)
    {
    case 0:
        r = map(pot_value, 0, 4095, 0, 255);
        break;
    case 1:
        g = map(pot_value, 0, 4095, 0, 255);
        break;
    case 2:
        b = map(pot_value, 0, 4095, 0, 255);
        break;
    default:
        return;
    }

    set_color(r, g, b, display);
}
