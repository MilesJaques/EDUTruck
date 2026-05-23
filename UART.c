

/*
   File: UART.c
   Author: Miles Jaques
   Date: 09/28/2025 17:36
*/

#include "UART.h"

uint8_t UART_init(volatile UART_t* uart, uint32_t baud_rate) {
  uart->UCSRA = 0; // clear all flags and clear relevant config bits
  uart->UCSRB = UART_RXEN | UART_TXEN;
  uart->UCSRC = UART_CHAR_SIZE8;
  uart->UCSRD = 0; // none of these options are used

  uint16_t ubrr = (uint16_t)((((F_CPU/OSC_DIV)+(8UL*baud_rate))/(16UL*baud_rate))-1);
  uart->UBRRH = ubrr/256;
  uart->UBRRL = ubrr%256;
  return uart->UBRRL;
}

uint8_t UART_transmit(volatile UART_t* uart, uint8_t send_val) {
  volatile uint8_t data_ready;
  do {
    data_ready = uart->UCSRA & (1<<UDRE0);
  } while(data_ready == 0);
  uart->UDR = send_val;
  return uart->UCSRA;
}

uint8_t UART_receive(volatile UART_t* uart, uint8_t* rcvd_byte) {
  volatile uint8_t rx_complete;
  do {
    rx_complete = uart->UCSRA & (1<<RXC0);
} while(rx_complete == 0);
  *rcvd_byte = uart->UDR;
  return uart->UCSRA;
}

UART_STATUS UART_receive_nb(volatile UART_t* uart, uint8_t* rcvd_byte) {
    if (uart->UCSRA & (1<<RXC0)) {
        *rcvd_byte = uart->UDR;
        return UART_OK;
    }
    if (uart->UCSRA & (0x7<<2)) { // see ATmega324pb datasheet for a description of UCSRA error bits
        return UART_ERR;
    }
    return UART_NO_RCV;
}
