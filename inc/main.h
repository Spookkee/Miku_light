#ifndef MAIN_H
#define MAIN_H

#include <avr/io.h>
#include <util/delay.h>

#include "PWM_and_timer_setup.h"
#include "button.h"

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

#endif