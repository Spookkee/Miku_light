#include "PWM_and_timer_setup.h"

static volatile uint32_t time_ms_g = 0;

void timer_setup() {
    //Set up the compare match register OCR1A to be at the top in order to drive the LED low
    OCR1A = 249;

    TCCR0A |= (1 << COM0A1) | (1 << COM0B1) | (1 << WGM00) | (1 << WGM01); // Set Timer/Counter Control Register A for Fast PWM mode
    TCCR0B |= (1 << CS00); // Set Timer/Counter Control Register B for prescaler 8

    TCCR1 = (1 << CTC1) | (1 << CS11) | (1 << CS10); // set prescaler to 4 and PWM on pin PB4
    GTCCR = (1 << PWM1B) | (1 << COM1B1);
    OCR1C = 249; // Set the top value for Timer1 to achieve 1ms overflow

    TIMSK |= (1 << TOIE1); // Enable Timer1 overflow interrupt 

    sei();
}

bool PWMWrite(uint8_t pin, uint8_t value){
    uint8_t PWM_value;

    switch(pin){
        case PB0:
            if(value == 0){
                TCCR0A &= ~(1 << COM0A1);
                return true;
            }
            TCCR0A |= (1 << COM0A1);
            OCR0A = value;
            return true;

        case PB1:
            if(value == 0){
                TCCR0A &= ~(1 << COM0B1);
                return true;
            }
            TCCR0A |= (1 << COM0B1);
            OCR0B = value;
            return true;

        case PB3:
            PWM_value = 249 - value;
            if((PWM_value >= 250)){
                return false;
            }
            if(PWM_value == 249){
                TIMSK &= ~(1 << OCIE1A); 
                return true;
            }
            TIMSK |= (1 << OCIE1A);
            OCR1A = PWM_value;
            return true;

        case PB4:
            if((value >= 250)){
                return false;
            }
            OCR1B = value;
            return true;    
        
        default:
            return false;
    }
}

uint32_t getTimeMs() {
    uint32_t current_time;
    cli();
    current_time = time_ms_g;
    sei();
    return current_time;
}

ISR(TIMER1_OVF_vect){
    time_ms_g++;
    PORTB &= ~(1 << PB3);
}

ISR(TIMER1_COMPA_vect){
    PORTB |= (1 << PB3); // Toggle PB3 on compare match
}