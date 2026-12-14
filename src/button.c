#include "button.h"

#define LONG_PRESS_DURATION 700
#define SUPER_LONG_PRESS_DURATION 3000
#define DEBOUNCE_DURATION 50

static uint32_t last_time_pressed = 0;

static bool debounce_confirmed(bool button_released, bool check_for_press);

button_state_t checkButtonPress(uint8_t button_pin) {
    typedef enum {
      IDLE, 
      HELD, 
      HELD_LONG, 
      HELD_SUPER_LONG
    } button_level_state;
    
    static button_level_state state = IDLE;

    bool button_released = (PINB & (1 << button_pin));

    static bool long_pressed = false;
    static bool super_long_pressed = false;

    uint32_t now = getTimeMs();
    uint32_t press_time_diff = now - last_time_pressed;

    switch(state){
        case IDLE:
            super_long_pressed = false;
            long_pressed = false;
            if(debounce_confirmed(!button_released, true)) state = HELD;
            break;

        case HELD:
            if(debounce_confirmed(button_released, false)){
                state = IDLE;
                return SHORT_PRESS;
            }
            
            if(press_time_diff > LONG_PRESS_DURATION) state = HELD_LONG;
            break;

        case HELD_LONG:
            if(debounce_confirmed(button_released, false)){
                state = IDLE;
            }

            if(!long_pressed){
                long_pressed = true;
                return LONG_PRESS;
            }

            if(press_time_diff > SUPER_LONG_PRESS_DURATION) state = HELD_SUPER_LONG;
            break;

        case HELD_SUPER_LONG:
            if(debounce_confirmed(button_released, false)){
                state = IDLE;
            }

            if(!super_long_pressed){
                super_long_pressed = true;
                return SUPER_LONG_PRESS;
            }
            break;
    }

    return NO_PRESS;
}


static bool debounce_confirmed(bool button_released, bool checking_for_press){
    uint32_t now = getTimeMs();
    static uint32_t last_time_released;
    uint32_t release_time_diff = now - last_time_released;

    static bool button_release_detected;

    if(button_released){

        if(!button_release_detected) {
            if(checking_for_press) last_time_pressed = now;

            last_time_released = now;
            button_release_detected = true;
        }
        else if(release_time_diff > DEBOUNCE_DURATION){
            button_release_detected = false;
            return true;
        }
    }

    if(release_time_diff > DEBOUNCE_DURATION){
        button_release_detected = false;
    }

    return false;
}