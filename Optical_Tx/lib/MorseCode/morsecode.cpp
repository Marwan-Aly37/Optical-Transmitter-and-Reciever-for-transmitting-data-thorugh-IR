#include "morsecode.h"

char* encode_msg(char character)
{
    char* morse_code = "";
    switch (character)
    {
        case 'A': morse_code = ".-";    break;
        case 'B': morse_code = "-...";  break;
        case 'C': morse_code = "-.-.";  break;
        case 'D': morse_code = "-..";   break;
        case 'E': morse_code = ".";     break;
        case 'F': morse_code = "..-.";  break;
        case 'G': morse_code = "--.";   break;
        case 'H': morse_code = "....";  break;
        case 'I': morse_code = "..";    break;
        case 'J': morse_code = ".---";  break;
        case 'K': morse_code = "-.-";   break;
        case 'L': morse_code = ".-..";  break;
        case 'M': morse_code = "--";    break;
        case 'N': morse_code = "-.";    break;
        case 'O': morse_code = "---";   break;
        case 'P': morse_code = ".--.";  break;
        case 'Q': morse_code = "--.-";  break;
        case 'R': morse_code = ".-.";   break;
        case 'S': morse_code = "...";   break;
        case 'T': morse_code = "-";     break;
        case 'U': morse_code = "..-";   break;
        case 'V': morse_code = "...-";  break;
        case 'W': morse_code = ".--";   break;
        case 'X': morse_code = "-..-";  break;
        case 'Y': morse_code = "-.--";  break;
        case 'Z': morse_code = "--..";  break;
        case ' ': morse_code = "----";  break;
        case '0': morse_code = "-----"; break;
        case '1': morse_code = ".----"; break;
        case '2': morse_code = "..---"; break;
        case '3': morse_code = "...--"; break;
        case '4': morse_code = "....-"; break;
        case '5': morse_code = "....."; break;
        case '6': morse_code = "-...."; break;
        case '7': morse_code = "--..."; break;
        case '8': morse_code = "---.."; break;
        case '9': morse_code = "----."; break;
        default:                        break;
    }
    return morse_code;
}