// =============================================================================
// FILE: Config.h
// All configuration constants and global settings
// =============================================================================
#ifndef CONFIG_H
#define CONFIG_H

// ===== PIN CONFIGURATION =====
const int MOTOR_IN1 = 5;        // L298N IN1
const int MOTOR_IN2 = 6;        // L298N IN2
const int MOTOR_ENA = 9;        // L298N ENA (PWM)
const int CURRENT_SENSOR_PIN = A0;  // ACS712 output

// ===== CURRENT SENSOR CALIBRATION (ACS712) =====
const float ACS712_ZERO_VOLTAGE = 2.5;  // Voltage at 0A
const float ACS712_SENSITIVITY = 0.1;   // 100mV per Amp (20A version)
const float ADC_VREF = 5.0;             // Arduino reference voltage
const int ADC_RESOLUTION = 16384;       // 14-bit ADC on R4 WiFi (2^14)
const int CURRENT_SAMPLES = 5;          // Samples for moving average

// ===== SAFETY LIMITS =====
const float DEFAULT_CURRENT_LIMIT = 3.0;    // Default max current (Amps)
const unsigned long MAX_RUN_TIME = 5000;    // Max continuous run time (ms)
const int MAX_PWM = 255;                    // Maximum PWM value

// ===== DATA LOGGING =====
const unsigned long DEFAULT_LOG_INTERVAL = 50;  // Default log interval (ms)

// ===== MOTOR DIRECTIONS =====
const char DIR_FORWARD = 'F';
const char DIR_REVERSE = 'R';
const char DIR_STOP = 'S';

#endif

