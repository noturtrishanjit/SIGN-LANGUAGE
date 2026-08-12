/*
  Sign Language Converter - 2 Flex Sensor Version (with DFPlayer Mini audio)
  Arduino Nano

  WIRING (matches your circuit diagram, using only 2 of the 5 sensor legs):

  Flex Sensor 1:
    5V --- Flex Sensor 1 ---+--- Resistor --- GND
                             |
                            A0

  Flex Sensor 2:
    5V --- Flex Sensor 2 ---+--- Resistor --- GND
                             |
                            A1

  DFPlayer Mini:
    DFPlayer VCC  -> 5V
    DFPlayer GND  -> GND
    DFPlayer RX   -> Nano D3   (through a ~1K resistor is ideal, but direct works)
    DFPlayer TX   -> Nano D2
    DFPlayer SPK_1/SPK_2 -> Speaker (+/-)

  SD CARD (inside DFPlayer):
    Create a folder named "01"
    Inside it put: 0001.mp3, 0002.mp3, 0003.mp3, 0004.mp3

  LIBRARY NEEDED:
    Sketch > Include Library > Manage Libraries > search "DFRobotDFPlayerMini" > Install
    (by DFRobot)
*/

#include <SoftwareSerial.h>
#include "DFRobotDFPlayerMini.h"

// ---------- DFPlayer serial pins ----------
SoftwareSerial dfSerial(2, 3); // RX = D2 (connects to DFPlayer TX), TX = D3 (connects to DFPlayer RX)
DFRobotDFPlayerMini dfPlayer;

// ---------- FLEX SENSOR PINS ----------
const int flexPin1 = A0;   // Sensor 1 (e.g. index finger)
const int flexPin2 = A1;   // Sensor 2 (e.g. thumb)

// ---------- CALIBRATION VALUES ----------
// You MUST calibrate these for your own sensors (see calibration steps in chat)
int flatValue1 = 400;   // analog reading when finger 1 is straight
int flatValue2 = 400;   // analog reading when finger 2 is straight

// How far above "flat" counts as "bent"
const int bendMargin = 100;

// ---------- STATE TRACKING (prevents replaying the same track nonstop) ----------
int lastGesture = -1;

void setup() {
  Serial.begin(9600);
  dfSerial.begin(9600);

  Serial.println("Initializing DFPlayer Mini...");

  if (!dfPlayer.begin(dfSerial)) {
    Serial.println("DFPlayer Mini not detected! Check wiring and SD card.");
    while (true) {
      delay(1000); // halt here if module isn't found
    }
  }

  Serial.println("DFPlayer Mini ready.");
  dfPlayer.volume(25);   // volume range 0-30
  Serial.println("Sign Language Converter Ready (2 Flex Sensors + Audio)");
}

void loop() {
  int raw1 = analogRead(flexPin1);
  int raw2 = analogRead(flexPin2);

  bool bent1 = raw1 > (flatValue1 + bendMargin);
  bool bent2 = raw2 > (flatValue2 + bendMargin);

  int gesture = getGestureCode(bent1, bent2);

  // Debug print (open Serial Monitor to see raw values while calibrating)
  Serial.print("Sensor1: ");
  Serial.print(raw1);
  Serial.print("  Sensor2: ");
  Serial.print(raw2);
  Serial.print("  Gesture: ");
  Serial.println(gesture);

  // Only trigger playback when the gesture CHANGES, so it doesn't
  // keep restarting the same audio clip every loop.
  if (gesture != lastGesture) {
    playGesture(gesture);
    lastGesture = gesture;
  }

  delay(300);
}

// Returns a code 0-3 representing the 4 possible combinations
int getGestureCode(bool bent1, bool bent2) {
  if (!bent1 && !bent2) return 0;   // both straight
  if (bent1 && !bent2)  return 1;   // sensor1 bent only
  if (!bent1 && bent2)  return 2;   // sensor2 bent only
  return 3;                          // both bent
}

// Plays the mp3 track that matches the gesture and prints the word
// NOTE: only 2 sfx files available (0001.mp3, 0002.mp3), so gestures 0 and 3
// are silent (no track played) unless you add more files later.
void playGesture(int gesture) {
  switch (gesture) {
    case 0:
      Serial.println("-> Both straight (no sound assigned)");
      // dfPlayer.play(1); // uncomment once you add a 3rd sfx as 0001.mp3 shift
      break;
    case 1:
      Serial.println("-> Sensor1 bent: playing sfx 1");
      dfPlayer.play(1);   // 0001.mp3
      break;
    case 2:
      Serial.println("-> Sensor2 bent: playing sfx 2");
      dfPlayer.play(2);   // 0002.mp3
      break;
    case 3:
      Serial.println("-> Both bent (no sound assigned)");
      // dfPlayer.play(2); // reuse sfx 2, or add a 3rd/4th file later
      break;
  }
}
