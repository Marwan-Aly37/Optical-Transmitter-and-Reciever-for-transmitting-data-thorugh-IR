#include "tx.h"

TX::TX()
{
    pinMode(TX_PIN, OUTPUT);
    pinMode(RX_ACK_PIN, INPUT);
    this->msg = "";
}

void TX::send(String message)
{
    digitalWrite(TX_PIN, HIGH);
    delay(DT * 5);
    digitalWrite(TX_PIN, LOW);
    delay(DT);

    for (unsigned int i = 0; i < message.length(); i++)
    {
        if(digitalRead(RX_ACK_PIN) == HIGH)
        {
            break;
        }

        this->msg = encode_msg(message[i]);

        for (unsigned int j = 0; j < strlen(this->msg); j++)
        {
            if (this->msg[j] == '.')
            {
                digitalWrite(TX_PIN, HIGH);
                delay(DT);
                digitalWrite(TX_PIN, LOW);
                delay(DT);
            }
            else if (this->msg[j] == '-')
            {
                digitalWrite(TX_PIN, HIGH);
                delay(DT * 3);
                digitalWrite(TX_PIN, LOW);
                delay(DT);
            }
        }
        delay(SYNC_TIME);
    }
    digitalWrite(TX_PIN, LOW);
    delay(DT * 7);

}
