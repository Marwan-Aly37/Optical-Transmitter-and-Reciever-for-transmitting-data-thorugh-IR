#include "rx.h"

bool start_operation = false;
bool receiving_operation = false;
bool end_operation = false;
bool checksum_flag = false;

int start_counter = 0;
int end_counter   = 0;
int high_counter  = 0;
int low_counter   = 0;

unsigned long prev_time = 0;

bool prev_state = LOW;
bool curr_state = LOW;

String msg_char  = "";
String final_msg = "";
String checksum  = "";



void receiver_init(void)
{
    pinMode(RX_PIN,INPUT);
    pinMode(TX_ACK_PIN, OUTPUT);
    pinMode(RED_LED_PIN, OUTPUT);
    pinMode(YELLOW_LED_PIN, OUTPUT);
    pinMode(GREEN_LED_PIN, OUTPUT);
    pinMode(BLUE_LED_PIN, OUTPUT);

    lcd_init();
}

char receive(void)
{
    if(!start_operation)
    {
        digitalWrite(RED_LED_PIN, LOW);
        digitalWrite(YELLOW_LED_PIN, HIGH);
        digitalWrite(GREEN_LED_PIN, LOW);
        digitalWrite(BLUE_LED_PIN, LOW);
    }

    if ((millis() - prev_time) >= DT)
    {
    prev_time = millis();

    curr_state = digitalRead(RX_PIN);

    if (!start_operation)
    {
      if (curr_state == HIGH)
      {
        start_counter++;

        Serial.print("Start Counter = ");
        Serial.println(start_counter);

        if (start_counter >= 5)
        {
            start_operation = true;
            receiving_operation = true;

            start_counter = 0;

            Serial.println("START DETECTED");
        }
      }
      
      else
      {
        if(start_counter != 0)
        {
            digitalWrite(RED_LED_PIN, HIGH);
            digitalWrite(YELLOW_LED_PIN, LOW);
            digitalWrite(GREEN_LED_PIN, LOW);
            digitalWrite(BLUE_LED_PIN, LOW);
        }

        start_counter = 0;
        

        digitalWrite(TX_ACK_PIN,HIGH);
        delay(DT);
        digitalWrite(TX_ACK_PIN,LOW);


      }
    }

    else if (receiving_operation)
    {
      if (curr_state == HIGH)
      {
          high_counter++;
          low_counter = 0;
      }

      if ((prev_state == HIGH) && (curr_state == LOW))
      {
        Serial.print("HIGH Counter = ");
        Serial.println(high_counter);

        if (high_counter == 1)
        {
            msg_char += '.';

            Serial.println("DOT");
        }

        else if (high_counter >= 3)
        {
            msg_char += '-';

            Serial.println("DASH");
        }

        digitalWrite(RED_LED_PIN, LOW);
        digitalWrite(YELLOW_LED_PIN, LOW);
        digitalWrite(GREEN_LED_PIN, LOW);
        digitalWrite(BLUE_LED_PIN, HIGH);

          Serial.print("Current Morse: ");
          Serial.println(msg_char);

          high_counter = 0;
      }

      if (curr_state == LOW)
      {
          low_counter++;
      }

      if ((low_counter >= 3) && (msg_char != ""))
      {
          char decoded = decode_msg(msg_char);

          if(decoded == '?')
          {
            digitalWrite(TX_ACK_PIN,HIGH);
            delay(DT);
            digitalWrite(TX_ACK_PIN,LOW);

            digitalWrite(RED_LED_PIN, HIGH);
            digitalWrite(YELLOW_LED_PIN, LOW);
            digitalWrite(GREEN_LED_PIN, LOW);
            digitalWrite(BLUE_LED_PIN, LOW);

            final_msg = "";
            msg_char  = "";

            start_operation     = false;
            receiving_operation = false;
            end_operation       = false;

            start_counter = 0;
            end_counter   = 0;
            high_counter  = 0;
            low_counter   = 0;
          }

          if(!checksum_flag)
          {
              final_msg += decoded;
              Serial.print("Decoded = ");
              Serial.println(decoded);
    
              Serial.print("Message = ");
              Serial.println(final_msg);
          }

          else
          {
            checksum += decoded;
            Serial.print("Decoded = ");
            Serial.println(decoded);
    
            Serial.print("Message = ");
            Serial.println(checksum);    
          }


          msg_char = "";

          low_counter = 0;
      }

      if (curr_state == LOW)
      {
          end_counter++;

          if (end_counter >= 6)
          {
              end_operation = true;
              receiving_operation = false;

              Serial.println("END DETECTED");
          }
      }
      else
      {
          end_counter = 0;
      }
  }

    if (end_operation)
    {
        if(checksum_flag)
        {
            Serial.println((String)sum(final_msg));
            if(checksum == (String)sum(final_msg))
            {
                digitalWrite(RED_LED_PIN, LOW);
                digitalWrite(YELLOW_LED_PIN, LOW);
                digitalWrite(GREEN_LED_PIN, HIGH);
                digitalWrite(BLUE_LED_PIN, LOW);

                Serial.println("Transmission Complete:");
                Serial.println(final_msg);
                
                lcd_print(final_msg);
                final_msg = "";
                checksum = "";
                delay(1000);
            }

            else
            {
                digitalWrite(RED_LED_PIN, HIGH);
                digitalWrite(YELLOW_LED_PIN, LOW);
                digitalWrite(GREEN_LED_PIN, LOW);
                digitalWrite(BLUE_LED_PIN, LOW);
                
                digitalWrite(TX_ACK_PIN, HIGH);
                delay(DT);
                digitalWrite(TX_ACK_PIN, LOW);
            }
            checksum_flag = false;
        }

        else
        {
            checksum_flag = true;
        }
        
        msg_char  = "";
        
        start_operation     = false;
        receiving_operation = false;
        end_operation       = false;
        
        start_counter = 0;
        end_counter   = 0;
        high_counter  = 0;
        low_counter   = 0;
    }
    
    prev_state = curr_state;
    }
}


int sum(String msg_recv)
{
  int summation = 0;
  for(unsigned int i = 0; i < msg_recv.length(); i++)
  {
    summation += msg_recv.charAt(i);
  }

  return summation;
}