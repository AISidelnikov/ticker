#include <SPI.h>
#include <WiFiEspAT.h>
#include <TFT_eSPI.h>
#include "ArduinoJson.h"
#include <lvgl.h>

#include "btc.h"

#define PIN_TFT_BL 4
#define PIN_PWR_ON 22
#define ESP32C3_RX_PIN 9
#define ESP32C3_TX_PIN 8

#define SSID "xxxx"
#define PASS "xxx"

String cmd = "AT+HTTPCGET=";
String url = "\"https://api.binance.com/api/v3/ticker/price?symbol=BTCUSDT\"";

WiFiClient client;

JsonDocument Json;

TFT_eSPI tft = TFT_eSPI();

void setup() {
   uart_init();
   display_init();
   if(wifi_init()) {
    printWifiData();
   }
   else {
    Serial.println("faild");
    tft.fillScreen(TFT_BLACK);
    tft.setCursor(90, 50, 4);
    tft.setTextColor(TFT_RED, TFT_BLACK);
    tft.println("FAILD");
   }
   tft.fillScreen(TFT_BLACK);
}

void loop() {
   float price = get_price_ticker();
   display_price(price);
   delay(1000);
}
//=================================================
void uart_init() {
  Serial2.setTX(ESP32C3_TX_PIN);
  Serial2.setRX(ESP32C3_RX_PIN);

  Serial.begin(115200);
  Serial2.begin(115200);
}

void display_init() {
  pinMode(PIN_PWR_ON, OUTPUT);
  digitalWrite(PIN_PWR_ON, HIGH);

  pinMode(PIN_TFT_BL, OUTPUT);

  tft.init();
  tft.fillScreen(TFT_BLACK);
  tft.setRotation(1);
  tft.setCursor(90, 50, 4);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.println("START");

  for(uint8_t i = 0; i < 100; i++) {
    set_backlight(i);
    delay(50);
  }
  set_backlight(100);
  
  Serial.println("Display Initialization");

  delay(1000);
}

void set_backlight(uint16_t percent) {
  if(percent >= 0 && percent <= 100) {
    uint16_t x = (percent * 0xFF) / 100;
    analogWrite(PIN_TFT_BL, x);
  }
}

uint8_t wifi_init() {
  uint8_t err = 0;
  if(Send_AT_CMD("AT")) {
    Serial.println("AT success");
    WiFi.init(Serial2);

    if (WiFi.status() == WL_NO_MODULE)
    {
      Serial.println("Communication with WiFi module failed!");
      return err;
    }
    else {
      WiFi.disconnect();
      WiFi.setPersistent();
      WiFi.endAP();
      int status = WiFi.begin(SSID, PASS);
      if(status == WL_CONNECTED) {
        Serial.println("Connected");
        err = 1;
        return err;
      }
      else {
        Serial.println("Don't Connected");
        return err;
      }
    }
  }
  else {
    return err;
  }
}

float get_price_ticker() {
  float priceF = 0.0;
  do {
    Serial.println(cmd + url);
    Serial2.println(cmd + url);

    String data = Serial2.readString();
    data.remove(0, 13);
    deserializeJson(Json, data);
    String priceS = Json["price"];
    priceF = priceS.toFloat();
    Serial.println(priceF);
  }
  while(!priceF);
  return priceF;
}

void display_price(float price) {
  tft.setCursor(90, 40, 4);
  tft.setTextColor(TFT_GOLD, TFT_BLACK);
  tft.println("BTC");

  tft.setCursor(70, 60, 4);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.print(price);
  tft.setCursor(180, 60, 4);
  tft.println("$");

  tft.pushImage(0, 0, 60, 50, btc);

}

bool Send_AT_CMD(const char *cmd) {
  Serial2.println(cmd);
  String acc = "OK\r\n";
  String ack = "";
  uint32_t smap = millis() + 100;
  while (millis() < smap)
  {
    if (Serial2.available() > 0)
    {
      ack += Serial2.readString();
      if (ack.endsWith(acc))
      {
        return true;
      }
    }
  }
  return(0);
}

void printWifiData() {
  IPAddress ip = WiFi.localIP();
  Serial.print("IP Address: ");
  Serial.println(ip);

  byte mac[6];
  WiFi.macAddress(mac);
  Serial.print("MAC address: ");
  printMacAddress(mac);
}

void printMacAddress(byte mac[]) {
  for (int i = 5; i >= 0; i--)
  {
    if (mac[i] < 16)
    {
      Serial.print("0");
    }
    Serial.print(mac[i], HEX);
    if (i > 0)
    {
      Serial.print(":");
    }
  }
  Serial.println();
}
