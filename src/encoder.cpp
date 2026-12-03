#include "encoder.h"

/**
 * Encoder Constructor
 * 
 * Function used to initialise the Encoder variables.
 */
Encoder::Encoder() :
    _unit(PCNT_UNIT_0),
    _countsPerStep(4),
    _position(0),
    _remainder(0),
    _started(false) {}

/**
 * Encoder Begin Function
 * 
 * Function used to setup the Encoder with the Pulse Counter.
 * 
 * @return true if pulse counter was set up properly
 */
bool Encoder::begin() {
    // Set the Pin Modes for A & B pins
    pinMode(PIN_A, INPUT);
    pinMode(PIN_B, INPUT);
    
    // Initialise Glitch Cycle & Pulse Counter Config
    uint16_t glitchFilterCycles = 1023;

    pcnt_config_t cfg = {};
    cfg.unit = _unit;
    cfg.counter_h_lim = INT16_MAX;
    cfg.counter_l_lim = INT16_MIN;

    // Channel 0: edges on A, direction decided by the level of B.
    cfg.channel = PCNT_CHANNEL_0;
    cfg.pulse_gpio_num = PIN_A;
    cfg.ctrl_gpio_num = PIN_B;
    cfg.pos_mode = PCNT_COUNT_INC;
    cfg.neg_mode = PCNT_COUNT_DEC;
    cfg.lctrl_mode = PCNT_MODE_KEEP;
    cfg.hctrl_mode = PCNT_MODE_REVERSE;
    if (pcnt_unit_config(&cfg) != ESP_OK) return false;

    // Channel 1: edges on B, direction decided by the level of A.
    cfg.channel = PCNT_CHANNEL_1;
    cfg.pulse_gpio_num = PIN_B;
    cfg.ctrl_gpio_num = PIN_A;
    cfg.pos_mode = PCNT_COUNT_INC;
    cfg.neg_mode = PCNT_COUNT_DEC;
    cfg.lctrl_mode = PCNT_MODE_REVERSE;
    cfg.hctrl_mode = PCNT_MODE_KEEP;
    if (pcnt_unit_config(&cfg) != ESP_OK) return false;

    if (glitchFilterCycles > 0) {
        if (glitchFilterCycles > 1023) glitchFilterCycles = 1023;
        pcnt_set_filter_value(_unit, glitchFilterCycles);
        pcnt_filter_enable(_unit);
    } else {
        pcnt_filter_disable(_unit);
    }

    pcnt_counter_pause(_unit);
    pcnt_counter_clear(_unit);
    pcnt_counter_resume(_unit);

    _position = 0;
    _remainder = 0;
    _started = true;
    return true;
}

/**
 * Encoder Position Function
 * 
 * Function used to get the current position of the encoder
 * 
 * @return current position
 */
int32_t Encoder::position() const { return _position; }

/**
 * Encoder Reset Function
 * 
 * Function used to reset the encoder's pulse counter.
 */
void Encoder::reset() {
    _position = 0;
    _remainder = 0;
    if (_started) {
        pcnt_counter_pause(_unit);
        pcnt_counter_clear(_unit);
        pcnt_counter_resume(_unit);
    }
}

/**
 * Encoder Set Counts Per Step Function
 * 
 * Function used to set the counts per set variable.
 * 
 * @param counts new counts per step
 */
void Encoder::setCountsPerStep(int8_t counts) { _countsPerStep = counts > 0 ? counts : 1; }

/**
 * Encoder Update Function
 * 
 * Function used to check the steps taken by the encoder.
 * 
 * @return steps taken
 */
int32_t Encoder::update() {
    if (!_started) return 0;

    // Read & clear so 16-bit hardware counter never reaches limit
    int16_t raw = 0;
    pcnt_get_counter_value(_unit, &raw);
    pcnt_counter_clear(_unit);

    _remainder += raw;
    int32_t steps = _remainder / _countsPerStep;
    _remainder -= steps * _countsPerStep;
    _position += steps;
    return steps;
}