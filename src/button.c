#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include "button.h"
#include "timer_setup.h"
#include <stdint.h>

#define LONG_PRESS_DURATION 2000
#define DEBOUNCE_DURATION 200

last_time_pressed_g = 0;

typedef enum {
    NO_PRESS,
    SHORT_PRESS,
    LONG_PRESS
} button_state_t;

button_state_t checkButtonPress() {
    static bool waiting = false;
    uint32_t now = getTimeMs();

    if(!waiting){
        if((PINB & (1 << PB2))){
           return NO_PRESS;
        }
        last_time_pressed_g = now;
        waiting = true;
        return NO_PRESS;
    }

    if(now - last_time_pressed_g <= DEBOUNCE_DURATION) { 
        return NO_PRESS;
    }

    if(now - last_time_pressed_g >= LONG_PRESS_DURATION) { 
        waiting = false;
        return LONG_PRESS;
    }

    if((PINB & (1 << PB2))){
        waiting = false;
        return SHORT_PRESS;
    }

}



