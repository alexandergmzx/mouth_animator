// =============================================================================
// FILE: MouthAnimator.h
// Spanish phoneme-based mouth animation engine
// =============================================================================
#ifndef MOUTH_ANIMATOR_H
#define MOUTH_ANIMATOR_H

#include <Arduino.h>
#include "Config.h"
#include "MotorControl.h"

// Movement step structure
struct MovementStep {
  int targetPosition;  // 0-3
  unsigned long duration;  // milliseconds
};

// Position definitions with PWM and timing
struct PositionConfig {
  int pwm;
  unsigned long time_ms;
};

class MouthAnimator {
private:
  MotorControl* motor;
  
  // Position configurations (from your calibration)
  PositionConfig positions[4] = {
    {0, 0},        // Position 0: Closed
    {255, 20},     // Position 1: Slight open
    {255, 80},     // Position 2: Medium open
    {255, 200}     // Position 3: Wide open
  };
  
  // Movement sequence buffer
  static const int MAX_SEQUENCE_LENGTH = 200;
  MovementStep sequence[MAX_SEQUENCE_LENGTH];
  int sequenceLength;
  int currentStep;
  
  // Animation state
  bool animating;
  unsigned long stepStartTime;
  int currentPosition;
  
  // Speed multiplier for exaggeration
  float speedMultiplier;
  
public:
  MouthAnimator(MotorControl* motorController) 
    : motor(motorController), sequenceLength(0), currentStep(0),
      animating(false), currentPosition(0), speedMultiplier(1.0) {}
  
  // Set speed (1.0 = normal, 1.5 = faster, 0.7 = slower)
  void setSpeed(float multiplier) {
    speedMultiplier = multiplier;
    Serial.print("Animation speed set to: ");
    Serial.println(speedMultiplier);
  }
  
  // Convert Spanish text to movement sequence
  void setText(String text) {
    text.toUpperCase();
    text.trim();
    
    if (text.length() == 0) {
      Serial.println("ERROR: Empty text");
      return;
    }
    
    Serial.print("Parsing text: \"");
    Serial.print(text);
    Serial.println("\"");
    
    sequenceLength = 0;
    currentStep = 0;
    currentPosition = 0;
    
    // Parse text into phoneme sequence
    for (unsigned int i = 0; i < text.length() && sequenceLength < MAX_SEQUENCE_LENGTH - 1; i++) {
      char c = text.charAt(i);
      
      // Handle special two-character phonemes
      if (i < text.length() - 1) {
        char next = text.charAt(i + 1);
        
        // CH
        if (c == 'C' && next == 'H') {
          addExplosive(2, 100);  // CH: medium snap
          i++; // Skip next char
          continue;
        }
        // LL
        if (c == 'L' && next == 'L') {
          addSustained(2, 80);  // LL: medium sustained
          i++;
          continue;
        }
        // RR (trilled R)
        if (c == 'R' && next == 'R') {
          addFlutter(2, 120);  // RR: flutter effect
          i++;
          continue;
        }
      }
      
      // Single character phonemes
      parseCharacter(c);
    }
    
    // Always end closed
    addMovement(0, 100);
    
    Serial.print("Generated ");
    Serial.print(sequenceLength);
    Serial.println(" movement steps");
    
    printSequence();
  }
  
  // Start animation playback
  void play() {
    if (sequenceLength == 0) {
      Serial.println("ERROR: No animation loaded. Use SAY command first.");
      return;
    }
    
    animating = true;
    currentStep = 0;
    currentPosition = 0;
    stepStartTime = millis();
    
    Serial.println("Animation started!");
    executeCurrentStep();
  }
  
  // Stop animation
  void stop() {
    animating = false;
    motor->stop();
    Serial.println("Animation stopped");
  }
  
  // Update animation (call in loop)
  void update() {
    if (!animating) return;
    
    unsigned long elapsed = millis() - stepStartTime;
    unsigned long stepDuration = sequence[currentStep].duration / speedMultiplier;
    
    if (elapsed >= stepDuration) {
      currentStep++;
      
      if (currentStep >= sequenceLength) {
        // Animation complete
        animating = false;
        motor->stop();
        Serial.println("Animation complete!");
        return;
      }
      
      stepStartTime = millis();
      executeCurrentStep();
    }
  }
  
  bool isAnimating() const { return animating; }
  
  void printSequence() {
    Serial.println("\n=== Movement Sequence ===");
    for (int i = 0; i < sequenceLength; i++) {
      Serial.print(i);
      Serial.print(": Pos ");
      Serial.print(sequence[i].targetPosition);
      Serial.print(" for ");
      Serial.print(sequence[i].duration);
      Serial.println(" ms");
    }
    Serial.println("=========================\n");
  }
  
private:
  void parseCharacter(char c) {
    switch (c) {
      // VOWELS
      case 'A':
        addSustained(3, 200);  // Wide open
        break;
      case 'E':
        addSustained(2, 150);  // Medium
        break;
      case 'I':
        addSustained(1, 120);  // Narrow
        break;
      case 'O':
        addSustained(3, 180);  // Wide round
        break;
      case 'U':
        addSustained(1, 120);  // Small round
        break;
      
      // BILABIAL CONSONANTS (explosive)
      case 'P':
      case 'B':
      case 'M':
        addExplosive(3, 80);  // Big snap
        break;
      
      // DENTAL/ALVEOLAR (quick tap)
      case 'T':
      case 'D':
        addExplosive(2, 60);  // Quick tap
        break;
      
      // FRICATIVES (sustained narrow)
      case 'S':
      case 'Z':
      case 'F':
        addSustained(1, 80);  // Hiss
        break;
      
      // NASALS/LIQUIDS (sustained medium)
      case 'N':
      case 'L':
      case 'R':  // Single R
        addSustained(2, 100);
        break;
      
      // VELAR (sharp closure)
      case 'K':
      case 'Q':
      case 'G':
        addExplosive(2, 70);
        break;
      
      // SPECIAL
      case 'J':  // Jota (fricative)
      case 'X':
        addSustained(1, 90);
        break;
      
      case 'C':  // Context-dependent, default to K sound
        addExplosive(2, 70);
        break;
      
      case 'V':  // Same as B in Spanish
        addExplosive(3, 80);
        break;
      
      case 'Y':
        addSustained(2, 80);
        break;
      
      // SPECIAL CHARACTERS
      case ' ':
      case ',':
      case '.':
      case '!':
      case '?':
        addMovement(0, 150);  // Pause
        break;
      
      // Accented vowels
      case 'Á':
        addSustained(3, 220);  // Emphasized A
        break;
      case 'É':
        addSustained(2, 170);
        break;
      case 'Í':
        addSustained(1, 140);
        break;
      case 'Ó':
        addSustained(3, 200);
        break;
      case 'Ú':
      case 'Ü':
        addSustained(1, 140);
        break;
      
      default:
        // Ignore unknown characters
        break;
    }
  }
  
  // Add simple movement
  void addMovement(int position, unsigned long duration) {
    if (sequenceLength >= MAX_SEQUENCE_LENGTH) return;
    
    sequence[sequenceLength].targetPosition = position;
    sequence[sequenceLength].duration = duration;
    sequenceLength++;
  }
  
  // Add sustained position (vowels, fricatives)
  void addSustained(int position, unsigned long duration) {
    addMovement(position, duration);
  }
  
  // Add explosive movement (consonants: closed -> open -> closed)
  void addExplosive(int maxPosition, unsigned long totalDuration) {
    unsigned long closeDuration = totalDuration * 0.2;  // 20% closing
    unsigned long openDuration = totalDuration * 0.3;   // 30% opening
    unsigned long holdDuration = totalDuration * 0.2;   // 20% hold
    unsigned long returnDuration = totalDuration * 0.3; // 30% return
    
    addMovement(0, closeDuration);           // Close
    addMovement(maxPosition, openDuration);  // Snap open
    addMovement(maxPosition, holdDuration);  // Brief hold
    addMovement(0, returnDuration);          // Return closed
  }
  
  // Add flutter effect (for RR)
  void addFlutter(int position, unsigned long totalDuration) {
    // Rapid open/close cycles
    int cycles = 3;
    unsigned long cycleDuration = totalDuration / cycles;
    
    for (int i = 0; i < cycles; i++) {
      addMovement(position, cycleDuration / 2);
      addMovement(0, cycleDuration / 2);
    }
  }
  
  void executeCurrentStep() {
    int targetPos = sequence[currentStep].targetPosition;
    
    // If moving to a different position
    if (targetPos != currentPosition) {
      if (targetPos > currentPosition) {
        // Opening
        motor->forward(positions[targetPos].pwm, positions[targetPos].time_ms);
      } else {
        // Closing - can rely on spring or use reverse
        if (targetPos == 0) {
          // Let spring close naturally (faster with small assist)
          motor->reverse(100, 50);  // Brief reverse assist
        } else {
          // Partial close to intermediate position
          motor->reverse(200, positions[targetPos].time_ms);
        }
      }
      currentPosition = targetPos;
    }
    // If staying at same position, motor stays off (holding)
  }
};

#endif

