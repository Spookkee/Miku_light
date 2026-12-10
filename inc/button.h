#ifndef BUTTON_H
#define BUTTON_H

#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>
#include <stdbool.h>
#include "PWM_and_timer_setup.h"

typedef enum {
    NO_PRESS,
    SHORT_PRESS,
    LONG_PRESS
} button_state_t;

button_state_t checkButtonPress(uint8_t button_pin); 

#endif