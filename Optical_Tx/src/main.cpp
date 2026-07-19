#include <main.h>

void setup()
{
    Serial.begin(9600);
    Serial.println("Transmitter ready.");
    Serial.println("Enter Message: ");
}

void loop()
{
    if(Serial.available())
    {
      message = Serial.readString();
      Serial.println("Sending...");
      tx.send(message);
      Serial.println("Sent.");
      Serial.println("Sending Checksum");
      checksum = (String)sum(message);
      tx.send(checksum);
      Serial.println("Checksum sent");
      Serial.println("Enter Message: ");
    }

}


int sum(String msg_sent)
{
  int summation = 0;
  for(int i = 0; i < msg_sent.length(); i++)
  {
    summation += msg_sent.charAt(i);
  }

  return summation;
}
