#include "main.h"

typedef enum {
    OFF,
    MIKU,
    LEN,
    RIN,
    LUKA,
    MEIKO,
    KAITO,
    ALL
} state_t;

int main() {
    // Set PORTB as output except for PB2 which is input
    DDRB = (1 << PB4) | (1 << PB3)| (1 << PB1) | (1 << PB0);
    DDRB &= ~(1 << PB2);

    PORTB = (1 << PB2); 

    state_t state = OFF;

    while (1) {

        //cycle through states when button is pressed
        if(PINB & (1 << PB2)) {
            _delay_ms(200); // Debounce delay
            

            if(PINB & (1 << PB2)){
                buttonPressed = true;
            }
        }
        
        switch (state) {
            case OFF:
                
                break;
            case MIKU:

                break;
            case LEN:
                
                break;
            case RIN:
                
                break;
            case LUKA:
                
                break;
            case MEIKO:
                
                break;
            case KAITO:
                
                break;
            case ALL:
                
                break;
        }
    }

    return 0;
}