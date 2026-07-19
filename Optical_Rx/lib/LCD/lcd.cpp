#include "lcd.h"

LiquidCrystal_I2C lcd(LCD_ADDR, LCD_COLS, LCD_ROWS);

void lcd_init()
{
    lcd.init();
    lcd.backlight();
    lcd.clear();
}

void lcd_print(String msg)
{
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print(msg);
}