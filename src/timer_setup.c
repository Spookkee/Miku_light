#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>

volatile uint32_t time_ms = 0;

void timer_setup() {
    TCCR0A |= (1 << COM0A1) | (1 << COM0B1) | (1 << WGM00) | (1 << WGM01); // Set Timer/Counter Control Register A for Fast PWM mode
    TCCR0B |= (1 << CS01); // Set Timer/Counter Control Register B for prescaler 8

    TCCR1 |= (1 << COM1B1) | (1 << CS12); // Set Timer/Counter Control Register A for Fast PWM mode
    OCR1C = 124; // Set the top value for Timer1 to achieve 1ms overflow

    TIMSK |= (1 << OCIE1A) | (1 << TOIE1); // Enable Timer1 overflow interrupt

    sei();
}

uint32_t get_time_ms() {
    uint32_t current_time;
    cli(); // Disable interrupts to ensure atomic read
    current_time = time_ms;
    sei(); // Re-enable interrupts
    return current_time;
}

ISR(TIMER1_OVF_vect){
    cli();
    time_ms++;
    PORTB |= (1 << PB3);
    sei();
}

ISR(TIMER1_COMPA_vect){
    cli();
    PORTB &= ~(1 << PB3); // Toggle PB3 on compare match
    sei();

}