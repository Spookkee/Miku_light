#ifndef TIMER_SETUP_H
#define TIMER_SETUP_H

#include <stdint.h>
#include <stdbool.h>
#include <avr/io.h>
#include <avr/interrupt.h>

void timer_setup();
uint32_t getTimeMs();
bool PWMWrite(uint8_t pin, uint8_t value);

#endif