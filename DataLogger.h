// =============================================================================
// FILE: DataLogger.h
// CSV data logging functionality
// =============================================================================
#ifndef DATA_LOGGER_H
#define DATA_LOGGER_H

#include <Arduino.h>
#include "Config.h"
#include "MotorControl.h"

class DataLogger {
private:
  bool enabled;
  unsigned long interval;
  unsigned long lastLogTime;
  
public:
  DataLogger() : enabled(false), interval(DEFAULT_LOG_INTERVAL), lastLogTime(0) {}
  
  void enable() {
    enabled = true;
    printHeader();
    Serial.println("Data logging ENABLED");
  }
  
  void disable() {
    enabled = false;
    Serial.println("Data logging DISABLED");
  }
  
  void setInterval(unsigned long ms) {
    if (ms >= 10 && ms <= 1000) {
      interval = ms;
      Serial.print("Log interval set to: ");
      Serial.print(interval);
      Serial.println(" ms");
    } else {
      Serial.println("ERROR: Interval must be 10-1000 ms");
    }
  }
  
  void update(float current, MotorControl& motor) {
    if (!enabled) return;
    if (millis() - lastLogTime < interval) return;
    
    logData(current, motor);
    lastLogTime = millis();
  }
  
  bool isEnabled() const { return enabled; }
  unsigned long getInterval() const { return interval; }
  
private:
  void printHeader() {
    Serial.println("\n--- DATA LOG START ---");
    Serial.println("timestamp_ms,pwm,current_A,direction,motor_running");
  }
  
  void logData(float current, MotorControl& motor) {
    Serial.print(millis());
    Serial.print(',');
    Serial.print(motor.getPWM());
    Serial.print(',');
    Serial.print(current, 4);
    Serial.print(',');
    Serial.print(motor.getDirection());
    Serial.print(',');
    Serial.println(motor.isRunning() ? '1' : '0');
  }
};

#endif


