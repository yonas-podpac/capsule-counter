#include "config.h"
#include "settings.h"

// Drawer Definitions
#define CLOCK_PIN 21        // U8G2 Clock Pin
#define DATA_PIN 19         // U8G2 Data Pin
#define CS_PIN 18           // U8G2 Chip Select Pin

// Drawing Configuration Structure
struct DrawConfig {
    string title_1 = "";
    string title_2 = "";
    const uint8_t* title_font = u8g2_font_6x10_tf;
    int title_x_buffer = 0;
    int title_y_buffer = 0;
    string line_1 = "";
    const uint8_t* line_1_font = u8g2_font_6x10_tf;
    int line_1_x_buffer = 0;
    int line_1_y_buffer = 0;
    string line_2 = "";
    const uint8_t* line_2_font = u8g2_font_6x10_tf;
    int line_2_x_buffer = 0;
    int line_2_y_buffer = 0;
    string line_3 = "";
    const uint8_t* line_3_font = u8g2_font_6x10_tf;
    int line_3_x_buffer = 0;
    int line_3_y_buffer = 0;
    string line_4 = "";
    const uint8_t* line_4_font = u8g2_font_6x10_tf;
    int line_4_x_buffer = 0;
    int line_4_y_buffer = 0;
    string line_5 = "";
    const uint8_t* line_5_font = u8g2_font_6x10_tf;
    int line_5_x_buffer = 0;
    int line_5_y_buffer = 0;
    int status = -1;
    string control_1 = "";
    string control_2 = "";
};

/**
 * Drawer Class
 * 
 * Class used to control what is drawn on the XC4617 display. The 
 * class uses the U8G2 library to draw on the display.
 */
class Drawer {
    private:
        U8G2_ST7920_128X64_F_SW_SPI u8g2;       // Dot Matrix Controller
    public:
        Drawer();
        void begin();
        void draw(DrawConfig);
};