// =============================================================================
// FILE: Billy_Mouth.ino
// Main program file for Arduino R4 WiFi
// =============================================================================

#include "Config.h"
#include "CurrentSensor.h"
#include "MotorControl.h"
#include "CommandProcessor.h"
#include "DataLogger.h"

// Global objects
CurrentSensor currentSensor(CURRENT_SENSOR_PIN);
MotorControl motor(MOTOR_IN1, MOTOR_IN2, MOTOR_ENA);
CommandProcessor commandProcessor;
DataLogger dataLogger;

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 3000); // Wait for serial with timeout
  
  // Initialize modules
  currentSensor.begin();
  motor.begin();
  
  delay(1000);
  
  Serial.println("\n===========================================");
  Serial.println("FISH MOUTH - Stage 1: Characterization");
  Serial.println("Arduino R4 WiFi - Modular Version");
  Serial.println("===========================================");
  Serial.println("Purpose: Find current limits & identify positions");
  
  commandProcessor.printHelp();
  
  delay(500);
  Serial.print("\nIdle current (averaged): ");
  Serial.print(currentSensor.readFiltered(), 3);
  Serial.println(" A\n");
  Serial.println("Ready for commands!");
}

void loop() {
  // Update current reading
  float current = currentSensor.update();
  
  // Process serial commands
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    cmd.toUpperCase();
    commandProcessor.process(cmd, motor, currentSensor, dataLogger);
  }
  
  // Data logging
  dataLogger.update(current, motor);
  
  // Motor safety checks
  motor.update(current);
  
  delay(10);
}
