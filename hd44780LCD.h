/****************************************************************************
	File:		LCD.c
	Date:		7th January 2022
	Author:		Ovidiu Sabau, Modified by Miles Jaques
 */

#ifndef hd44780LCD_H
#define hd44780LCD_H

#ifdef __cplusplus
extern "C" {
#endif

#include "board.h"
#include <avr/io.h>
	#include <util/delay.h>
	
	#define NONE 255
	
	/* Data ports */
	#define lcd_Data_Port		PORTB
	#define lcd_Data_DDR		DDRB
	
	
	/* Data pins */
	#define lcd_D7_bit			PORTB3
	#define lcd_D7_pin			PINB
	#define lcd_D6_bit			PORTB2
	#define lcd_D5_bit			PORTB1
	#define lcd_D4_bit			PORTB0

	/* Control pins */
	#define lcd_Ctlr_Port		PORTD
	#define lcd_Ctlr_DDR		DDRD
	#define lcd_E_bit			  PORTD7
	#define lcd_RS_bit			PORTD6
	#define lcd_RW_bit			PORTD5

//	#define lcd_ONOFF_bit		PORTB0
	
	/* LCD module information */
	#define lcd_LineOne     0x00				// Start line 1
	#define lcd_LineTwo     0x40				// Start line 2

	/* LCD instructions */
	#define lcd_Clear           0b00000001		// Replace all characters with ASCII 'space'
	#define lcd_Home            0b00000010		// Return cursor to first position on first line
	#define lcd_EntryMode       0b00000110		// Shift cursor from left to right on read/write
	#define lcd_DisplayOff      0b00001000		// Turn display off
	#define lcd_DisplayOn       0b00001100		// Display on, cursor off, don't blink character
	#define lcd_FunctionReset   0b00110000		// Reset the LCD
	#define lcd_FunctionSet4bit 0b00101000		// 4-bit data, 2-line display, 5 x 7 font
	#define lcd_SetCursor       0b10000000		// Set cursor position

	/* Macros */
	#define set_RW_LOW_write	lcd_Ctlr_Port &= ~(1 << lcd_RW_bit)		// RW low = write
	#define set_RW_HIGH_read	lcd_Ctlr_Port |=  (1 << lcd_RW_bit)		// RW high = read
	
	#define set_RS_LOW_Instr	lcd_Ctlr_Port &= ~(1 << lcd_RS_bit)		// RS low = instruction
	#define set_RS_HIGH_Data	lcd_Ctlr_Port |=  (1 << lcd_RS_bit)		// RS high = data

	#define disable_E_Pin		lcd_Ctlr_Port &= ~(1 << lcd_E_bit)		// Disable E pin
	#define enable_E_Pin		lcd_Ctlr_Port |=  (1 << lcd_E_bit)		// Enable E pin
	
	#define set_D7_input		lcd_Data_DDR &= ~(1 << lcd_D7_bit)
	#define set_D7_output		lcd_Data_DDR |=  (1 << lcd_D7_bit)

	/* Function Prototypes */
	void lcd_write_4(uint8_t);
	void lcd_write_instruction_4f(uint8_t);
	void lcd_write_character_4f(uint8_t);
	void lcd_write_string_4f(uint8_t *);
	void lcd_init_4f(void);
	void lcd_check_BF_4(void);

	/* Custom functions */
	void initLCD(void);
	void configLCDPorts(void);
	
	void updateLCDScreen(uint8_t, char *, uint8_t, char *);
	void displayLCD_main(uint8_t, char *, uint8_t, char *);

#ifdef __cplusplus
}
#endif

#endif