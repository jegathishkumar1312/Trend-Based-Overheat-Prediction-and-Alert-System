#include <WiFi.h>
#include <WiFiClientSecure.h>   // Important for Telegram HTTPS
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <UniversalTelegramBot.h>
#include <ArduinoJson.h>

// WiFi credentials
const char* ssid = "redmi5g";       
const char* password = "12345678";  

// Telegram credentials
#define BOTtoken "8657821658:AAGS5XhveXHNUbzGArPKOgG_AtAl9pEDosk"
#define CHAT_ID "7128371133"   // Your Chat ID

WiFiClientSecure client;       
UniversalTelegramBot bot(BOTtoken, client);

// Pins
#define LED_PIN 2
#define BUZZER_PIN 23
#define DS18B20_PIN 5

// LCD setup
LiquidCrystal_I2C lcd(0x27, 16, 2); 

// DS18B20 setup
OneWire oneWire(DS18B20_PIN);
DallasTemperature sensors(&oneWire);

void setup() {
  Serial.begin(115200);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("Connecting WiFi");

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected!");
  lcd.clear();
  lcd.print("WiFi Connected");

  client.setInsecure(); // skip certificate validation
  sensors.begin();

  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
}

void loop() {
  sensors.requestTemperatures();
  float tempC = sensors.getTempCByIndex(0);

  lcd.setCursor(0,0);
  lcd.print("Temp: ");
  lcd.print(tempC);
  lcd.print(" C   ");

  if (tempC >= 35.0 && tempC < 40.0) {
    // Warning stage
    lcd.setCursor(0,1);
    lcd.print("Heat Rising!     ");

    String alertMsg="⚠ ALERT: TEMPERATURE RAISING\n";
    alertMsg += "⚠ WARNING: HIGH HEAT\n";
    alertMsg += "📈 STATUS: HEAT INCREASE CONTINUOUSLY\n";
    alertMsg += "Current Temp = " + String(tempC) + " °C";
    bot.sendMessage(CHAT_ID, alertMsg, "");

    digitalWrite(LED_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);

    delay(3000); // send every 3 seconds
  } 
  else if (tempC >= 40.0) {
    // Critical stage
    lcd.setCursor(0,1);
    lcd.print("OVERHEAT ALERT!  ");

    digitalWrite(LED_PIN, HIGH);
    digitalWrite(BUZZER_PIN, HIGH);

    String alertMsg="🚨 ALERT: OVERHEAT\n";
    alertMsg += "⚠ WARNING: SWITCH OFF IMMEDIATELY\n";
    alertMsg += "☠ STATUS: SYSTEM WILL ATTAIN DAMAGE\n";
    alertMsg += "Current Temp = " + String(tempC) + " °C";
    bot.sendMessage(CHAT_ID, alertMsg, "");

    delay(3000); // send every 3 seconds
  } 
  else {
    // Normal stage
    lcd.setCursor(0,1);
    lcd.print("Normal           ");
    digitalWrite(LED_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);

    delay(1000); // normal refresh
  }
}
