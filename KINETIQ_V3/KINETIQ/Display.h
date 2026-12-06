#pragma once
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "Config.h"
#include "Physics.h"

namespace UI {

Adafruit_SSD1306 oled(HW::OLED_WIDTH, HW::OLED_HEIGHT, &Wire, HW::OLED_RESET);

inline bool begin() {
  if (!oled.begin(SSD1306_SWITCHCAPVCC, HW::OLED_ADDRESS)) return false;
  oled.clearDisplay();
  oled.setTextColor(SSD1306_WHITE);
  oled.setTextSize(1);
  oled.setTextWrap(false);
  return true;
}

inline void bootAnimation() {
  const char logo[] = "KINETIQ";
  const uint8_t orbitX[] = {64, 70, 72, 70, 64, 58, 56, 58};
  const uint8_t orbitY[] = {4, 6, 12, 18, 20, 18, 12, 6};

  for (uint8_t frame = 0; frame < 8; frame++) {
    oled.clearDisplay();
    oled.drawRoundRect(3, 3, 122, 58, 8, SSD1306_WHITE);
    oled.drawCircle(64, 12, 8, SSD1306_WHITE);
    oled.fillCircle(orbitX[frame], orbitY[frame], 2, SSD1306_WHITE);

    oled.setTextSize(2);
    oled.setCursor(22, 23);
    for (uint8_t letter = 0; letter <= frame; letter++) {
      oled.write(logo[letter]);
    }

    oled.setTextSize(1);
    oled.setCursor(7, 44);
    oled.print(F("MECHANICS IN MOTION"));
    oled.drawRect(18, 55, 92, 3, SSD1306_WHITE);
    oled.fillRect(20, 56, (frame + 1) * 11, 1, SSD1306_WHITE);
    oled.display();
    delay(100);
  }

  delay(300);
}

inline void header(const __FlashStringHelper *mode) {
  oled.clearDisplay();
  oled.setTextSize(1);
  oled.setCursor(0, 0);
  oled.println(F("KINETIQ  |  V3"));
  oled.println(mode);
}

inline void home() {
  oled.clearDisplay();
  oled.setCursor(0, 0);
  oled.println(F("KINETIQ"));
  oled.setCursor(0, 12);
  oled.println(F("Experimental"));
  oled.setCursor(0, 22);
  oled.println(F("Mechanics"));
  oled.setCursor(0, 38);
  oled.println(F("Tap button: next mode"));
  oled.setCursor(0, 48);
  oled.println(F("Hold 1s: reset trial"));
  oled.display();
}

inline void waitingFriction(uint8_t countA, uint8_t countB) {
  header(F("FRICTION ANALYZER"));
  oled.println(F("Pass block A -> B"));
  oled.print(F("Gate A: ")); oled.print(countA); oled.println(F("/1"));
  oled.print(F("Gate B: ")); oled.print(countB); oled.println(F("/1"));
  oled.println(F("Tap: next mode"));
  oled.println(F("Hold 1s: reset"));
  oled.display();
}

inline void waitingCollision(uint8_t countA, uint8_t countB) {
  header(F("COLLISION ANALYZER"));
  oled.println(F("Two blocks approach"));
  oled.println(F("and return through"));
  oled.println(F("their original gates."));
  oled.print(F("Gate A: ")); oled.print(countA); oled.println(F("/2"));
  oled.print(F("Gate B: ")); oled.print(countB); oled.println(F("/2"));
  oled.println(F("Tap next; hold reset"));
  oled.display();
}

inline void frictionResult(const Physics::FrictionResult &r) {
  header(F("FRICTION RESULTS"));
  if (!r.valid) {
    oled.println(F("Invalid measurement"));
  } else {
    oled.print(F("vA: ")); oled.print(r.velocityA, 3); oled.println(F(" m/s"));
    oled.print(F("vB: ")); oled.print(r.velocityB, 3); oled.println(F(" m/s"));
    oled.print(F("a : ")); oled.print(r.acceleration, 3); oled.println(F(" m/s2"));
    oled.print(F("mu: ")); oled.println(r.muK, 4);
  }
  oled.display();
}

inline void collisionResult(const Physics::CollisionResult &r) {
  header(F("COLLISION RESULTS"));
  if (!r.valid) {
    oled.println(F("Invalid measurement"));
  } else {
    oled.print(F("Pi: ")); oled.println(r.initialMomentum, 4);
    oled.print(F("Pf: ")); oled.println(r.finalMomentum, 4);
    oled.print(F("dP: ")); oled.println(r.momentumDifference, 4);
    oled.print(F("KEi: ")); oled.println(r.initialKE, 4);
    oled.print(F("KEf: ")); oled.println(r.finalKE, 4);
    oled.print(F("e: ")); oled.println(r.restitution, 3);
  }
  oled.display();
}

inline void error(const __FlashStringHelper *message) {
  oled.clearDisplay();
  oled.setCursor(0, 0);
  oled.println(F("KINETIQ ERROR"));
  oled.println(message);
  oled.display();
}

} // namespace UI
