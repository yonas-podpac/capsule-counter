#include "config.h"
#include "display.h"
#include "encoder.h"
#include "button.h"

// Menu Definitions
#define SELECT_BUTTON_PIN 26

/* Menu States */
enum class MenuState {
    BOOT
};

/**
 * Menu Class
 * 
 * Class object used to manage the display using the encoder.
 */
class Menu {
    private:
        MenuState _state;
        MenuCommand _result;
        Display display;
        Encoder knob;
        Button selectButton;
    public:
        Menu();
        void begin();
        void command(ControlCommand);
        MenuCommand update();
};