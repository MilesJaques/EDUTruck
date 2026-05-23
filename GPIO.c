
/*
 * File:   GPIO_output.c
 * Authors: Miles Jaques
 *
 * Created on September 16, 2025, 1:01 PM
 */

#include "GPIO.h"

void GPIO_output_init(volatile GPIO_t* gpio, uint8_t pin_mask) {
    gpio->DDR |= pin_mask;
    gpio->PORT &= ~pin_mask;
    return;
}

void GPIO_output_set(volatile GPIO_t* gpio, uint8_t pin_mask) {
    gpio->PORT |= pin_mask;
}

void GPIO_output_clear(volatile GPIO_t* gpio, uint8_t pin_mask) {
    gpio->PORT &= ~(pin_mask);
}

void GPIO_output_toggle(volatile GPIO_t* gpio, uint8_t pin_mask) {
    gpio->PORT ^= pin_mask;
}

void GPIO_input_init(volatile GPIO_t* gpio, uint8_t pin_mask, uint8_t pullup_enable) {
    gpio->DDR &= ~pin_mask;
    if (pullup_enable == 0) {
        gpio->PORT &= ~pin_mask;
    } else {
        gpio->PORT |= pin_mask;
    }
}