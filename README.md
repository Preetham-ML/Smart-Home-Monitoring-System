# Smart-Home-Monitoring-System

An smart home system to monitor environment in home with ESP32, multiple sensors, and real-time data display on laptop. Track conditions at home over any local network.

---

## Bill of Materials

| Component | Details |
|---|---|
| ESP32 Dev v1 | Microcontroller (brain of the system) |
| Potentiometer 10kΩ | Measures voltage — analog value 0–4095 |
| PIR Motion Sensor | Detects motion in the room |
| LED + 220Ω Resistor | Glows when motion is detected |
| DHT11 | Temperature & humidity sensor (mini weather station) |

---

## Wiring

### DHT11 (3-pin)
| DHT11 Pin | ESP32 Pin |
|---|---|
| VCC | 3.3V |
| GND | GND |
| DATA | GPIO4 |

### PIR Motion Sensor
| PIR Pin | ESP32 Pin |
|---|---|
| VCC | VIN (5V) |
| OUT | GPIO27 |
| GND | GND |

### Potentiometer
| Pot Pin | ESP32 Pin |
|---|---|
| VCC | 3.3V |
| GND | GND |
| DATA (Wiper) | GPIO34 |

### LED
| LED Pin | Connection |
|---|---|
| Anode (+) | GPIO2 |
| Cathode (−) | 220Ω Resistor → GND |

---

## Code

```cpp
#include <DHT.h>

// ── Pin Definitions ──────────────────────────────────────────
#define DHT_PIN       4       // DHT11 DATA → GPIO4
#define PIR_PIN       27      // PIR OUT  → GPIO27
#define LED_PIN       2       // LED Anode → GPIO2
#define POT_PIN       34      // Potentiometer DATA → GPIO34 (ADC)

// ── DHT Setup ────────────────────────────────────────────────
#define DHT_TYPE DHT11
DHT dht(DHT_PIN, DHT_TYPE);

// ── Timing ───────────────────────────────────────────────────
unsigned long lastDHTRead    = 0;
const unsigned long DHT_INTERVAL = 2000;   // Read DHT every 2s

void setup() {
  Serial.begin(115200);

  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  // GPIO34 is input-only on ESP32, no pinMode needed for ADC
  // but set attenuation for 0–3.3 V range
  analogSetAttenuation(ADC_11db);   // full 0–3.3 V range → 0–4095

  dht.begin();

  Serial.println("=== Smart Home Monitor Started ===");
  Serial.println("Timestamp(ms) | Temp(°C) | Humidity(%) | Motion | PotValue");
  Serial.println("----------------------------------------------------------");
}

void loop() {
  unsigned long now = millis();

  // ── 1. PIR Motion Detection ──────────────────────────────
  bool motionDetected = digitalRead(PIR_PIN);
  digitalWrite(LED_PIN, motionDetected ? HIGH : LOW);

  // ── 2. Potentiometer Reading ─────────────────────────────
  int potValue = analogRead(POT_PIN);   // 0 – 4095

  // Map to voltage for reference (optional)
  float voltage = potValue * (3.3f / 4095.0f);

  // ── 3. DHT11 Reading (every 2 seconds) ───────────────────
  float temperature = NAN;
  float humidity    = NAN;

  if (now - lastDHTRead >= DHT_INTERVAL) {
    lastDHTRead = now;
    temperature = dht.readTemperature();   // °C
    humidity    = dht.readHumidity();

    if (isnan(temperature) || isnan(humidity)) {
      Serial.println("[DHT11] Read failed – check wiring!");
      temperature = -999;
      humidity    = -999;
    }
  }

  // ── 4. Serial Output ─────────────────────────────────────
  Serial.print("Time: ");
  Serial.print(now);
  Serial.print(" ms | Temp: ");

  if (temperature == -999) {
    Serial.print("ERR");
  } else if (!isnan(temperature)) {
    Serial.print(temperature, 1);
    Serial.print(" °C");
  } else {
    Serial.print("--");   // waiting for next DHT read
  }

  Serial.print(" | Humidity: ");
  if (humidity == -999) {
    Serial.print("ERR");
  } else if (!isnan(humidity)) {
    Serial.print(humidity, 1);
    Serial.print(" %");
  } else {
    Serial.print("--");
  }

  Serial.print(" | Motion: ");
  Serial.print(motionDetected ? "DETECTED" : "None");

  Serial.print(" | Pot: ");
  Serial.print(potValue);
  Serial.print(" (");
  Serial.print(voltage, 2);
  Serial.println(" V)");

  delay(200);   // poll PIR & pot at ~5 Hz
}
```

---

## How It Works

- **PIR Sensor** detects motion on GPIO27. When triggered, the LED on GPIO2 lights up instantly.
- - **Potentiometer** feeds an analog voltage into GPIO34 (ADC input-only pin), read as a 0–4095 value mapping to 0–3.3V.
  - - **DHT11** reports temperature (°C) and humidity (%) every 2 seconds via GPIO4 using a non-blocking timer.
    - - All sensor readings are printed to the **Serial Monitor** at 115200 baud for real-time tracking over USB or local network.
     
      - ---

      ## Dependencies

      Install the following libraries via **Arduino IDE → Library Manager**:

      - `DHT sensor library` by Adafruit
      - - `Adafruit Unified Sensor` (required by DHT library)
       
        - ---

        ## Serial Monitor Output Format

        ```
        Timestamp(ms) | Temp(°C) | Humidity(%) | Motion | PotValue
        ----------------------------------------------------------
        Time: 2000 ms | Temp: 28.0 °C | Humidity: 65.0 % | Motion: None | Pot: 2048 (1.65 V)
        Time: 2200 ms | Temp: -- | Humidity: -- | Motion: DETECTED | Pot: 4000 (3.22 V)
        ```
