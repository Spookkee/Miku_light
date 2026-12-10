#include "main.h"

#define GREEN PB0
#define WHITE PB1
#define BLUE PB3
#define RED PB4
#define BUTTON PB2

#define DEBUG PB5

int main() {
    // Set PORTB as output except for PB2 which is input
    DDRB = (1 << RED) | (1 << BLUE)| (1 << WHITE) | (1 << GREEN);
    DDRB &= ~(1 << BUTTON);

    PORTB = (1 << BUTTON); 
    timer_setup();

    state_t state = OFF;

    uint32_t last_time = 0;

    while (1) {

        uint32_t now = getTimeMs();
        if(now - last_time >= 1000){
            PORTB ^= (1 << BLUE); 
            last_time = now;
        }

        // Cycle through states when button is pressed
        // button_state_t button_state = checkButtonPress(BUTTON); 

        // switch (button_state){
        //     case NO_PRESS:
        //         break;
            
        //     case SHORT_PRESS:
        //         if(state == OFF){break;}

        //         state++;
        //         if (state > ALL){
        //             state = MIKU;
        //         }
        //         break;

        //     case LONG_PRESS:
        //         if(state == OFF){
        //             state = MIKU;
        //             break;
        //         }
        //         state = OFF;
        //         PORTB |= (1 << BLUE);
        //         break;
        // }
        
        // switch (state) {
        //     case OFF:
        //         PWMWrite(GREEN, 0);
        //         PWMWrite(WHITE, 0);
        //         PWMWrite(BLUE, 0);
        //         PWMWrite(RED, 0);
        //         // EXTRA: turn off the cpu
        //         break;
        //     case MIKU:
        //         PWMWrite(GREEN, 140);
        //         PWMWrite(WHITE, 0);
        //         PWMWrite(BLUE, 160);
        //         PWMWrite(RED, 0);
        //         break;
        //     case LEN:
        //         PWMWrite(GREEN, 140);
        //         PWMWrite(WHITE, 0);
        //         PWMWrite(BLUE, 0);
        //         PWMWrite(RED, 116);
        //         break;
        //     case RIN:
        //         PWMWrite(GREEN, 46);
        //         PWMWrite(WHITE, 0);
        //         PWMWrite(BLUE, 0);
        //         PWMWrite(RED, 114);
        //         break;
        //     case LUKA:
        //         PWMWrite(GREEN, 14);
        //         PWMWrite(WHITE, 0);
        //         PWMWrite(BLUE, 32);
        //         PWMWrite(RED, 99);
        //         break;
        //     case MEIKO:
        //         PWMWrite(GREEN, 0);
        //         PWMWrite(WHITE, 0);
        //         PWMWrite(BLUE, 0);
        //         PWMWrite(RED, 98);
        //         break;
        //     case KAITO:
        //         PWMWrite(GREEN, 0);
        //         PWMWrite(WHITE, 0);
        //         PWMWrite(BLUE, 166);
        //         PWMWrite(RED, 0);
        //         break;
        //     case ALL:
        //         PWMWrite(GREEN, 0);
        //         PWMWrite(WHITE, 152);
        //         PWMWrite(BLUE, 0);
        //         PWMWrite(RED, 0);
        //         break;
        // }
    }

    return 0;
}