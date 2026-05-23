/*
   File: board.h
   Author: Miles Jaques
   Date: 10/15/2025
*/

#ifndef BOARD_H
#define BOARD_H


#define F_CPU 16000000UL
#define OSC_DIV 1

#include "peripherals.h"

#define HOLD_SW_PORT PD
#define HOLD_SW_PIN_NUM 2
#define UNITS_SW_PORT PD
#define UNITS_SW_PIN_NUM 3
#define RESET_SW_PORT PD
#define RESET_SW_PIN_NUM 4

#define UNITS_SW_CM_SEL 0
#define UNITS_SW_IN_SEL (1<<UNITS_SW_PIN_NUM)
#define RESET_SW_PRESSED 0
#define HOLD_SW_PRESSED 0

// NOTE: The A and B outputs of the AS5601 must be on the same GPIO port
#define QUADRATURE_OUTPUT_PORT PC
#define QUADRATURE_A_PIN_NUM 0
#define QUADRATURE_B_PIN_NUM 1
#define QUADRATURE_A_PIN_MASK (1<<QUADRATURE_A_PIN_NUM)
#define QUADRATURE_B_PIN_MASK (1<<QUADRATURE_B_PIN_NUM)
#define AS5601_I2C_INTERFACE TWI0
//#define __vector_QUADRATURE_OUTPUT_ISR PCINT0_vect

#define PRINTING_PORT UART0
#endif