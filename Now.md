#include "SoftwareSerial.h"
#include "DFRobotDFPlayerMini.h"

DFRobotDFPlayerMini myDFPlayer;
void printDetail(uint8_t type, int value);

unsigned int f1, f2;
SoftwareSerial mySoftwareSerial(9, 10);

bool lastBent1 = false;
bool lastBent2 = false;

int threshold1 = 320;   // adjust after calibration
int threshold2 = 320;   // adjust after calibration

void setup()
{
  Serial.begin(9600);
  mySoftwareSerial.begin(9600);
  Serial.println();
  Serial.println(F("Initializing DFPlayer..."));

  if (!myDFPlayer.begin(mySoftwareSerial)) {
    Serial.println(F("Unable to begin:"));
    Serial.println(F("1.Please recheck the connection!"));
    Serial.println(F("2.Please insert the SD card!"));
    while (true);
  }
  Serial.println(F("DFPlayer Mini online."));
  myDFPlayer.volume(30);
}

void loop()
{
  f1 = analogRead(A0);
  f2 = analogRead(A1);

  Serial.print("Sensor1: ");
  Serial.print(f1);
  Serial.print("  Sensor2: ");
  Serial.println(f2);

  bool bent1 = (f1 > threshold1);
  bool bent2 = (f2 > threshold2);

  // Sensor 1: play file 1 only on the transition into "bent"
  if (bent1 && !lastBent1)
  {
    Serial.println("Finger 1 Bent -> Playing File 1");
    myDFPlayer.play(1);
  }

  // Sensor 2: play file 2 only on the transition into "bent"
  if (bent2 && !lastBent2)
  {
    Serial.println("Finger 2 Bent -> Playing File 2");
    myDFPlayer.play(2);
  }

  lastBent1 = bent1;
  lastBent2 = bent2;

  delay(50);
}
