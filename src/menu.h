#include "config.h"
#include "display.h"
#include "encoder.h"
#include "button.h"

// Menu Definitions
#define SELECT_BUTTON_PIN 26

/**
 * Menu Class
 * 
 * Class object used to manage the screen using the joystick,
 */
class Menu {
    private:
        Display display;
        Encoder knob;
        Button selectButton;
    public:
        Menu();
        void begin();
        void update();
};