#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>

SoftwareSerial mySerial(10, 11);   // RX, TX
DFRobotDFPlayerMini player;

// Analog pins for 5 flex sensors
const int flexPins[5] = {A0, A1, A2, A3, A4};

// Example thresholds (calibrate for your sensors)
int threshold[5] = {600, 600, 600, 600, 600};

void setup() {
  Serial.begin(9600);
  mySerial.begin(9600);

  if (!player.begin(mySerial)) {
    Serial.println("DFPlayer not found!");
    while (true);
  }

  player.volume(25);   // 0-30
}

void loop() {
  bool finger[5];

  for (int i = 0; i < 5; i++) {
    int value = analogRead(flexPins[i]);
    finger[i] = value > threshold[i];
  }

  // Example gestures
  if (!finger[0] && !finger[1] && !finger[2] && !finger[3] && !finger[4]) {
    player.play(1);   // hello.mp3
    delay(2000);
  }
  else if (finger[0] && finger[1] && finger[2] && finger[3] && finger[4]) {
    player.play(2);   // thank_you.mp3
    delay(2000);
  }
  else if (finger[0] && !finger[1] && !finger[2] && !finger[3] && !finger[4]) {
    player.play(3);   // yes.mp3
    delay(2000);
  }
  else if (!finger[0] && finger[1] && finger[2] && finger[3] && finger[4]) {
    player.play(4);   // no.mp3
    delay(2000);
  }

  delay(100);
}
