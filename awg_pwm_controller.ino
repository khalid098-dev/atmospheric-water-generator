/*
 * Atmospheric Water Generator - Automatic PWM Controller
 * Author: Khalid, CUET - IEEE Student Branch
 * 
 * Description:
 *   Reads ambient temperature and humidity using a DHT22 sensor,
 *   then automatically adjusts PWM duty cycle to the Peltier module
 *   based on conditions for optimal water yield vs battery usage.
 * 
 * Hardware:
 *   - Arduino Nano / Uno
 *   - DHT22 temperature & humidity sensor
 *   - MOSFET (IRLZ44N or similar logic-level) for PWM output to Peltier
 *   - TEC1-12710 Peltier module
 *   - 12V SLA Battery
 * 
 * Pin Connections:
 *   DHT22 DATA  → D2
 *   MOSFET GATE → D9 (PWM-capable pin)
 *   GND         → GND
 *   VCC (5V)    → 5V (for DHT22)
 */

#include <DHT.h>

// ─── Pin Definitions ────────────────────────────────────────────────────────
#define DHT_PIN       2       // DHT22 data pin
#define DHT_TYPE      DHT22   // Sensor type
#define PWM_PIN       9       // PWM output to MOSFET gate (Peltier control)

// ─── Thresholds ─────────────────────────────────────────────────────────────
#define HUMIDITY_LOW      50.0   // Below this: Peltier OFF (not worth running)
#define HUMIDITY_MED      65.0   // Moderate humidity
#define HUMIDITY_HIGH     75.0   // High humidity

#define PWM_OFF           0      // Peltier OFF
#define PWM_LOW           128    // ~50% duty cycle  (~6W effective)
#define PWM_MED           178    // ~70% duty cycle  (~59W effective)
#define PWM_HIGH          204    // ~80% duty cycle  (~77W effective)
#define PWM_MAX           230    // ~90% duty cycle  (~97W effective)

// ─── Read Interval ──────────────────────────────────────────────────────────
#define READ_INTERVAL_MS  5000   // Read sensor every 5 seconds

// ─── Globals ────────────────────────────────────────────────────────────────
DHT dht(DHT_PIN, DHT_TYPE);
unsigned long lastReadTime = 0;

// ────────────────────────────────────────────────────────────────────────────
void setup() {
  Serial.begin(9600);
  pinMode(PWM_PIN, OUTPUT);
  analogWrite(PWM_PIN, PWM_OFF);  // Start with Peltier off
  dht.begin();

  Serial.println("=== AWG PWM Controller Started ===");
  Serial.println("Monitoring temperature and humidity...");
  delay(2000);  // Allow DHT22 to stabilize
}

// ────────────────────────────────────────────────────────────────────────────
void loop() {
  unsigned long now = millis();

  if (now - lastReadTime >= READ_INTERVAL_MS) {
    lastReadTime = now;

    float humidity    = dht.readHumidity();
    float temperature = dht.readTemperature();  // Celsius

    // Check for sensor read failure
    if (isnan(humidity) || isnan(temperature)) {
      Serial.println("[ERROR] DHT22 read failed. Keeping current PWM.");
      return;
    }

    // Compute dew point (Magnus formula approximation)
    float dewPoint = temperature - ((100.0 - humidity) / 5.0);

    Serial.print("[SENSOR] Temp: ");
    Serial.print(temperature, 1);
    Serial.print(" °C | Humidity: ");
    Serial.print(humidity, 1);
    Serial.print(" % RH | Dew Point: ");
    Serial.print(dewPoint, 1);
    Serial.println(" °C");

    // ─── PWM Decision Logic ─────────────────────────────────────────────
    int pwmValue;

    if (humidity < HUMIDITY_LOW) {
      pwmValue = PWM_OFF;
      Serial.println("[CONTROL] Humidity too low → Peltier OFF");
    }
    else if (humidity < HUMIDITY_MED) {
      pwmValue = PWM_LOW;
      Serial.println("[CONTROL] Low-moderate humidity → PWM 50%");
    }
    else if (humidity < HUMIDITY_HIGH) {
      pwmValue = PWM_MED;
      Serial.println("[CONTROL] Moderate humidity → PWM 70%");
    }
    else {
      // High humidity — check temperature to decide max vs high
      if (temperature > 28.0) {
        pwmValue = PWM_MAX;
        Serial.println("[CONTROL] High humidity + warm air → PWM 90%");
      } else {
        pwmValue = PWM_HIGH;
        Serial.println("[CONTROL] High humidity → PWM 80%");
      }
    }

    analogWrite(PWM_PIN, pwmValue);

    Serial.print("[PWM] Output: ");
    Serial.print(map(pwmValue, 0, 255, 0, 100));
    Serial.println("%");
    Serial.println("──────────────────────────────────────");
  }
}
