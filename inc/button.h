#ifndef BUTTON_H
#define BUTTON_H

typedef enum {
    NO_PRESS,
    SHORT_PRESS,
    LONG_PRESS
} button_state_t;

button_state_t checkButtonPress(uint8_t button_pin); 

#endif