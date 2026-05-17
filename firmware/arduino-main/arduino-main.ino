#include "HX711.h"

// Pin configuration for HX711 (Load Cell)
const int LOADCELL_DOUT_PIN = A0;
const int LOADCELL_SCK_PIN = A1;

HX711 scale;

// Calibration factor (Aapko apne load cell ke hisab se ise adjust karna hoga)
float calibration_factor = 420.0; 

// IV Bottle Weights (in grams)
const float FULL_BOTTLE_WEIGHT = 500.0; 
const float EMPTY_BOTTLE_WEIGHT = 50.0;  // Empty bottle + hanger weight
const float CRITICAL_THRESHOLD = 95.0;   // ~10% fluid remaining level

void setup() {
  Serial.begin(9600); // ESP8266 ke sath baat karne ke liye
  
  scale.begin(LOADCELL_DOUT_PIN, LOADCELL_SCK_PIN);
  scale.set_scale(calibration_factor);
  scale.tare(); // Zero reset manually baseline setup
}

void loop() {
  // 1. Read weight from load cell
  float current_weight = getWeightData();
  
  // 2. Calculate remaining percentage
  float fluid_weight = current_weight - EMPTY_BOTTLE_WEIGHT;
  if (fluid_weight < 0) fluid_weight = 0;
  float remaining_percentage = (fluid_weight / (FULL_BOTTLE_WEIGHT - EMPTY_BOTTLE_WEIGHT)) * 100.0;

  // 3. Check threshold and send data to ESP8266
  sendTelemetry(remaining_percentage);
  
  delay(2000); // Har 2 second me check karega
}

// Function to get clean reading from Load Cell
float getWeightData() {
  if (scale.is_ready()) {
    return scale.get_units(5); // 5 readings ka average lega
  } else {
    return 0.0;
  }
}

// Function to transmit data via Serial to ESP8266
void sendTelemetry(float percentage) {
  // Format: "LEVEL:percentage" or "ALERT:CRITICAL"
  Serial.print("LEVEL:");
  Serial.println(percentage, 1); // e.g., LEVEL:45.2
  
  if (percentage <= 10.0) {
    Serial.println("ALERT:CRITICAL"); // Critical threshold breached alert
  }
}