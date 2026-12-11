#include "config.h"
#include "drawer.h"

/* Screens */
enum class Screen {
    BOOT,
    HOMING,
};

/**
 * Display Class
 * 
 * Class object used to manage the display items.
 */

 class Display {
    private:
        Drawer drawer;
        Screen screen;
        DrawConfig cfg;
        bool redraw;
        void drawBootScreen();
        void drawHomingScreen();
    public:
        Display();
        void begin();
        void update();
 };