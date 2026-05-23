/* 
 * File:   AS5601.h
 * Author: msjh4b
 *
 * Created on October 15, 2025, 3:31 PM
 */

#ifndef AS5601_H
#define	AS5601_H
#define AS5601_SLA_ADDR 0x36
#define AS5601_RAW_ANG_REG 0x0C
#define AS5601_ANGLE_REG 0x0E

#ifdef __cplusplus
extern "C" {
#endif

#include "board.h"
#include <avr/interrupt.h>
#include "GPIO.h"
#include "TWI_master.h"

// RETURNS: A non-zero value if an error occurred.
uint8_t AS5601_quadrature_init(uint16_t ticks_per_revolution);

// RETURNS: The 16-bit value in the RAW_ANGLE register of the AS5601.
uint16_t AS5601_get_raw_angle(void);

// RETURNS: The 16-bit value in the ANGLE register of the AS5601.
uint16_t AS5601_get_angle(void);

#ifdef __cplusplus
}
#endif

#endif	/* AS5601_H */