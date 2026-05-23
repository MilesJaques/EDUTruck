/*
   File: peripherals.h
   Author: Miles Jaques
   Date: 09/28/2025 17:06
*/
#ifndef PERIPHERALS_H
#define PERIPHERALS_H
#include <avr/io.h>
#include <stdint.h>
// Refer to https://ww1.microchip.com/downloads/en/DeviceDoc/40001908A.pdf pg. 238 for
// detailed register descriptions.
typedef struct {
  volatile uint8_t UCSRA;
  volatile uint8_t UCSRB;
  volatile uint8_t UCSRC;
  volatile uint8_t UCSRD;
  volatile uint8_t UBRRL;
  volatile uint8_t UBRRH;
  volatile uint8_t UDR;
} UART_t;

typedef struct {
    volatile uint8_t PIN;
    volatile uint8_t DDR;
    volatile uint8_t PORT;
} GPIO_t;

// typedef struct {
//     volatile uint8_t SPCR;
//     volatile uint8_t SPSR;
//     volatile uint8_t SPDR;
// } SPI_t;

typedef struct {
    volatile uint8_t _TWBR;
    volatile uint8_t _TWSR;
    volatile uint8_t _TWAR;
    volatile uint8_t _TWDR;
    volatile uint8_t _TWCR;
    volatile uint8_t _TWAMR;
} TWI_t;

typedef struct {
    volatile uint8_t TCCRA;
    volatile uint8_t TCCRB;
    volatile uint8_t TCCRC;
             uint8_t reserved_byte;
    volatile uint8_t TCNTL;
    volatile uint8_t TCNTH;
    volatile uint8_t ICRL;
    volatile uint8_t ICRH;
    volatile uint8_t OCRAL;
    volatile uint8_t OCRAH;
    volatile uint8_t OCRBL;
    volatile uint8_t OCRBH;
} TC_module_t;

// #define TC1 ((volatile TC_module_t* ) 0x80)
// #define TC3 ((volatile TC_module_t* ) 0x90)
// #define TC4 ((volatile TC_module_t* ) 0xA0)

#define TWI0 ((volatile TWI_t *) 0xB8)

 // from ATmega328p datasheet
#define UART0 ((volatile UART_t *)(0xC0U))
#define UART1 ((volatile UART_t *)(0xC8U))
#define UART2 ((volatile UART_t *)(0xD0U))
#define UART_RXEN (1<<4)
#define UART_TXEN (1<<3)
#define UART_CHAR_SIZE8 (0x06)

#define PB ((volatile GPIO_t *)(&PINB))
#define PC ((volatile GPIO_t *)(&PINC))
#define PD ((volatile GPIO_t *)(&PIND))

#define SPI0 ((volatile SPI_t *)(0x4CU))
#define SPI1 ((volatile SPI_t* )(0xACU))

#define SPI0_SCK_PORT PB
#define SPI0_SCK_PIN 7
#define SPI0_MOSI_PIN 5
#define SPI0_MOSI_PORT PB
#define SPI0_SCk_PORT PB
#define SPI0_SCK_PIN 7
#define SPI1_MOSI_PIN 3
#define SPI1_MOSI_PORT PE
#define SPI1_SCK_PORT PD
#define SPI1_SCK_PIN 7
#define SPI1_SCK_PIN 7
#define SPI1_SCK_PORT PD
#define SPI0_CPOL 0
#define SPI0_CPHA 1
#define SPI1_CPHA 0
#define SPI1_CPOL 0
//#define SPI_DORD 0
#define SPI_EN (1<<6)
#define SPI_MSTR (1<<4)
#define SPI_CPHA (1<<2)
#define SPI_CPOL (1<<3)
#define SPI_DORD (1<<5)
#define SPI_INT_ENABLE (1<<7)
#define SPIF 7

#define TWI0_PORT PORTC
#define TWI0_DDR DDRC
#define TWI0_PIN_MASK ((1<<4)|(1<<5))

#endif