#include "morsecode.h"

char decode_msg(String msg)
{
    if (msg == ".-")    return 'A';
    if (msg == "-...")  return 'B';
    if (msg == "-.-.")  return 'C';
    if (msg == "-..")   return 'D';
    if (msg == ".")     return 'E';
    if (msg == "..-.")  return 'F';
    if (msg == "--.")   return 'G';
    if (msg == "....")  return 'H';
    if (msg == "..")    return 'I';
    if (msg == ".---")  return 'J';
    if (msg == "-.-")   return 'K';
    if (msg == ".-..")  return 'L';
    if (msg == "--")    return 'M';
    if (msg == "-.")    return 'N';
    if (msg == "---")   return 'O';
    if (msg == ".--.")  return 'P';
    if (msg == "--.-")  return 'Q';
    if (msg == ".-.")   return 'R';
    if (msg == "...")   return 'S';
    if (msg == "-")     return 'T';
    if (msg == "..-")   return 'U';
    if (msg == "...-")  return 'V';
    if (msg == ".--")   return 'W';
    if (msg == "-..-")  return 'X';
    if (msg == "-.--")  return 'Y';
    if (msg == "--..")  return 'Z';
    if (msg == "----")  return ' ';
    if (msg == "-----") return '0';
    if (msg == ".----") return '1';
    if (msg == "..---") return '2';
    if (msg == "...--") return '3';
    if (msg == "....-") return '4';
    if (msg == ".....") return '5';
    if (msg == "-....") return '6';
    if (msg == "--...") return '7';
    if (msg == "---..") return '8';
    if (msg == "----.") return '9';
    
    return '?';
}