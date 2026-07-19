#include "main.h"

void setup()
{
    Serial.begin(9600);

    receiver_init();

    Serial.println("Receiver Ready...");
}

void loop()
{
  receive();
}