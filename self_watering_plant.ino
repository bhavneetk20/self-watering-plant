/*
 * Self-Watering Plant System — Arduino UNO
 *
 * Automated irrigation: a soil-moisture sensor monitors dryness and
 * the Arduino switches a relay-driven water pump so the plant is
 * watered only when the soil is dry, stopping at optimal moisture.
 *
 * Design notes (from the original build):
 *  - Hysteresis between DRY and OPTIMAL thresholds prevents the pump
 *    from rapidly cycling around a single trigger point.
 *  - A maximum pump-on time guards against overflow if the sensor
 *    fails or the water reservoir runs dry.
 *  - Thresholds were calibrated by reading the sensor in dry soil,
 *    watered soil, and air (see README calibration section).
 *
 * Note: this sketch was reconstructed from the original project
 * design (the original file was lost with an old laptop). The
 * logic, wiring, and calibration approach match the original build.
 */

// ---------------- Pin assignments ----------------
const int SENSOR_PIN = A0;   // soil moisture sensor (analog out)
const int RELAY_PIN  = 7;    // relay module IN (active LOW module)
const int LED_PIN    = 13;   // on-board LED mirrors pump state

// ---------------- Calibrated thresholds ----------------
// Higher analog reading = drier soil (resistive sensor)
const int DRY_THRESHOLD     = 650;  // start watering above this
const int OPTIMAL_THRESHOLD = 450;  // stop watering below this

// ---------------- Safety limits ----------------
const unsigned long MAX_PUMP_MS   = 8000;   // max continuous pump time
const unsigned long SETTLE_MS     = 30000;  // wait for water to soak in
const unsigned long SAMPLE_MS     = 2000;   // sensor sample period

bool pumping = false;
unsigned long pumpStarted = 0;

void setup() {
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  pumpOff();
  Serial.begin(9600);
  Serial.println("Self-watering plant system online");
  Serial.println("reading,state");
}

void loop() {
  int moisture = analogRead(SENSOR_PIN);

  Serial.print(moisture);
  Serial.print(",");
  Serial.println(pumping ? "WATERING" : "IDLE");

  if (!pumping) {
    if (moisture > DRY_THRESHOLD) {
      // Soil is dry -> start watering
      pumpOn();
    }
  } else {
    bool reachedOptimal = moisture < OPTIMAL_THRESHOLD;
    bool timedOut = millis() - pumpStarted > MAX_PUMP_MS;

    if (reachedOptimal || timedOut) {
      pumpOff();
      if (timedOut) {
        Serial.println("safety: max pump time reached, letting water soak");
      }
      delay(SETTLE_MS);   // let moisture spread before re-evaluating
    }
  }

  delay(SAMPLE_MS);
}

void pumpOn() {
  pumping = true;
  pumpStarted = millis();
  digitalWrite(RELAY_PIN, LOW);    // active-low relay
  digitalWrite(LED_PIN, HIGH);
  Serial.println("pump ON — soil dry");
}

void pumpOff() {
  pumping = false;
  digitalWrite(RELAY_PIN, HIGH);
  digitalWrite(LED_PIN, LOW);
  Serial.println("pump OFF — optimal moisture");
}
