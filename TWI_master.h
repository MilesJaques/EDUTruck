/* 
 * File:   TWI_master.h
 * Authors: Miles Jaques, Henry Huels
 *
 * Created on November 1, 2025, 12:40 PM
 */

#ifndef TWI_MASTER_H
#define	TWI_MASTER_H

#ifdef __cplusplus
extern "C" {
#endif

#include "peripherals.h"

typedef enum {
    TWI_OK=0,TWI_TIMEOUT=1,TWI_BUS_BUSY=2,TWI_CLOCK_ERR=3,TWI_BAD_RESPONSE=4,TWI_STA_ERR=5,
} TWI_STATUS_t;

// Initializes the TWI module with a frequency of 50kHz.
TWI_STATUS_t TWI_master_init(volatile TWI_t* twi, uint32_t i2c_freq);

// Reads from a TWI device without specifying an internal address.
TWI_STATUS_t TWI_master_receive(volatile TWI_t* twi, uint8_t device_addr, uint16_t num_bytes, uint8_t* rec_arr);

// Writes to a TWI device. The internal address must be the first byte of tx_arr.
TWI_STATUS_t TWI_master_transmit(volatile TWI_t* twi, uint8_t device_addr, uint16_t num_bytes, uint8_t* tx_arr);

#ifdef __cplusplus
}
#endif

#endif	/* TWI_MASTER_H */

