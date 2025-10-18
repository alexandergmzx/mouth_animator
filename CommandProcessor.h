// =============================================================================
// FILE: CommandProcessor.h
// Serial command parsing and execution
// =============================================================================
#ifndef COMMAND_PROCESSOR_H
#define COMMAND_PROCESSOR_H

#include <Arduino.h>
#include "Config.h"
#include "MotorControl.h"
#include "CurrentSensor.h"
#include "DataLogger.h"

class CommandProcessor {
public:
  void process(String cmd, MotorControl& motor, CurrentSensor& sensor, DataLogger& logger) {
    Serial.print("\n> "); Serial.println(cmd);
    
    if (cmd == "HELP" || cmd == "H") {
      printHelp();
    }
    else if (cmd == "STOP" || cmd == "S") {
      motor.stop();
      Serial.println("Motor stopped");
    }
    else if (cmd == "CURRENT" || cmd == "C") {
      sensor.printDetailed();
    }
    else if (cmd == "CALIBRATE" || cmd == "CAL") {
      sensor.recalibrate();
    }
    else if (cmd.startsWith("FWD")) {
      handleMovement(cmd, motor, true);
    }
    else if (cmd.startsWith("REV")) {
      handleMovement(cmd, motor, false);
    }
    else if (cmd == "LOG ON") {
      logger.enable();
    }
    else if (cmd == "LOG OFF") {
      logger.disable();
    }
    else if (cmd.startsWith("LIMIT")) {
      handleLimit(cmd, motor);
    }
    else if (cmd.startsWith("INTERVAL")) {
      handleInterval(cmd, logger);
    }
    else if (cmd == "STATUS") {
      printStatus(motor, sensor, logger);
    }
    else {
      Serial.println("Unknown command. Type HELP");
    }
  }
  
  void printHelp() {
    Serial.println("\n===== COMMANDS =====");
    Serial.println("Movement:");
    Serial.println("  FWD <pwm> [ms]  - Forward, e.g. FWD 150 or FWD 200 500");
    Serial.println("  REV <pwm> [ms]  - Reverse, e.g. REV 150 or REV 200 300");
    Serial.println("  STOP or S       - Stop motor");
    Serial.println();
    Serial.println("Testing:");
    Serial.println("  CURRENT or C    - Detailed current diagnostics");
    Serial.println("  CALIBRATE       - Recalibrate current sensor zero");
    Serial.println("  STATUS          - System status");
    Serial.println();
    Serial.println("Config:");
    Serial.println("  LIMIT <amps>    - Set current limit (e.g. LIMIT 2.5)");
    Serial.println("  INTERVAL <ms>   - Set log interval (e.g. INTERVAL 100)");
    Serial.println();
    Serial.println("Logging:");
    Serial.println("  LOG ON          - Start CSV logging");
    Serial.println("  LOG OFF         - Stop logging");
    Serial.println();
    Serial.println("Notes:");
    Serial.println("  - PWM: 0-255");
    Serial.println("  - Duration optional");
    Serial.println("  - Max runtime: 5000 ms");
    Serial.println("====================\n");
  }
  
private:
  void handleMovement(String cmd, MotorControl& motor, bool forward) {
    int firstSpace = cmd.indexOf(' ');
    if (firstSpace == -1) {
      Serial.println("ERROR: Specify PWM (e.g., FWD 150 or FWD 150 500)");
      return;
    }
    
    String params = cmd.substring(firstSpace + 1);
    int secondSpace = params.indexOf(' ');
    
    int pwm;
    unsigned long duration = 0;
    
    if (secondSpace == -1) {
      pwm = params.toInt();
    } else {
      pwm = params.substring(0, secondSpace).toInt();
      duration = params.substring(secondSpace + 1).toInt();
    }
    
    if (pwm < 0 || pwm > MAX_PWM) {
      Serial.print("ERROR: PWM must be 0-");
      Serial.println(MAX_PWM);
      return;
    }
    
    if (forward) {
      motor.forward(pwm, duration);
    } else {
      motor.reverse(pwm, duration);
    }
  }
  
  void handleLimit(String cmd, MotorControl& motor) {
    int spaceIndex = cmd.indexOf(' ');
    if (spaceIndex == -1) {
      Serial.print("Current limit: ");
      Serial.print(motor.getCurrentLimit());
      Serial.println(" A");
      return;
    }
    
    float newLimit = cmd.substring(spaceIndex + 1).toFloat();
    motor.setCurrentLimit(newLimit);
  }
  
  void handleInterval(String cmd, DataLogger& logger) {
    int spaceIndex = cmd.indexOf(' ');
    if (spaceIndex == -1) {
      Serial.print("Log interval: ");
      Serial.print(logger.getInterval());
      Serial.println(" ms");
      return;
    }
    
    unsigned long newInterval = cmd.substring(spaceIndex + 1).toInt();
    logger.setInterval(newInterval);
  }
  
  void printStatus(MotorControl& motor, CurrentSensor& sensor, DataLogger& logger) {
    Serial.println("\n===== SYSTEM STATUS =====");
    
    // Motor status
    Serial.print("Motor: ");
    Serial.print(motor.isRunning() ? "RUNNING" : "STOPPED");
    if (motor.isRunning()) {
      Serial.print(" (");
      Serial.print(motor.getDirection());
      Serial.print(", PWM ");
      Serial.print(motor.getPWM());
      Serial.print(", ");
      Serial.print(motor.getRuntime());
      Serial.print(" ms)");
    }
    Serial.println();
    
    // Current
    Serial.print("Current: ");
    Serial.print(sensor.readFiltered(), 3);
    Serial.println(" A");
    
    Serial.print("Current limit: ");
    Serial.print(motor.getCurrentLimit());
    Serial.println(" A");
    
    // Logger
    Serial.print("Data logging: ");
    Serial.println(logger.isEnabled() ? "ON" : "OFF");
    if (logger.isEnabled()) {
      Serial.print("  Interval: ");
      Serial.print(logger.getInterval());
      Serial.println(" ms");
    }
    
    Serial.println("=========================\n");
  }
};

#endif
