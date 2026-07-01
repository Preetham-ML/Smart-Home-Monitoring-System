#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>

//=====================
// WiFi Credentials
//=====================
const char* ssid = "";
const char* password = "";

//=====================
// Pin Definitions
//=====================
#define DHTPIN 4
#define DHTTYPE DHT11

#define PIR_PIN 27
#define ADC_PIN 34      // ADC1
#define LED_PIN 2

DHT dht(DHTPIN, DHTTYPE);
WebServer server(80);

//=====================
// Web Page
//=====================
void handleRoot()
{
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  int motion = digitalRead(PIR_PIN);
  int adcValue = analogRead(ADC_PIN);

  // LED follows PIR
  digitalWrite(LED_PIN, motion);

  String html = "<!DOCTYPE html>";
  html += "<html>";
  html += "<head>";
  html += "<meta http-equiv='refresh' content='1'>";
  html += "<title>ESP32 Smart Home</title>";

  html += "<style>";
  html += "body{font-family:Arial;background:#f2f2f2;text-align:center;}";
  html += ".card{background:white;width:350px;margin:auto;padding:20px;margin-top:40px;border-radius:15px;box-shadow:0 0 10px gray;}";
  html += "h1{color:#0066cc;}";
  html += "p{font-size:22px;}";
  html += "</style>";

  html += "</head><body>";

  html += "<div class='card'>";
  html += "<h1>Smart Home Monitoring</h1>";

  if (isnan(temp) || isnan(hum))
  {
    html += "<p>DHT11 Error!</p>";
  }
  else
  {
    html += "<p>Temperature : ";
    html += String(temp,1);
    html += " &deg;C</p>";

    html += "<p>Humidity : ";
    html += String(hum,1);
    html += " %</p>";
  }

  html += "<p>Motion : ";
  html += (motion ? "Detected" : "No Motion");
  html += "</p>";

  html += "<p>Analog Value : ";
  html += String(adcValue);
  html += "</p>";

  html += "<p>LED : ";
  html += (motion ? "ON" : "OFF");
  html += "</p>";

  html += "</div>";

  html += "</body></html>";

  server.send(200, "text/html", html);
}

//=====================
// Setup
//=====================
void setup()
{
  Serial.begin(115200);

  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);

  dht.begin();

  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi Connected!");
  Serial.print("ESP32 IP Address: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);

  server.begin();

  Serial.println("Web Server Started");
}

//=====================
// Loop
//=====================
void loop()
{
  server.handleClient();
}