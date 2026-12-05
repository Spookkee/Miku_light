#include "main.h"

int main() {
    // Set PORTB as output except for PB2 which is input
    DDRB = (1 << PB4) | (1 << PB3)| (1 << PB1) | (1 << PB0);
    DDRB &= ~(1 << PB2);

    PORTB = (1 << PB2); 

    state_t state = OFF;

    while (1) {

        //cycle through states when button is pressed
        button_state_t button_state = checkButtonPress(); 

        switch (button_state){
            case NO_PRESS:
                break;
            
            case SHORT_PRESS:
                if(state == OFF){break;}

                state++;
                if (state > ALL){
                    state = MIKU;
                }
                break;

            case LONG_PRESS:
                if(state == OFF){
                    state = MIKU;
                    break;
                }
                state = OFF;
                break;
        }
        
        switch (state) {
            case OFF:
                PWMWrite(PB0, 0);
                PWMWrite(PB1, 0);
                PWMWrite(PB3, 0);
                PWMWrite(PB4, 0);
                // EXTRA: turn off the cpu
                break;
            case MIKU:
                PWMWrite();
                PWMWrite();
                PWMWrite();
                PWMWrite();
                break;
            case LEN:
                PWMWrite();
                PWMWrite();
                PWMWrite();
                PWMWrite();
                break;
            case RIN:
                PWMWrite();
                PWMWrite();
                PWMWrite();
                PWMWrite();
                break;
            case LUKA:
                PWMWrite();
                PWMWrite();
                PWMWrite();
                PWMWrite();
                break;
            case MEIKO:
                PWMWrite();
                PWMWrite();
                PWMWrite();
                PWMWrite();
                break;
            case KAITO:
                PWMWrite();
                PWMWrite();
                PWMWrite();
                PWMWrite();
                break;
            case ALL:
                PWMWrite();
                PWMWrite();
                PWMWrite();
                PWMWrite();
                break;
        }
    }

    return 0;
}