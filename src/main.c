#include "main.h"

#define GREEN PB0
#define WHITE PB1
#define BLUE PB3
#define RED PB4
#define BUTTON PB2

int main() {
    // Set PORTB as output except for PB2 which is input
    DDRB = (1 << RED) | (1 << BLUE)| (1 << WHITE) | (1 << GREEN);
    DDRB &= ~(1 << BUTTON);

    PORTB = (1 << BUTTON);
    PORTB &= ~( (1 << WHITE) | (1 << GREEN));  
    timer_setup();

    state_t state = OFF;
    bool secret_miku_mode = false;

    while (1) {

        // Cycle through states when button is pressed
            button_state_t button_state = checkButtonPress(BUTTON); 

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
                
                case SUPER_LONG_PRESS:
                    secret_miku_mode = !secret_miku_mode;
                    state = MIKU;
                    break;
            }

            // Keep in mind the LEDs on the test jig are 10% higher than what will be on the pcb so expect darker colours
            
            switch (state) {
                case OFF:
                        PWMWrite(GREEN, 0);
                        PWMWrite(WHITE, 0);
                        PWMWrite(BLUE, 0);
                        PWMWrite(RED, 0);
                    break;
                case MIKU:
                        if(secret_miku_mode){
                            PWMWrite(GREEN, 140);
                            PWMWrite(WHITE, 0);
                            PWMWrite(BLUE, 160);
                            PWMWrite(RED, 0);
                        }
                        else{
                            PWMWrite(GREEN, 160);
                            PWMWrite(WHITE, 0);
                            PWMWrite(BLUE, 7);
                            PWMWrite(RED, 0);
                        }
                    break;
                case LEN:
                        PWMWrite(GREEN, 140);
                        PWMWrite(WHITE, 0);
                        PWMWrite(BLUE, 0);
                        PWMWrite(RED, 116);
                    break;
                case RIN:
                        PWMWrite(GREEN, 46);
                        PWMWrite(WHITE, 0);
                        PWMWrite(BLUE, 0);
                        PWMWrite(RED, 114);
                    break;
                case LUKA:
                        PWMWrite(GREEN, 14);
                        PWMWrite(WHITE, 0);
                        PWMWrite(BLUE, 32);
                        PWMWrite(RED, 99);
                    break;
                case MEIKO:
                        PWMWrite(GREEN, 0);
                        PWMWrite(WHITE, 0);
                        PWMWrite(BLUE, 0);
                        PWMWrite(RED, 98);
                    break;
                case KAITO:
                        PWMWrite(GREEN, 0);
                        PWMWrite(WHITE, 0);
                        PWMWrite(BLUE, 190);
                        PWMWrite(RED, 0);
                    break;
                case ALL:
                        PWMWrite(GREEN, 0);
                        PWMWrite(WHITE, 170);
                        PWMWrite(BLUE, 0);
                        PWMWrite(RED, 0);
                    break;
            }
        }

    return 0;
}