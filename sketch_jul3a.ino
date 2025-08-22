// Blynk IoT Template Info
#define BLYNK_TEMPLATE_ID "TMPL31JK4_1oz"
#define BLYNK_TEMPLATE_NAME "Smart Socket"
#define BLYNK_AUTH_TOKEN "PS4DsgXAFPkzzgOb1CW2x9fBu4WfB1Cg"

#define BLYNK_PRINT Serial

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <ESP8266mDNS.h>
#include <WiFiUdp.h>
#include <ArduinoOTA.h>

BlynkTimer timer;

// Wi-Fi credentials
#define WIFI_SSID "Phone Wifi"
#define WIFI_PASS "7595842466"

// GPIO Pins
#define RELAY_PIN_1       D2
#define PUSH_BUTTON_1     D1
#define LED               D5
#define VPIN_BUTTON_1     V12
#define OTA_HOSTNAME      "Home_Automation"

int relay1State = LOW;
int pushButton1State = HIGH;

BLYNK_CONNECTED() {
  Blynk.syncVirtual(VPIN_BUTTON_1);
}

BLYNK_WRITE(VPIN_BUTTON_1) {
  relay1State = param.asInt();
  digitalWrite(RELAY_PIN_1, relay1State);
  digitalWrite(LED, relay1State);
}

void checkPhysicalButton() {
  if (digitalRead(PUSH_BUTTON_1) == LOW) {
    if (pushButton1State != LOW) {
      relay1State = !relay1State;
      digitalWrite(RELAY_PIN_1, relay1State);
      digitalWrite(LED, relay1State);
      Blynk.virtualWrite(VPIN_BUTTON_1, relay1State);
    }
    pushButton1State = LOW;
  } else {
    pushButton1State = HIGH;
  }
}

void setup() {
  Serial.begin(115200);
  delay(100);

  Serial.println(F("Connecting to WiFi..."));
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) {
    delay(100);
    Serial.print(F("."));
  }
  Serial.println(F("\nWiFi connected"));
  Serial.println(WiFi.localIP());

  Blynk.config(BLYNK_AUTH_TOKEN);
  Blynk.connect();

  // OTA Setup (optional)
  ArduinoOTA.setHostname(OTA_HOSTNAME);
  ArduinoOTA.begin();

  pinMode(RELAY_PIN_1, OUTPUT);
  pinMode(LED, OUTPUT);
  pinMode(PUSH_BUTTON_1, INPUT_PULLUP);

  digitalWrite(RELAY_PIN_1, relay1State);
  digitalWrite(LED, relay1State);

  timer.setInterval(500L, checkPhysicalButton);
}

void loop() {
  Blynk.run();
  ArduinoOTA.handle();  // Remove this line if NOT using OTA
  timer.run();
}
