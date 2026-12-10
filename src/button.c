#include <avr/io.h>
#include <avr/interrupt.h>
#include "button.h"
#include "PWM_and_timer_setup.h"
#include <stdint.h>
#include <stdbool.h>

#define LONG_PRESS_DURATION 700
#define DEBOUNCE_DURATION 50

uint32_t last_time_pressed_g = 0;

button_state_t checkButtonPress(uint8_t button_pin) {
    static bool waiting = false;
    static bool long_pressed = false;
    uint32_t now = getTimeMs();

    if(!waiting){
        if(!(PINB & (1 << button_pin))){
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
        if(!long_pressed){
          long_pressed = true;
          return LONG_PRESS;
        }
        return NO_PRESS;
    }

    if(!(PINB & (1 << button_pin)) && !long_pressed){
        waiting = false;
        long_pressed = false;
        return SHORT_PRESS;
    }
    return NO_PRESS;
}