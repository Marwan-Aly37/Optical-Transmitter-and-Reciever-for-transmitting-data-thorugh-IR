#ifndef RX_H
    #define RX_H
    #include <Arduino.h>
    #include "lcd.h"
    #include "morsecode.h"
    #include "rx_cfg.h"

    void receiver_init(void);
    char receive(void);
    int sum(String msg_recv);

#endif