#include <Arduino.h>
#include "servo_web.h"

void setup()
{
  // put your setup code here, to run once:
  Serial.begin(115200);
  init_braco_robotico();
  initSPIFFS();
  init_Wifi_AP();
  init_Server();
}

void loop()
{
 
  server.handleClient();
  delay(10);
}
