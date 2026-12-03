#include "drawer.h"

/**
 * Drawer Constructor
 * 
 * Function used to initialise the U8G2 object.
 */
Drawer::Drawer() : u8g2(U8G2_R0, CLOCK_PIN, DATA_PIN, CS_PIN) {}

/**
 * Drawer Begin Function
 * 
 * Function used to set up the U8G2 object.
 */
void Drawer::begin() { u8g2.begin(); }

/**
 * Drawer Draw Logo Function
 * 
 * Function used to draw the logo on the display.
 */
void Drawer::drawLogo() { 
    u8g2.clearBuffer();
    u8g2.drawXBMP(0, 0, 128, 64, epd_bitmap_podpac_logo); 
    u8g2.sendBuffer();
    Serial.println("[Drawer] Logo Drawn");
}