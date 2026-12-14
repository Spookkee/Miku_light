#include "button.h"

#define LONG_PRESS_DURATION 700
#define SUPER_LONG_PRESS_DURATION 3000
#define DEBOUNCE_DURATION 70

button_state_t checkButtonPress(uint8_t button_pin) {
    typedef enum {IDLE, PRESSED, LONG_PRESSED, SUPER_LONG_PRESSED} button_level_state;
    static button_level_state state = IDLE;

    bool button_released = (PINB & (1 << button_pin));
    bool button_pressed = !button_released;

    static bool button_release_detected = false;
    static bool button_press_detected = false;

    static bool long_pressed = false;
    static bool super_long_pressed = false;

    uint32_t now = getTimeMs();
    static uint32_t last_time_pressed = 0;
    static uint32_t last_time_released = 0;
    uint32_t press_time_diff = now - last_time_pressed;
    uint32_t release_time_diff = now - last_time_released;

    switch(state){
      case IDLE:
      long_pressed = false;
      super_long_pressed = false;
        if(button_pressed){
          if(!button_press_detected) {
            last_time_pressed = now;
            button_press_detected = true;
          }
          else if(press_time_diff > DEBOUNCE_DURATION){
            button_press_detected = false;
            state = PRESSED;
          }
        }

        if(!button_pressed && (press_time_diff > DEBOUNCE_DURATION)) button_press_detected = false;

        return NO_PRESS;
        break;

      case PRESSED:

        if(button_released){
          if(!button_release_detected) {
            last_time_released = now;
            button_release_detected = true;
          }
          else if(release_time_diff > DEBOUNCE_DURATION){
            button_release_detected = false;
            state = IDLE;
            return SHORT_PRESS;
          }
        }
        
        if(!button_released && (release_time_diff > DEBOUNCE_DURATION)){
          button_release_detected = false;
        }

        if(press_time_diff > LONG_PRESS_DURATION) state = LONG_PRESSED;

        return NO_PRESS;
        break;

      case LONG_PRESSED:
        if(button_released){
          if(!button_release_detected) {
            last_time_released = now;
            button_release_detected = true;
          }
          else if(release_time_diff > DEBOUNCE_DURATION){
            button_release_detected = false;
            state = IDLE;
          }
        }
        
        if(!button_released && (release_time_diff > DEBOUNCE_DURATION)) button_release_detected = false;

        if(press_time_diff > SUPER_LONG_PRESS_DURATION) state = SUPER_LONG_PRESSED;

        if(!long_pressed){
          long_pressed = true;
          return LONG_PRESS;
        }
        
        return NO_PRESS;
        break;

      case SUPER_LONG_PRESSED:
        if(button_released){
          if(!button_release_detected) {
            last_time_released = now;
            button_release_detected = true;
          }
          else if(release_time_diff > DEBOUNCE_DURATION){
            button_release_detected = false;
            state = IDLE;
          }
        }
        
        if(!button_released && (release_time_diff > DEBOUNCE_DURATION)) button_release_detected = false;

        if(!super_long_pressed){
          super_long_pressed = true;
          return SUPER_LONG_PRESS;
        }
        
        return NO_PRESS;
        break;
    }
}
