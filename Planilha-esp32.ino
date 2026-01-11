#include <WiFi.h>
#include <HTTPClient.h>
#include <OneWire.h>
#include <DallasTemperature.h>

#define ONE_WIRE_BUS 4  // Pino do sensor DS18B20 (ajuste se necessário)

const char* ssid = "Vieira";
const char* password = "152547Ka@";

// Substitua com a URL que você copiou do Google Script
const char* serverName = "https://script.google.com/macros/s/AKfycbxq1OHq3xpG9hexuKUTgYnGp11yw58w2ZMRnjSRLz86u4DogW_dGQ7hbA55PKS0yoNQPQ/exec"; 

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  Serial.print("Conectando ao Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("Conectado!");

  sensors.begin();
}

void loop() {
  sensors.requestTemperatures();
  float temperatura = sensors.getTempCByIndex(0);

  Serial.print("Temperatura: ");
  Serial.println(temperatura);

  if(WiFi.status() == WL_CONNECTED){
    HTTPClient http;
    http.begin(serverName);
    http.addHeader("Content-Type", "application/json");

    String json = "{\"temperatura\":" + String(temperatura, 1) + "}";
    int httpResponseCode = http.POST(json);

    Serial.print("Código da resposta: ");
    Serial.println(httpResponseCode);

    http.end();
  }

  delay(60000);  // Espera 1 minuto antes de enviar novamente
}
