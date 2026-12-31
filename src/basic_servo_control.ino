#include <Servo.h>

// --- WAIST (HIP) SERVOS ---
Servo waists[6];
const int waistPins[6] = {22, 23, 24, 25, 26, 27};
int waistOffsets[6] = { +4, +4, 0, +8, -6, -8 }; 

// --- KNEE (FEMUR) SERVOS ---
Servo knees[6];
const int kneePins[6] = {28, 29, 30, 31, 32, 33}; 
int kneeOffsets[6] = { -4, +2, 0, -10, -5, +5 }; 

// --- TRIPOD GROUPS ---
const int groupA[3] = {0, 2, 4}; // RF, RR, LM
const int groupB[3] = {1, 3, 5}; // RM, LF, LR

// --- LOW-LEVEL WORKERS ---
void moveWaist(int legIndex, int targetAngle) {
  int safeAngle = constrain(targetAngle, -45, 45);
  int finalAngle = 90 + safeAngle + waistOffsets[legIndex];
  waists[legIndex].write(finalAngle);
}

void moveKnee(int legIndex, int targetAngle) {
  int safeAngle = constrain(targetAngle, -45, 45);
  int finalAngle = 90 + safeAngle + kneeOffsets[legIndex];
  knees[legIndex].write(finalAngle);
}

// --- TEAM MANAGERS: WAISTS ---
void setWaistsGroupA(int angle) {
  for (int i = 0; i < 3; i++) { moveWaist(groupA[i], angle); }
}

void setWaistsGroupB(int angle) {
  for (int i = 0; i < 3; i++) { moveWaist(groupB[i], angle); }
}

// --- TEAM MANAGERS: KNEES ---
void setKneesGroupA(int angle) {
  for (int i = 0; i < 3; i++) { moveKnee(groupA[i], angle); }
}

void setKneesGroupB(int angle) {
  for (int i = 0; i < 3; i++) { moveKnee(groupB[i], angle); }
}

void setup() {
  // Attach all 12 motors to their respective pins
  for (int i = 0; i < 6; i++) {
    waists[i].attach(waistPins[i]);
    knees[i].attach(kneePins[i]);
  }
  
  // Neutral baseline: all waists centered at 0°, all knees flat on ground at 0°
  setWaistsGroupA(0);
  setWaistsGroupB(0);
  setKneesGroupA(0);
  setKneesGroupB(0);
  delay(1000);
}

void loop() {
  // --- PHASE 1: LIFT TEAM A ---
  setKneesGroupA(20);  // Raise Team A feet 20° off the floor
  setKneesGroupB(0);   // Keep Team B planted flat on the floor
  delay(80);

  // --- PHASE 2: SWIPE (TEAM A SWINGS IN AIR, TEAM B PUSHES FLOOR) ---
  for (int angle = -20; angle <= 20; angle++) {
    setWaistsGroupA(angle);
    setWaistsGroupB(-angle);
    delay(15);
  }
  delay(80);

  // --- PHASE 3: SWAP FEET ---
  setKneesGroupA(0);   // Drop Team A back to the floor
  setKneesGroupB(20);  // Lift Team B feet 20° off the floor
  delay(80);

  // --- PHASE 4: REVERSE SWIPE ---
  for (int angle = 20; angle >= -20; angle--) {
    setWaistsGroupA(angle);
    setWaistsGroupB(-angle);
    delay(15);
  }
  delay(80);
}
