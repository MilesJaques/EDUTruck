// Author: Miles Jaques
// Date: 10/15/2025

#include "AS5601.h"
extern volatile int32_t g_abs_distance;
extern volatile uint8_t g_encoder_state;

uint8_t AS5601_quadrature_init(uint16_t ticks_per_revolution) {
    // read the initial state
    GPIO_input_init(QUADRATURE_OUTPUT_PORT, QUADRATURE_A_PIN_MASK | QUADRATURE_B_PIN_MASK, 0);
   
    g_encoder_state = GPIO_read(QUADRATURE_OUTPUT_PORT) & QUADRATURE_B_PIN_MASK;
    g_encoder_state = g_encoder_state >> QUADRATURE_B_PIN_NUM;
    uint8_t temp8 = GPIO_read(QUADRATURE_OUTPUT_PORT) & QUADRATURE_A_PIN_MASK;
    temp8 = temp8 >> QUADRATURE_A_PIN_NUM;
    temp8 = temp8 << 1;
    g_encoder_state |= temp8;
   
    uint8_t err_code = 0;
   
    // set A and B as external interrupts
    uint8_t pcie; // Pin Change Interrupt Enable offset of the PCICR
    volatile uint8_t* pcmsk; // Pin Change Mask
    if (PB == QUADRATURE_OUTPUT_PORT) {
        pcie = PCIE0;
        pcmsk = &PCMSK0;
    } else if (PC == QUADRATURE_OUTPUT_PORT) {
        pcie = PCIE1;
        pcmsk = &PCMSK1;
    } else if (PD == QUADRATURE_OUTPUT_PORT) {
        pcie = PCIE2;
        pcmsk = &PCMSK2;
    } else {
        err_code = 1;
    }
   
    if (err_code != 0) {
        return err_code;
    }
   
    PCICR |= (1<<pcie);
    *pcmsk |= (QUADRATURE_A_PIN_MASK | QUADRATURE_B_PIN_MASK);
   
    g_abs_distance = 0;
   
    err_code = TWI_master_init(AS5601_I2C_INTERFACE, 30000);
    if (err_code != 0) {
        return err_code;
    }
    uint8_t abn = 0; // see encoder datasheet for explanation of register ABN
    switch (ticks_per_revolution) {
        case 16:
            abn = 1;
            break;
        case 32:
            abn = 2;
            break;
        case 64:
            abn = 3;
            break;
        case 128:
            abn = 4;
            break;
        case 256:
            abn = 5;
            break;
        case 512:
            abn = 6;
            break;
        case 1024:
            abn = 7;
            break;
        case 2048:
            abn = 8;
            break;
        default:
            break;
    }
    uint8_t data[2];
    data[0] = 9; // &ABN
    data[1] = abn;
    err_code = TWI_master_transmit(AS5601_I2C_INTERFACE, AS5601_SLA_ADDR, 2, data);
        
    return err_code;
}

uint16_t AS5601_get_raw_angle() {
  uint8_t angle_reg = AS5601_RAW_ANG_REG;
  uint8_t low_byte, high_byte;
  // write internal addr
  TWI_master_transmit(AS5601_I2C_INTERFACE, AS5601_SLA_ADDR, 1, &angle_reg);
  // read from internal addr
  TWI_master_receive(AS5601_I2C_INTERFACE, AS5601_SLA_ADDR, 1, &high_byte);
  TWI_master_receive(AS5601_I2C_INTERFACE, AS5601_SLA_ADDR, 1, &low_byte);

  uint16_t raw_angle = (uint16_t)low_byte;
  raw_angle |= ((uint16_t)high_byte)<<8;
  return raw_angle;
}

uint16_t AS5601_get_angle() {
  uint8_t angle_reg = AS5601_ANGLE_REG;
  uint16_t angle = 0;

  // write internal addr
  TWI_master_transmit(AS5601_I2C_INTERFACE, AS5601_SLA_ADDR, 1, &angle_reg);
  // read from internal addr
  TWI_master_receive(AS5601_I2C_INTERFACE, AS5601_SLA_ADDR, 2, &angle);

  return angle;
}