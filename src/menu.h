#include "config.h"
#include "display.h"
#include "encoder.h"

/**
 * Menu Class
 * 
 * Class object used to manage the screen using the joystick,
 */
class Menu {
    private:
        Display display;
        Encoder knob;
    public:
        Menu();
        void begin();
        void update();
};