#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDR 0x3C

#define DHTPIN 2        // DHT11 Data pin connected to D2
#define DHTTYPE DHT11   // Sensor type

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire);
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);

  // OLED initialize
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println("OLED not found!");
    while (true);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  // Start DHT sensor
  dht.begin();

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Initializing...");
  display.display();
  delay(2000);
}

void loop() {

  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature(); // Celsius

  // Check if reading failed
  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("Failed to read from DHT sensor!");

    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("Sensor Error!");
    display.display();
    delay(2000);
    return;
  }

  // Serial Output
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.print(" C  |  Humidity: ");
  Serial.print(humidity);
  Serial.println(" %");

  // OLED Output
  display.clearDisplay();

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("UNO R4 + DHT11");
  display.println("----------------");

  display.setTextSize(2);
  display.setCursor(0, 20);
  display.print(temperature);
  display.println(" C");

  display.setTextSize(2);
  display.setCursor(0, 45);
  display.print(humidity);
  display.println(" %");

  display.display();

  delay(2000);  // Update every 2 seconds
}