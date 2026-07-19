#ifndef TX_H
    #define TX_H
    #include "Arduino.h"
    #include "morsecode.h"
    #include "tx_cfg.h"

class TX
{
  private:
    char* msg;

  public:
    TX();
    void send(String message);
    

};
    

#endif