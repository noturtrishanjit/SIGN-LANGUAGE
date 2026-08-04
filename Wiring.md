                ARDUINO UNO

      +5V ------------------------------+
                                        |
                                        |
                           +------------+-----------+
                           |                        |
                    Flex Sensor 1             DFPlayer Mini
                           |                  VCC -> 5V
A0 ------------------------+                  GND -> GND
                           |                  TX  -> D10
                          10KΩ               RX  -> D11
                           |                  SPK1 ----+
GND ------------------------+                           |
                                                   Speaker
A1 -> Flex Sensor 2                               SPK2 ----+

A2 -> Flex Sensor 3
A3 -> Flex Sensor 4
A4 -> Flex Sensor 5

Each flex sensor:
5V ---- Flex ---- Analog Pin
               |
             10KΩ
               |
              GND



    ___________________________________________________________________________________________________________________






                   ARDUINO NANO

5V ------------------------------+
                                 |
                             Flex Sensors
                                 |
A0 -> Flex 1
A1 -> Flex 2
A2 -> Flex 3
A3 -> Flex 4
A4 -> Flex 5

Each sensor:
5V ---- Flex ---- Ax
               |
             10KΩ
               |
              GND

DFPlayer Mini

VCC -> 5V
GND -> GND
TX  -> D10
RX  -> D11

Speaker
SPK1 -> +
SPK2 -> -




____________________________________________________________________________





                  ESP32 DEVKIT

3.3V ----------------------------+
                                 |
                            Flex Sensors
                                 |

GPIO34 <- Flex 1
GPIO35 <- Flex 2
GPIO32 <- Flex 3
GPIO33 <- Flex 4
GPIO36 <- Flex 5

Each sensor:

3.3V ---- Flex ---- GPIOxx
                  |
                10KΩ
                  |
                 GND

DFPlayer Mini

VCC -> 5V
GND -> GND
TX  -> GPIO16 (RX2)
RX  -> GPIO17 (TX2)

Speaker

SPK1 -> +
SPK2 -> -




__________________________________________________________________________
