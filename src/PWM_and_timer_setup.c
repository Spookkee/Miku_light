#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>
#include <stdbool.h>

volatile uint32_t time_ms_g = 0;

void timer_setup() {
    TCCR0A |= (1 << COM0A1) | (1 << COM0B1) | (1 << COM0A0) | (1 << COM0B0) | (1 << WGM00) | (1 << WGM01); // Set Timer/Counter Control Register A for Fast PWM mode
    TCCR0B |= (1 << CS01); // Set Timer/Counter Control Register B for prescaler 8

    TCCR1 = (1 << CS11) | (1 << CS10); // set prescaler to 4 and PWM on pin PB4
    GTCCR = (1 << PWM1B) | (1 << COM1B1) | (1 << COM1B0);
    OCR1C = 249; // Set the top value for Timer1 to achieve 1ms overflow

    TIMSK |= (1 << OCIE1A) | (1 << TOIE1); // Enable Timer1 overflow interrupt

    sei();
}

bool PWMWrite(uint8_t pin, uint8_t value){
    uint8_t PWM_value = 250 - value;

    switch(pin){
        case PB0:
            PWM_value >>= 1;
            if(PWM_value >= 125){
                return false;
            }
            if(PWM_value <= 0){
                TCCR0A &= ~(1 << COM0A1);
                return true;
            }
            TCCR0A |= (1 << COM0A1);
            OCR0A = PWM_value;
            return true;

        case PB1:
            PWM_value >>= 1;
            if(PWM_value >= 125){
                return false;
            }
            if(PWM_value <= 0){
                TCCR0A &= ~( (1 << COM0B1) | (1 << COM0B0) ); 
                return true;
            }
            TCCR0A |= ( (1 << COM0B1) | (1 << COM0B0) ); 
            OCR0B = PWM_value;
            return true;

        case PB3:
            if(PWM_value <= 0){
                TIMSK &= ~(1 << OCIE1A); 
                return true;
            }
            if(PWM_value >= 250){
                return false;
            }
            TIMSK |= (1 << OCIE1A);
            OCR1A = PWM_value;
            return true;

        case PB4:
            if(PWM_value <= 0){
                TCCR1 &= ~((1 << COM1B1) | (1 << COM1B0));
                return true;
            }
            if(PWM_value >= 250){
                return false;
            }
            TCCR1 |= ((1 << COM1B1) | (1 << COM1B0));
            OCR1B = PWM_value;
            return true;    
        
        default:
            return false;
    }
}

uint32_t getTimeMs() {
    uint32_t current_time;
    cli(); // Disable interrupts to ensure atomic read
    current_time = time_ms_g;
    sei(); // Re-enable interrupts
    return current_time;
}

ISR(TIMER1_OVF_vect){
    cli();
    time_ms_g++;
    PORTB &= ~(1 << PB3);
    sei();
}

ISR(TIMER1_COMPA_vect){
    cli();
    PORTB |= (1 << PB3); // Toggle PB3 on compare match
    sei();
}