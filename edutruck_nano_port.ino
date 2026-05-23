
/*
 * File:   main.c
 * Author: Miles Jaques
 *
 * Created on October 15, 2025, 3:58 PM
 */
#include "AS5601.h"
#include "GPIO.h"
#include <util/delay.h>
#include "UART.h"
#include "UART_Print.h"
#include "hd44780LCD.h"
#include <stdio.h>

#define Q10_SCALE 1024
#define TICKS_PER_REVOLUTION 512

// requirements +- 0.005cm accuracy
// this means we need at least 8 bits of fraction
// therefore, this variable is in the Q21.10 format
// 21 bits of whole number, 10 bits of fraction, 1 sign bit = 32 bits
volatile int32_t g_abs_distance;
// min distance is subject to change based on wheel size
const int32_t g_min_distance = 0x00000007;
const int32_t g_cm_to_in = 0x0000a29; // 2.54
volatile uint8_t g_encoder_state;
uint8_t g_hold_flag = 0;
const int8_t state_distance_table[16] = {
    0,//0
    -1,//1
    1,//2
    0,//3
    1,//4
    0,//5
    0,//6
    -1,//7
    -1,//8
    0,//9
    0,//10
    1,//11
    0,//12
    1,//13
    -1,//14
    0//15
};

/* explanation of the above table
 state(A,B), value
HL	    10
HH	    11
LH	    01
LL	    00
--------------------------------------
state change,   val, 	direction
HL->HH		1011	1
HH->HL		1110	-1
HH->LH		1101	1
LH->HH		0111	-1
LH->LL		0100	1
LL->LH		0001	-1
LL->HL		0010	1
HL->LL		1000	-1
 */

ISR(PCINT1_vect) {
    // the pin change interrupt flag is cleared by hardware

    // make room in the buffer for the new state
    g_encoder_state = g_encoder_state << 2;
    
    // read the new state and add it to the buffer
    uint8_t new_state = GPIO_read(QUADRATURE_OUTPUT_PORT) & QUADRATURE_B_PIN_MASK;
    new_state = new_state >> QUADRATURE_B_PIN_NUM;
    uint8_t temp8 = GPIO_read(QUADRATURE_OUTPUT_PORT) & QUADRATURE_A_PIN_MASK;
    temp8 = temp8 >> QUADRATURE_A_PIN_NUM;
    temp8 = temp8 << 1;
    new_state |= temp8;
    g_encoder_state |= new_state;
    g_encoder_state &= 0x0f;
    
    // update the global distance counter
    g_abs_distance += g_min_distance*state_distance_table[g_encoder_state];

}

char* g_print_buffer;

int main(void) {
    // DEBUGGING INIT
    UART_init(PRINTING_PORT, 9600);
    char* print_buffer = export_print_buffer();
    g_print_buffer = print_buffer;
    //UART_transmit_string(PRINTING_PORT, print_buffer, 0);
    //DDRC = 128;
    uint8_t init_err;
    
    // ENCODER INIT
    uint8_t inches_select;
    int32_t prev_dist = 0;
    init_err = AS5601_init(TICKS_PER_REVOLUTION);
    sprintf(print_buffer, "encoder_err:%u\n\r", init_err);
    UART_transmit_string(PRINTING_PORT, print_buffer, 0);
    
    // USER INPUT INIT
    //void GPIO_input_init(volatile GPIO_t* gpio, uint8_t pin_mask, uint8_t pullup_enable);
    GPIO_input_init(UNITS_SW_PORT, 1<<UNITS_SW_PIN_NUM, 1);
    GPIO_input_init(HOLD_SW_PORT, 1<<HOLD_SW_PIN_NUM, 1);
    GPIO_input_init(RESET_SW_PORT, 1<<RESET_SW_PIN_NUM, 1);

    // DISPLAY INIT
    initLCD();
    sei();
    
    for (;;) {
      
      // uint16_t raw_angle = AS5601_get_angle();
      // sprintf(print_buffer, "angle:%u\n\r", raw_angle);
      // _delay_ms(500);
      // UART_transmit_string(PRINTING_PORT, print_buffer, 0);
        
        if ((GPIO_read(HOLD_SW_PORT)&(1<<HOLD_SW_PIN_NUM)) == HOLD_SW_PRESSED) {
            g_hold_flag = ~g_hold_flag;
            _delay_ms(255);
        }
        if (g_hold_flag) {continue;}
        
        if ((GPIO_read(RESET_SW_PORT)&(1<<RESET_SW_PIN_NUM)) == RESET_SW_PRESSED) {
            g_abs_distance = 0;
            _delay_ms(255);
        }
        
        // check for new data
        if (prev_dist != g_abs_distance) {
            cli();
            int32_t tmp_abs_distance = g_abs_distance;
            sei();
            prev_dist = tmp_abs_distance;

            // use correct units 
            if ((GPIO_read(UNITS_SW_PORT)&(1<<UNITS_SW_PIN_NUM)) == UNITS_SW_IN_SEL) {
                inches_select = 0xff;
                tmp_abs_distance *= Q10_SCALE;
                tmp_abs_distance /= g_cm_to_in;
            } else {
              inches_select = 0;
            }

            // format the number and write to display
            int32_t integer = tmp_abs_distance / Q10_SCALE;
            int32_t fraction = tmp_abs_distance % Q10_SCALE;
            uint8_t negative = 0;
            if (fraction < 0) {
                negative = 1;
                fraction = -fraction;
            }
            // we will use 3 decimal places
            fraction = (fraction * 1000 + (Q10_SCALE/2)) / Q10_SCALE;
            if (negative == 1) {
                integer = -integer;
                if (inches_select == 0) {
                  sprintf(print_buffer, "-%ld.%03ldcm", integer, fraction);
                } else {
                  sprintf(print_buffer, "-%ld.%03ldin", integer, fraction);
                }
            } else {
                if (inches_select == 0) {
                  sprintf(print_buffer, "% ld.%03ldcm", integer, fraction);
                } else {
                  sprintf(print_buffer, "% ld.%03ldin", integer, fraction);
                }
            }
            lcd_write_instruction_4f(lcd_SetCursor | lcd_LineOne);
            lcd_write_string_4f(print_buffer);
            //UART_transmit_string(PRINTING_PORT, print_buffer, 0);
        }
        
    }
    return;
}