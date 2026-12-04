#include "config.h"

// Button Definitions
#define BUTTON_LONG_PRESS_MS 2000

#ifndef BUTTON_H
#define BUTTON_H

/* Button States */
enum ButtonState {
    IDLE,
    PRESSED,
    LONG
};
/**
 * Button Class
 * 
 * Class Object used to handle button presses.
 */
class Button {
    private:
        uint8_t _pin;
        String _type;
        bool _isDown;
        unsigned long _pressedAt;
    public:
        Button(uint8_t, String);
        void begin();
        ButtonState update();
};

#endif // BUTTON_H