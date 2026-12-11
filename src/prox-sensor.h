#include "config.h"

// Define Proximity Sensor Signal Pin
#define PROX_PIN 22

/**
 * Proximity Sensor Class
 * 
 * Class used to get readings from the PSD1202-NP Hall-effect sensor.
 */
class ProximitySensor {
    private:
        static ProximitySensor* instance;
        int _lastState;
        bool _active;
        bool isTriggered();
    public:
        ProximitySensor();
        void begin();
        void activate();
        void deactivate();
        bool update();
};