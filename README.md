# Smart Home Monitoring System

This is a simple home monitoring setup I built using an ESP32. It reads temperature, humidity, and motion, and also has a potentiometer to test analog input. Everything shows up on the Serial Monitor in real time.

---

## Parts I Used

| Part | Notes |
|---|---|
| ESP32 Dev v1 | main microcontroller |
| DHT11 | for temp and humidity readings |
| PIR motion sensor | detects when someone walks by |
| LED + 220 ohm resistor | lights up when motion is detected |
| Potentiometer 10k | just for analog voltage testing |

---

## Wiring

### DHT11
| DHT11 pin | ESP32 pin |
|---|---|
| VCC | 3.3V |
| GND | GND |
| DATA | GPIO4 |

### PIR sensor
| PIR pin | ESP32 pin |
|---|---|
| VCC | VIN (5V) |
| OUT | GPIO27 |
| GND | GND |

### Potentiometer
| Pot pin | ESP32 pin |
|---|---|
| VCC | 3.3V |
| GND | GND |
| middle (wiper) | GPIO34 |

### LED
| LED pin | where it goes |
|---|---|
| + (anode) | GPIO2 |
| - (cathode) | 220 ohm resistor to GND |

---

## Code

```cpp
#include <DHT.h>

#define DHT_PIN 4
#define PIR_PIN 27
#define LED_PIN 2
#define POT_PIN 34

#define DHT_TYPE DHT11
DHT dht(DHT_PIN, DHT_TYPE);

unsigned long lastDHTRead = 0;
const unsigned long DHT_INTERVAL = 2000;

void setup() {
  Serial.begin(115200);

  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  // GPIO34 is input only, no pinMode needed
  // setting attenuation so we get full 0-3.3V range
  analogSetAttenuation(ADC_11db);

  dht.begin();

  Serial.println("Smart Home Monitor running");
  Serial.println("Time | Temp | Humidity | Motion | Pot");
}

void loop() {
  unsigned long now = millis();

  // read PIR and control LED
  bool motionDetected = digitalRead(PIR_PIN);
  digitalWrite(LED_PIN, motionDetected ? HIGH : LOW);

  // read potentiometer
  int potValue = analogRead(POT_PIN);
  float voltage = potValue * (3.3 / 4095.0);

  // read DHT11 every 2 seconds
  float temperature = NAN;
  float humidity = NAN;

  if (now - lastDHTRead >= DHT_INTERVAL) {
    lastDHTRead = now;
    temperature = dht.readTemperature();
    humidity = dht.readHumidity();

    if (isnan(temperature) || isnan(humidity)) {
      Serial.println("DHT11 read failed, check wiring");
      temperature = -999;
      humidity = -999;
    }
  }

  // print everything to serial
  Serial.print("Time: ");
  Serial.print(now);
  Serial.print("ms | Temp: ");

  if (temperature == -999) {
    Serial.print("ERR");
  } else if (!isnan(temperature)) {
    Serial.print(temperature, 1);
    Serial.print("C");
  } else {
    Serial.print("--");
  }

  Serial.print(" | Humidity: ");
  if (humidity == -999) {
    Serial.print("ERR");
  } else if (!isnan(humidity)) {
    Serial.print(humidity, 1);
    Serial.print("%");
  } else {
    Serial.print("--");
  }

  Serial.print(" | Motion: ");
  Serial.print(motionDetected ? "YES" : "no");

  Serial.print(" | Pot: ");
  Serial.print(potValue);
  Serial.print(" (");
  Serial.print(voltage, 2);
  Serial.println("V)");

  delay(200);
}
```

---

## How it works

The PIR sensor on GPIO27 detects motion and turns the LED on GPIO2 on or off. The potentiometer on GPIO34 gives an analog reading between 0 and 4095 (GPIO34 is ADC only on ESP32 so no pinMode). The DHT11 on GPIO4 reads temp and humidity but only every 2 seconds since it's slow. All the data gets printed to Serial Monitor at 115200 baud.

---

## Libraries needed

Install these from Arduino IDE Library Manager:
- DHT sensor library (by Adafruit)
- - Adafruit Unified Sensor (required by the DHT library)
 
  - ---

  ## Serial output example

  ```
  Smart Home Monitor running
  Time | Temp | Humidity | Motion | Pot
  Time: 2000ms | Temp: 28.0C | Humidity: 65.0% | Motion: no | Pot: 2048 (1.65V)
  Time: 2200ms | Temp: -- | Humidity: -- | Motion: YES | Pot: 4000 (3.22V)
  ```
