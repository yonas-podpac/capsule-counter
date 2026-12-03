#include "config.h"
#include "drawer.h"

/**
 * Display Class
 * 
 * Class object used to manage the display items.
 */

 class Display {
    private:
        Drawer drawer;
        bool redraw;
    public:
        Display();
        void begin();
        void update();
 };