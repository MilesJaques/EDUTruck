/* 
 * File:   SPI.h
 * Author: msjh4b
 *
 * Created on October 16, 2025, 3:46 PM
 */

#ifndef SPI_H
#define	SPI_H
#include "peripherals.h"

// Initializes the specified SPI port with the following configuration:
// MOSI and SCK as outputs based on the SPI_ defines in peripherals.h
// sets the SPI clock frequency
// sets the clock polarity to sample on the rising or falling edge as specified in peripherals.h
// sets the clock phase to sample on the first or second edge after starting a transfer
// sets DORD to 0
// RETURN: a non-zero value when the desired frequency could not be reached
uint8_t SPI_master_init(volatile SPI_t* spi, uint32_t sck_freq);

// Starts a transfer by writing to SPDR and waits until the SPIF bit is set,
// then reads SPDR and writes that value to rcvd_value.
// RETURN: none
void SPI_transfer(volatile SPI_t* spi, uint8_t send_val, uint8_t* rcvd_value);

#endif	/* SPI_H */

