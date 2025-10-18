// =============================================================================
// FILE: MotorControl.h
// Motor control and safety management
// =============================================================================
#ifndef MOTOR_CONTROL_H
#define MOTOR_CONTROL_H

#include <Arduino.h>
#include "Config.h"

class MotorControl {
private:
  int pinIN1, pinIN2, pinENA;
  bool running;
  unsigned long startTime;
  int currentPWM;
  char direction;
  unsigned long targetRunTime;
  float currentLimit;
  
public:
  MotorControl(int in1, int in2, int ena) 
    : pinIN1(in1), pinIN2(in2), pinENA(ena),
      running(false), startTime(0), currentPWM(0), 
      direction(DIR_STOP), targetRunTime(0), 
      currentLimit(DEFAULT_CURRENT_LIMIT) {}
  
  void begin() {
    pinMode(pinIN1, OUTPUT);
    pinMode(pinIN2, OUTPUT);
    pinMode(pinENA, OUTPUT);
    stop();
  }
  
  void forward(int pwm, unsigned long duration = 0) {
    currentPWM = pwm;
    direction = DIR_FORWARD;
    running = true;
    startTime = millis();
    targetRunTime = duration;
    
    digitalWrite(pinIN1, HIGH);
    digitalWrite(pinIN2, LOW);
    analogWrite(pinENA, pwm);
    
    Serial.print("Motor FORWARD at PWM ");
    Serial.print(pwm);
    if (duration > 0) {
      Serial.print(" for ");
      Serial.print(duration);
      Serial.println(" ms");
    } else {
      Serial.println(" (manual stop required)");
    }
  }
  
  void reverse(int pwm, unsigned long duration = 0) {
    currentPWM = pwm;
    direction = DIR_REVERSE;
    running = true;
    startTime = millis();
    targetRunTime = duration;
    
    digitalWrite(pinIN1, LOW);
    digitalWrite(pinIN2, HIGH);
    analogWrite(pinENA, pwm);
    
    Serial.print("Motor REVERSE at PWM ");
    Serial.print(pwm);
    if (duration > 0) {
      Serial.print(" for ");
      Serial.print(duration);
      Serial.println(" ms");
    } else {
      Serial.println(" (manual stop required)");
    }
  }
  
  void stop() {
    digitalWrite(pinIN1, LOW);
    digitalWrite(pinIN2, LOW);
    analogWrite(pinENA, 0);
    running = false;
    direction = DIR_STOP;
    targetRunTime = 0;
  }
  
  void update(float current) {
    if (!running) return;
    
    unsigned long runtime = millis() - startTime;
    
    // Check if timed run is complete
    if (targetRunTime > 0 && runtime >= targetRunTime) {
      stop();
      Serial.println("\nTimed run complete - motor stopped");
      Serial.print("Final current: ");
      Serial.print(current, 3);
      Serial.println(" A");
      return;
    }
    
    // Safety: Current limit
    if (current > currentLimit) {
      stop();
      Serial.println("\n!!! STOPPED: Current limit exceeded !!!");
      Serial.print("Peak current: ");
      Serial.print(current, 3);
      Serial.print(" A (limit: ");
      Serial.print(currentLimit);
      Serial.println(" A)");
      return;
    }
    
    // Safety: Maximum runtime
    if (runtime > MAX_RUN_TIME) {
      stop();
      Serial.println("\n!!! STOPPED: Maximum run time (5s) !!!");
    }
  }
  
  void setCurrentLimit(float limit) {
    if (limit > 0 && limit <= 5.0) {
      currentLimit = limit;
      Serial.print("Current limit set to: ");
      Serial.print(currentLimit);
      Serial.println(" A");
    } else {
      Serial.println("ERROR: Limit must be 0.1 - 5.0 A");
    }
  }
  
  // Getters
  bool isRunning() const { return running; }
  int getPWM() const { return currentPWM; }
  char getDirection() const { return direction; }
  unsigned long getRuntime() const { return running ? millis() - startTime : 0; }
  float getCurrentLimit() const { return currentLimit; }
  
  void printStatus() {
    Serial.println("\n===== MOTOR STATUS =====");
    Serial.print("State: ");
    Serial.println(running ? "RUNNING" : "STOPPED");
    
    if (running) {
      Serial.print("  Direction: ");
      Serial.println(direction);
      Serial.print("  PWM: ");
      Serial.println(currentPWM);
      Serial.print("  Runtime: ");
      Serial.print(getRuntime());
      Serial.println(" ms");
    }
    
    Serial.print("Current limit: ");
    Serial.print(currentLimit);
    Serial.println(" A");
    Serial.println("========================\n");
  }
};

#endif


