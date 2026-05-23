/*
   File: UART.h
   Author: Miles Jaques, Henry Huels
   Date: 09/28/2025 17:28
*/

#ifndef UART_H
#define UART_H

#ifdef __cplusplus
extern "C" {
#endif

#include "board.h"

typedef enum {
    UART_OK=0, UART_NO_RCV, UART_ERR
} UART_STATUS;

// Initializes a USART module with the specified baud rate, no parity bit, asynchronous mode, rx and tx enabled, and 8-bit character size.
uint8_t UART_init(volatile UART_t* uart, uint32_t baud_rate);

// Blocking function that transmits one byte using the specified UART module
// Return: The entire USART Control-Status Register A for the specified UART module.
uint8_t UART_transmit(volatile UART_t* uart, uint8_t send_val);

// Blocking function that receives one byte using the specified UART module.
// Return: The entire USART Control-Status Register A for the specified UART module
uint8_t UART_receive(volatile UART_t* uart, uint8_t* rcvd_byte);

// Non-blocking function that returns a status byte to determine if data was written to rcvd_byte
// Return: A UART_STATUS type byte where UART_OK means data was written to rcvd_byte, UART_NO_RVC means there was no data
//         in the rx buffer, and UART_ERR means no data was received and there was a frame error, parity error, or data overrun error.
UART_STATUS UART_receive_nb(volatile UART_t* uart, uint8_t* rcvd_byte);

#ifdef __cplusplus
}
#endif

#endif