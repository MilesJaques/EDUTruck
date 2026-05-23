
/* 
 * File: GPIO.h 
 * Authors: Miles Jaques
 */

#ifndef _GPIO_H
#define _GPIO_H

#ifdef __cplusplus
extern "C" {
#endif

#include "board.h"

// OUTPUT
// Initializes all outputs to 0
void GPIO_output_init(volatile GPIO_t* gpio, uint8_t pin_mask);
void GPIO_output_set(volatile GPIO_t* gpio, uint8_t pin_mask);
void GPIO_output_clear(volatile GPIO_t* gpio, uint8_t pin_mask);
void GPIO_output_toggle(volatile GPIO_t* gpio, uint8_t pin_mask);


// INPUT
// Enables the pull-up resistors if pullup_enable is a non-zero value, otherwise they are disabled.
void GPIO_input_init(volatile GPIO_t* gpio, uint8_t pin_mask, uint8_t pullup_enable);

// Inlined because I expect this function to be called a lot.
inline static uint8_t GPIO_read(volatile GPIO_t* gpio) {
    return gpio->PIN;
}

#ifdef __cplusplus
}
#endif

#endif