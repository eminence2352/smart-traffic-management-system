#include <Arduino.h>

/*
 * BUP Digital System Design Lab Project
 * Smart 4-Way Traffic Controller - Priority Logic
 *
 * This code acts as the smart brain alongside the hardware timer.
 * It reads 4 IR sensors. If exactly 1 sensor detects a vehicle,
 * it sends a HIGH signal to the MUX Select line and outputs a 2-bit lane address.
 */

// Input Pins (From IR Sensors)
const int sensorNorth = 2;
const int sensorEast = 3;
const int sensorSouth = 4;
const int sensorWest = 5;

// Output Pins (To 74HC157 MUX)
const int muxSelect = 8; // HIGH = Override (Arduino controls), LOW = Timer controls
const int bitA = 9;      // LSB of lane address
const int bitB = 10;     // MSB of lane address

void setup() {
  // Configure sensor pins as inputs
  pinMode(sensorNorth, INPUT);
  pinMode(sensorEast, INPUT);
  pinMode(sensorSouth, INPUT);
  pinMode(sensorWest, INPUT);

  // Configure MUX control pins as outputs
  pinMode(muxSelect, OUTPUT);
  pinMode(bitA, OUTPUT);
  pinMode(bitB, OUTPUT);

  // For debugging via laptop
  Serial.begin(9600);
}

void loop() {
  // Most common IR obstacle sensors output LOW when an object is detected.
  // Invert readings so detected car = 1.
  int n = !digitalRead(sensorNorth);
  int e = !digitalRead(sensorEast);
  int s = !digitalRead(sensorSouth);
  int w = !digitalRead(sensorWest);

  // Count active sensors
  int activeCount = n + e + s + w;

  if (activeCount == 1) {
    // Exactly one car waiting -> override timer
    digitalWrite(muxSelect, HIGH);

    if (n == 1) {
      digitalWrite(bitA, LOW);  // 0
      digitalWrite(bitB, LOW);  // 0
      Serial.println("Override: North Lane Priority (00)");
    }
    else if (e == 1) {
      digitalWrite(bitA, HIGH); // 1
      digitalWrite(bitB, LOW);  // 0
      Serial.println("Override: East Lane Priority (01)");
    }
    else if (s == 1) {
      digitalWrite(bitA, LOW);  // 0
      digitalWrite(bitB, HIGH); // 1
      Serial.println("Override: South Lane Priority (10)");
    }
    else if (w == 1) {
      digitalWrite(bitA, HIGH); // 1
      digitalWrite(bitB, HIGH); // 1
      Serial.println("Override: West Lane Priority (11)");
    }
  }
  else {
    // 0 cars, or 2+ cars waiting -> return control to hardware timer
    digitalWrite(muxSelect, LOW);

    // Keep lines clean though MUX ignores B-side when select is LOW
    digitalWrite(bitA, LOW);
    digitalWrite(bitB, LOW);
    Serial.println("Timer Mode: MUX Select is LOW");
  }

  // Small delay for stability
  delay(100);
}
