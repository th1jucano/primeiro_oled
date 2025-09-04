#include <Wire.h>
#include <RTClib.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

RTC_DS1307 rtc;
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Ícone de floco de neve 16x16
const unsigned char icon_snowflake [] PROGMEM = {
  0b00000111, 0b11100000,
  0b00011100, 0b00111000,
  0b00101010, 0b10100100,
  0b01010101, 0b01010010,
  0b10000000, 0b00000001,
  0b11111111, 0b11111111,
  0b00000001, 0b00000000,
  0b00000001, 0b00000000,
  0b00000001, 0b00000000,
  0b00000001, 0b00000000,
  0b00000001, 0b00000000,
  0b00000001, 0b00000000,
  0b00000001, 0b00000000,
  0b00000011, 0b10000000,
  0b00000001, 0b00000000,
  0b00000000, 0b00000000
};

void setup() {
  Serial.begin(9600);
  delay(1000);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("Display OLED não encontrado!"));
    while (true);
  }

  if (!rtc.begin()) {
    Serial.println("RTC não encontrado!");
    while (true);
  }

  // rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));

  display.setTextSize(2);              // Texto grande
  display.setTextColor(SSD1306_BLACK); // Letras pretas
  display.setRotation(0);
}

void loop() {
  DateTime now = rtc.now();
  int hora = now.hour();
  int minuto = now.minute();
  int segundo = now.second();

  display.fillScreen(SSD1306_WHITE);

  // Relógio centralizado
  display.setCursor(16, 10);
  if (hora < 10) display.print("0");
  display.print(hora);
  display.print(":");
  if (minuto < 10) display.print("0");
  display.print(minuto);
  display.print(":");
  if (segundo < 10) display.print("0");
  display.print(segundo);

  // Desenhar floco de neve abaixo do relógio
  display.drawBitmap(15, 40, icon_snowflake, 16, 16, SSD1306_BLACK);

  display.display();
  delay(1000);
}
