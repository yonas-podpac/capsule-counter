#include <Arduino.h>
#include <Preferences.h>
#include <U8g2lib.h>
using namespace std;

/* Controller Command */
struct ControlCommand {
    int count = 0;
    bool homed = false;
    string error = "";
};

/* Menu Command */
struct MenuCommand {
    int limit = 0;
    bool home = false;
};