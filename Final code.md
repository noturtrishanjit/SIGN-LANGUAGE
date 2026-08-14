#include "SoftwareSerial.h"
#include "DFRobotDFPlayerMini.h"

DFRobotDFPlayerMini myDFPlayer;
void printDetail(uint8_t type, int value);

unsigned int f1, f2;
SoftwareSerial mySoftwareSerial(9, 10);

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

  bool bent1 = (f1 > 320);
  bool bent2 = (f2 > 320);

  if (bent1 && bent2)
  {
    Serial.println("Both Fingers Bent -> Please Give Me Water");
    myDFPlayer.play(1);
    delay(1000);
  }
  else if (bent1 && !bent2)
  {
    Serial.println("Finger 1 Bent -> Please Give Me Food");
    myDFPlayer.play(2);
    delay(1000);
  }
  else if (!bent1 && bent2)
  {
    Serial.println("Finger 2 Bent -> Call Someone");
    myDFPlayer.play(3);
    delay(1000);
  }
  else
  {
    // Both straight - no action, could add default sound if wanted
  }

  delay(50);
}
