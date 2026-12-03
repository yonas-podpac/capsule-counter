#include "config.h"
#include "driver/pcnt.h"

// Encoder Definitions
#define PIN_A 34
#define PIN_B 39

/**
 * Encoder Class
 * 
 * Class object used to control the ENS22S001 quadrature encoder.
 */
class Encoder {
    private:
        pcnt_unit_t _unit;
        int8_t _countsPerStep;
        int32_t _position;
        int32_t _remainder;
        bool _started;
    public:
        Encoder();
        bool begin();
        int32_t position () const;
        void reset();
        void setCountsPerStep(int8_t);
        int32_t update();
};