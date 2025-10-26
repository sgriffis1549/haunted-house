/*
  Firmware Title: haunted-house
  Date: 10/25/2025
  Author: Scott Griffis

  Description: 
  This firmare was written to power leds for a tiny decorative haunted
  housse to act as window lights within rooms of the haunted house. One set of lights
  has a strobing effect. One set has a dimming effect, and yet another has a random 
  flickering effect. The final one is constantly lit.
*/

#include <Arduino.h>

#define WINDOW1 1
#define WINDOW2 2
#define WINDOW3 3
#define WINDOW4 4

/**
 * Setup/Initialize the IO Pins for the device.
 */
void setup() {
  pinMode(WINDOW1, OUTPUT);
  pinMode(WINDOW2, OUTPUT);
  pinMode(WINDOW3, OUTPUT);
  pinMode(WINDOW4, OUTPUT);

  digitalWrite(WINDOW1, HIGH);
  digitalWrite(WINDOW2, LOW);
  digitalWrite(WINDOW3, LOW);
  digitalWrite(WINDOW4, LOW);
}

/**
 * Handle window 1 lighting. 
 * This one is a randomly flickering light effect. 
 */
void window1Lighting() {
  // Flickering effect
  static bool isLightOn = true;
  static unsigned long nextFlickerMillis = millis() + random(500, 1000);
  static unsigned long nextLightOnMillis = 0;

  if (isLightOn && millis() >= nextFlickerMillis) {
    isLightOn = false;
    digitalWrite(WINDOW1, LOW);
    nextLightOnMillis = millis() + random(25, 45);
  } else if (!isLightOn && millis() >= nextLightOnMillis) {
    isLightOn = true;
    digitalWrite(WINDOW1, HIGH);
    nextFlickerMillis = millis() + random(50, 600);
  }
}

/**
 * Handle window 2 lighting.
 * This one is a strobe effect.
 */
void window2Lighting() {
  // Strobe
  const unsigned long dwellTime = 20UL;
  static unsigned long nextSwitchMillis = 0UL;
  static bool isLightOn = true;
  
  if (millis() >= nextSwitchMillis) {
    if (isLightOn) {
      digitalWrite(WINDOW2, LOW);
    } else {
      digitalWrite(WINDOW2, HIGH);
    }
    isLightOn = !isLightOn;
    nextSwitchMillis = millis() + dwellTime;
  }
}

/**
 * Handle window 3 lighting.
 * This one is always lit.
 */
void window3Lighting() {
  // Always lit
  digitalWrite(WINDOW3, HIGH);
}

/**
 * Handle window 4 lighting.
 * This one dims and brightens repeatedly.
 */
void window4Lighting() {
  // Dim and brighten
  const int maxVal = 80; 
  const unsigned long dwellMillis = 4UL;
  const int minVal = 0;
  const int step = 2;
  static int curVal = 0;
  static bool isUp = true;
  static unsigned long nextMoveMillis = 0UL;

  if (millis() > nextMoveMillis) {
    if (isUp) {
      curVal += step;
      if (curVal < maxVal) {
        analogWrite(WINDOW4, curVal);
      } else {
        analogWrite(WINDOW4, maxVal);
        curVal = maxVal;
        isUp = false;
      }
    } else {
      curVal -= step;
      if (curVal > minVal) {
        analogWrite(WINDOW4, curVal);
      } else {
        analogWrite(WINDOW4, minVal);
        curVal = minVal;
        isUp = true;
      }
    }
    nextMoveMillis = millis() + dwellMillis;
  }
}

/**
 * The main firmare loop.
 * This is the continual repetitive functionality of the device.
 */
void loop() {
  window1Lighting();
  window2Lighting();
  window3Lighting();
  window4Lighting();
}


