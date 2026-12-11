#include "display.h"

/**
 * Display Constructor
 * 
 * Function used to initialise the display variables.
 */
Display::Display() : 
    drawer(),
    redraw(true),
    screen(Screen::BOOT) {}

/** 
 * Display Begin Function
 * 
 * Function used to initialise the display.
 */
void Display::begin() {
    drawer.begin();
}

/**
 * Display Draw Boot Screen Function
 * 
 * Function used to draw the boot screen.
 */
void Display::drawBootScreen() {
    if (redraw) {
        // Title of Project
        cfg.title_1 = "Capsule";
        cfg.title_2 = "Counter";
        cfg.title_x_buffer = 10;
        cfg.title_y_buffer = 10;

        // Firmware Line
        cfg.line_1 = "firmware v0.1";
        cfg.line_1_font = u8g2_font_5x8_tf;
        cfg.line_1_y_buffer = 40;

        // Starting Line
        cfg.line_2 = "Starting...";
        cfg.line_2_font = u8g2_font_5x8_tf;
        cfg.line_2_y_buffer = 50;

        // 
    }
}

/**
 * Display Draw Homing Screen Function
 * 
 * Function used to draw the homing screen.
 */
void Display::drawHomingScreen() {}

/**
 * Display Update Function
 * 
 * Function used to update the display and switch between screens.
 */
void Display::update() {
    if (redraw) {
        switch (screen) {
            case Screen::BOOT:
                drawBootScreen();
                break;
            case Screen::HOMING:
                drawHomingScreen();
                break;
        };
        drawer.draw(cfg);
        redraw = false;
    }
}