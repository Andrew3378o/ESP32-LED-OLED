#pragma once
#include <Adafruit_NeoPixel.h>
#include <Adafruit_SSD1306.h>

class Led
{
public:
    Led(int pin, int num);

    void init();
    void set_color(int r, int g, int b, Adafruit_SSD1306 &display);
    void set_color(uint32_t value, Adafruit_SSD1306 &display);
    void set_static_rainbow(Adafruit_SSD1306 &display);
    void set_brightness(int value, Adafruit_SSD1306 &display);
    void set_static(int button, Adafruit_SSD1306 &display);
    void change_smooth(int pot, Adafruit_SSD1306 &display);
    void setup(int pot, int button, Adafruit_SSD1306 &display);

private:
    Adafruit_NeoPixel leds;
    uint32_t Color(uint8_t r, uint8_t g, uint8_t b);
};
