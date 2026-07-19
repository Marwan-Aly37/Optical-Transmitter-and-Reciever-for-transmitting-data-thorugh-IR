#ifndef LCD_H
    #define LCD_H

    #include <Arduino.h>
    #include "lcd_cfg.h"
    #include <LiquidCrystal_I2C.h>

    extern LiquidCrystal_I2C lcd;
    
    void lcd_init(void);

    void lcd_print(String msg);

#endif