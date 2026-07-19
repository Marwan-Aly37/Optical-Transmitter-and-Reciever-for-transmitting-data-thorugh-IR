#ifndef MAIN_H
    #define MAIN_H

    #include "Arduino.h"
    #include "tx.h"

    TX tx;

    String message;
    String checksum;

    int sum(String msg_sent);

#endif