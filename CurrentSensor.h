// =============================================================================
// FILE: CurrentSensor.h
// Current sensor reading and filtering
// =============================================================================
#ifndef CURRENT_SENSOR_H
#define CURRENT_SENSOR_H

#include <Arduino.h>
#include "Config.h"

class CurrentSensor {
private:
  int pin;
  float buffer[CURRENT_SAMPLES];
  int bufferIndex;
  float lastReading;
  float zeroOffset;  // Calibrated zero point
  
  float readRaw() {
    int rawValue = analogRead(pin);
    float voltage = (rawValue * ADC_VREF) / ADC_RESOLUTION;
    float current = (voltage - zeroOffset) / ACS712_SENSITIVITY;
    return current;
  }
  
public:
  CurrentSensor(int sensorPin) : pin(sensorPin), bufferIndex(0), lastReading(0), zeroOffset(ACS712_ZERO_VOLTAGE) {
    for (int i = 0; i < CURRENT_SAMPLES; i++) {
      buffer[i] = 0;
    }
  }
  
  void begin() {
    
    pinMode(pin, INPUT);
    delay(100);  // Let ADC stabilize
    calibrate();  // Auto-calibrate zero point
  }
  
  void calibrate() {
    Serial.println("\n=== Calibrating Current Sensor ===");
    Serial.println("Make sure motor is OFF and no load connected!");
    delay(2000);
    
    // Take many samples to find true zero
    float voltageSum = 0;
    const int samples = 100;
    
    for (int i = 0; i < samples; i++) {
      int rawValue = analogRead(pin);
      float voltage = (rawValue * ADC_VREF) / ADC_RESOLUTION;
      voltageSum += voltage;
      
      if (i % 10 == 0) {
        Serial.print(".");
      }
      delay(10);
    }
    
    zeroOffset = voltageSum / samples;
    
    Serial.println();
    Serial.print("Calibration complete!");
    Serial.print("\n  Zero voltage: ");
    Serial.print(zeroOffset, 4);
    Serial.println(" V");
    Serial.print("  Expected: ~");
    Serial.print(ACS712_ZERO_VOLTAGE);
    Serial.println(" V");
    
    // Pre-fill buffer with calibrated readings
    for (int i = 0; i < CURRENT_SAMPLES; i++) {
      buffer[i] = readRaw();
      delay(10);
    }
    
    Serial.print("  Idle current: ");
    float idle = 0;
    for (int i = 0; i < CURRENT_SAMPLES; i++) {
      idle += buffer[i];
    }
    Serial.print(idle / CURRENT_SAMPLES, 3);
    Serial.println(" A");
    Serial.println("================================\n");
  }
  
  float update() {
    buffer[bufferIndex] = readRaw();
    bufferIndex = (bufferIndex + 1) % CURRENT_SAMPLES;
    
    float sum = 0;
    for (int i = 0; i < CURRENT_SAMPLES; i++) {
      sum += buffer[i];
    }
    lastReading = sum / CURRENT_SAMPLES;
    return lastReading;
  }
  
  float readFiltered() {
    return lastReading;
  }
  
  void printDetailed() {
    Serial.println("\n=== Current Sensor Diagnostics ===");
    
    // Raw ADC readings
    Serial.println("\n1. Raw ADC values (10 samples):");
    int rawSum = 0;
    for (int i = 0; i < 10; i++) {
      int raw = analogRead(pin);
      rawSum += raw;
      Serial.print("  ");
      Serial.print(i + 1);
      Serial.print(": ");
      Serial.print(raw);
      Serial.print(" (");
      Serial.print((raw * ADC_VREF) / ADC_RESOLUTION, 4);
      Serial.println(" V)");
      delay(50);
    }
    float avgRaw = rawSum / 10.0;
    float avgVoltage = (avgRaw * ADC_VREF) / ADC_RESOLUTION;
    
    Serial.print("\nAverage ADC: ");
    Serial.print(avgRaw, 1);
    Serial.print(" → ");
    Serial.print(avgVoltage, 4);
    Serial.println(" V");
    
    // Current calculations
    Serial.println("\n2. Current readings (20 samples):");
    float sum = 0, minVal = 999, maxVal = -999;
    
    for (int i = 0; i < 20; i++) {
      float current = readRaw();
      sum += current;
      if (current < minVal) minVal = current;
      if (current > maxVal) maxVal = current;
      
      Serial.print("  ");
      Serial.print(i + 1);
      Serial.print(": ");
      Serial.print(current, 3);
      Serial.println(" A");
      delay(50);
    }
    
    Serial.println("\n3. Summary:");
    Serial.print("  Average: "); Serial.print(sum / 20, 3); Serial.println(" A");
    Serial.print("  Min: "); Serial.print(minVal, 3); Serial.println(" A");
    Serial.print("  Max: "); Serial.print(maxVal, 3); Serial.println(" A");
    Serial.print("  Noise range: "); Serial.print((maxVal - minVal) * 1000, 1); Serial.println(" mA");
    Serial.print("  Filtered: "); Serial.print(readFiltered(), 3); Serial.println(" A");
    
    Serial.println("\n4. Configuration:");
    Serial.print("  Zero offset: "); Serial.print(zeroOffset, 4); Serial.println(" V");
    Serial.print("  Sensitivity: "); Serial.print(ACS712_SENSITIVITY, 3); Serial.println(" V/A");
    Serial.print("  ADC Resolution: "); Serial.print(ADC_RESOLUTION); Serial.println(" bits");
    Serial.print("  Reference: "); Serial.print(ADC_VREF); Serial.println(" V");
    Serial.println("==================================\n");
  }
  
  // Manual recalibration command
  void recalibrate() {
    calibrate();
  }
  
  // Get diagnostics
  float getZeroVoltage() const { return zeroOffset; }
  int getRawADC() const { return analogRead(pin); }
};  

#endif


