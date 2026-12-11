#include <WiFi.h>
#define BLYNK_TEMPLATE_ID "TMPL6S0PJBpRK"
#define BLYNK_TEMPLATE_NAME "smoke"
#define BLYNK_FIRMWARE_VERSION        "0.1.0"
#define BLYNK_PRINT Serial
#define APP_DEBUG
#define USE_ESP32_DEV_MODULE
#include "BlynkEdgent.h"
#include "DHT.h"

#define DHTPIN 4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

int sensor = 34;
int ode = 23;

void setup()
{
  Serial.begin(9600);
  analogReadResolution(10); 
  Serial.println("Hello");
  pinMode(sensor, INPUT);
  pinMode(ode, OUTPUT);
  digitalWrite(ode , LOW);
  dht.begin();
  BlynkEdgent.begin();
  delay(100);
}

void loop() {
  BlynkEdgent.run(); 
  int gas = analogRead(sensor);
  Blynk.virtualWrite(V0, gas);
  Serial.print("Gas Value: ");
  Serial.println(gas);
  Serial.println("ug/m3");

  float h = dht.readHumidity();
  float t = dht.readTemperature();
  if (!isnan(h) && !isnan(t)) {
    Blynk.virtualWrite(V1, t);
    Blynk.virtualWrite(V2, h);
    Serial.print("Temp: "); Serial.println(t);
    Serial.print("Hum: "); Serial.println(h);
  }

  if (gas >= 550) {
    Blynk.logEvent("smoke", "smoke");
    digitalWrite(ode , LOW);
    Serial.println("Ringing");
    delay(5000);
  }
  else {
    digitalWrite(ode , HIGH);
    Serial.println("Nothing");
  }
  delay(2500); 
}
