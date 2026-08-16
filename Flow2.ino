/*
  Water Leak Monitor - Dual Flow Sensor
  --------------------------------------
  Reads flow rate at two points in a pipe (upstream and downstream)
  and raises an alert if downstream flow drops well below upstream
  flow, which would indicate a leak between the two sensors.

*/

// ---------- Pin assignments (do not change on Uno - only 2 & 3 support interrupts) ----------
const int flowSensor1Pin = 2;   // Upstream sensor  -> INT0
const int flowSensor2Pin = 3;   // Downstream sensor -> INT1
const int alertPin       = 13;  // LED or buzzer for alert

// ---------- Calibration ----------
// YF-S201 typical: ~7.5 pulses per second per (L/min)
const float calibrationFactor = 7.5;

// ---------- Leak detection threshold ----------
// If downstream flow falls below this fraction of upstream flow,
// treat it as a possible leak. 0.9 = downstream < 90% of upstream.
const float leakThresholdRatio = 0.9;

// Minimum upstream flow required before we even bother checking for
// a leak - avoids false alerts when the whole line is just idle/off.
const float minFlowToCheck = 1.0; // L/min

// ---------- Pulse counters (set inside ISRs, so must be volatile) ----------
volatile unsigned long flow1Pulses = 0;
volatile unsigned long flow2Pulses = 0;

unsigned long lastCalcTime = 0;
const unsigned long calcInterval = 1000; // measure once per second

void countFlow1() {
  flow1Pulses++;
}

void countFlow2() {
  flow2Pulses++;
}

void setup() {
  Serial.begin(9600);

  pinMode(flowSensor1Pin, INPUT_PULLUP);
  pinMode(flowSensor2Pin, INPUT_PULLUP);
  pinMode(alertPin, OUTPUT);
  digitalWrite(alertPin, LOW);

  attachInterrupt(digitalPinToInterrupt(flowSensor1Pin), countFlow1, RISING);
  attachInterrupt(digitalPinToInterrupt(flowSensor2Pin), countFlow2, RISING);

  lastCalcTime = millis();

  Serial.println("Water leak monitor starting...");
}

void loop() {
  unsigned long now = millis();

  if (now - lastCalcTime >= calcInterval) {
    // Snapshot and reset pulse counts atomically (interrupts briefly off)
    noInterrupts();
    unsigned long pulses1 = flow1Pulses;
    unsigned long pulses2 = flow2Pulses;
    flow1Pulses = 0;
    flow2Pulses = 0;
    interrupts();

    float elapsedSeconds = (now - lastCalcTime) / 1000.0;
    lastCalcTime = now;

    // Pulses per second -> L/min, using calibration factor
    float flowRate1 = (pulses1 / elapsedSeconds) / calibrationFactor; // upstream
    float flowRate2 = (pulses2 / elapsedSeconds) / calibrationFactor; // downstream
      bool possibleLeak = false;
      if (flowRate1 >= minFlowToCheck && flowRate2 < (flowRate1 * leakThresholdRatio)) {
        possibleLeak = true;
      }

      if (possibleLeak) {
        digitalWrite(alertPin, HIGH);
      } else {
        digitalWrite(alertPin, LOW);
      }

      // Emit structured JSON telemetry (one JSON object per line)
      Serial.print("{");
      Serial.print("\"ts\":"); Serial.print(now);
      Serial.print(",\"flow_up\":"); Serial.print(flowRate1, 3);
      Serial.print(",\"flow_down\":"); Serial.print(flowRate2, 3);
      Serial.print(",\"alert\":"); Serial.print(possibleLeak ? "true" : "false");
      Serial.println("}");
  }
}
