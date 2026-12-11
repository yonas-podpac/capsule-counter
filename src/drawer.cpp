#include "drawer.h"

/**
 * Drawer Constructor
 * 
 * Function used to initialise the U8G2 object.
 */
Drawer::Drawer() : u8g2(U8G2_R3, CLOCK_PIN, DATA_PIN, CS_PIN) {}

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
// void Drawer::drawLogo() { 
//     u8g2.clearBuffer();
//     u8g2.drawXBMP(0, 0, 128, 64, epd_bitmap_podpac_logo); 
//     u8g2.sendBuffer();
//     Serial.println("[Drawer] Logo Drawn");
// }

/**
 * Drawer Draw Function
 * 
 * Function used to draw content on the display.
 * 
 * @param cfg Drawing Configuration
 */
void Drawer::draw(DrawConfig cfg) {
    // Clear Display
    u8g2.clearBuffer();

    // Draw the Title
    u8g2.setFont(cfg.title_font);
    u8g2.drawStr(cfg.title_x_buffer, cfg.title_y_buffer, cfg.title_1.c_str());
    if (cfg.title_2 != "") u8g2.drawStr(cfg.title_x_buffer, cfg.title_y_buffer + 10, cfg.title_2.c_str());
    u8g2.drawHLine(0, cfg.title_y_buffer + 13, u8g2.getDisplayWidth());

    // Draw Line 1
    u8g2.setFont(cfg.line_1_font);
    u8g2.drawStr(cfg.line_1_x_buffer, cfg.line_1_y_buffer, cfg.line_1.c_str());

    // Draw Line 2
    u8g2.setFont(cfg.line_2_font);
    u8g2.drawStr(cfg.line_2_x_buffer, cfg.line_2_y_buffer, cfg.line_2.c_str());

    // Draw Line 3
    u8g2.setFont(cfg.line_3_font);
    u8g2.drawStr(cfg.line_3_x_buffer, cfg.line_3_y_buffer, cfg.line_3.c_str());

    // Draw Line 4
    u8g2.setFont(cfg.line_4_font);
    u8g2.drawStr(cfg.line_4_x_buffer, cfg.line_4_y_buffer, cfg.line_4.c_str());

    // Draw Line 5
    u8g2.setFont(cfg.line_5_font);
    u8g2.drawStr(cfg.line_5_x_buffer, cfg.line_5_y_buffer, cfg.line_5.c_str());

    // Draw Status Line
    if (cfg.status >= 0) u8g2.drawBox(0, 98, int(cfg.status * u8g2.getDisplayWidth() / 100), 10);

    // Draw Control Line

    // Send to Buffer
    u8g2.sendBuffer();
}