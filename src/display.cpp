#include "display.h"

/**
 * Display Constructor
 * 
 * Function used to initialise the display variables.
 */
Display::Display() : drawer(), redraw(true) {}

/** 
 * Display Begin Function
 * 
 * Function used to initialise the display.
 */
void Display::begin() {
    drawer.begin();
}

void Display::update() {
    if (redraw) {
        drawer.drawLogo();
        redraw = false;
    }
}