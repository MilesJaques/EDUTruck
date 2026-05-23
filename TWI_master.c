#include "TWI_master.h"
#include "board.h"

uint8_t wait_for_TWINT(volatile TWI_t* twi) {
    uint16_t timeout = -1;
    while ((twi->_TWCR & (1<<TWINT)) == 0 && timeout != 0) {
        timeout--;
    }
    if (timeout==0) {
        return 1;
    }
    return 0;
}

void TWI_stop(volatile TWI_t* twi) {
    twi->_TWCR = (1<<TWEN)|(1<<TWSTO)|(1<<TWINT);
    while ((twi->_TWCR & (1<<TWSTO)) != 0);
    return;
}

TWI_STATUS_t TWI_master_init(volatile TWI_t* twi, uint32_t i2c_freq) {
    uint8_t prescale = (((F_CPU/OSC_DIV)/i2c_freq)-16UL)/(2UL*255);
    
    if (prescale<1) {
        prescale = 0;
    } else if (prescale<4) {
        prescale = 1;
    } else if (prescale<16) {
        prescale = 2;
    } else if (prescale<64) {
        prescale = 3;
    } else {
        return TWI_CLOCK_ERR;
    }
    twi->_TWSR = prescale;
    
    uint16_t twbr;
    do {
        twbr = (((F_CPU/OSC_DIV)/i2c_freq)-16UL)/(2UL*prescale);
        prescale++;
    } while(twbr>255 && prescale<5);
    if (prescale>=5) { // unreachable frequency
        return TWI_CLOCK_ERR;
    }
    
    // enable internal pullup resistors
    TWI0_DDR &= ~TWI0_PIN_MASK;
    TWI0_PORT |= TWI0_PIN_MASK;

    twi->_TWBR = (uint8_t)twbr;
    return TWI_OK;
}

TWI_STATUS_t TWI_master_receive(volatile TWI_t* twi, uint8_t device_addr, uint16_t num_bytes, uint8_t* rec_arr) {
    // start a TWI communication
    twi->_TWCR = (1<<TWINT)|(1<<TWSTA)|(1<<TWEN);
    
    // wait for TWINT to be set
    if (wait_for_TWINT(twi)) {
        TWI_stop(twi);
        return TWI_TIMEOUT;
    }
    
    // check for a proper start condition sent
    uint8_t status = twi->_TWSR&0xf8;
    if (status==0x08 || status==0x10) {
        twi->_TWDR = (device_addr<<1) + 1;
        twi->_TWCR = (1<<TWINT)|(1<<TWEN);
    } else {
        TWI_stop(twi);
        return TWI_STA_ERR;
    }
    
    if (wait_for_TWINT(twi)) {
        TWI_stop(twi);
        return TWI_TIMEOUT;
    }
    
    //check for bus busy
    status = twi->_TWSR&0xf8;
    if (status != 0x40) {
        TWI_stop(twi);
        if (status == 0x38) {
            return TWI_BUS_BUSY;
        } else {
            return TWI_BAD_RESPONSE;
        }
    }
    
    // receive data
    uint16_t i = 0;
    status = TWI_OK;
    while (status==TWI_OK && num_bytes!=0) {
        // must send NACK after last byte received
        if (num_bytes == 1) {
            twi->_TWCR = (1<<TWINT)|(1<<TWEN);
        } else {
            twi->_TWCR = (1<<TWINT)|(1<<TWEA)|(1<<TWEN);
        }
        
        wait_for_TWINT(twi);
        status = twi->_TWSR&0xf8;
        switch (status) {
            case 0x50:// data received, ACK sent
                rec_arr[i++] = twi->_TWDR;
                status = TWI_OK;
                break;
            case 0x58:// data received, NACK sent
                rec_arr[i++] = twi->_TWDR;
                twi->_TWCR = (1<<TWSTO)|(1<<TWEN)|(1<<TWINT);
                status = TWI_OK;
                break;
            default:
                status = TWI_BAD_RESPONSE;
        }
        num_bytes--;
    }
    
    return status;
}

TWI_STATUS_t TWI_master_transmit(volatile TWI_t* twi, uint8_t device_addr, uint16_t num_bytes, uint8_t* tx_arr) {
    // start a TWI communication
    twi->_TWCR = (1<<TWINT)|(1<<TWSTA)|(1<<TWEN);
    
    // wait for TWINT to be set
    if (wait_for_TWINT(twi)) {
        return TWI_BUS_BUSY;
    }

    // check for a proper start condition sent
    uint8_t status = twi->_TWSR&0xf8;
    if (status == 0x08) {
        twi->_TWDR = device_addr<<1;
        twi->_TWCR = (1<<TWINT)|(1<<TWEN);
    } else {
        return TWI_STA_ERR;
    }
    
    wait_for_TWINT(twi);
    
    // check for SLA+W transmission
    status = twi->_TWSR&0xf8;
    if (status != 0x18) {
        TWI_stop(twi);
        if (status == 0x38) {
            return TWI_BUS_BUSY;
        } else {
            return TWI_BAD_RESPONSE;
        }
    }
    
    // send data
    uint16_t i = 0;
    status = TWI_OK;
    while (num_bytes != 0 && status == TWI_OK) {
        wait_for_TWINT(twi);
        
        // check for error
        status = twi->_TWSR&0xf8;
        if (status == 0x28 && i > 0) { // OK
            twi->_TWDR = tx_arr[i];
            twi->_TWCR = (1<<TWINT)|(1<<TWEN);
            status = TWI_OK; 
        } else if (status == 0x18 && i == 0) { // this case is to catch the first iteration returning SLA+W ACK
            twi->_TWDR = tx_arr[i];
            twi->_TWCR = (1<<TWINT)|(1<<TWEN);
            status = TWI_OK;
        } else {
            status = TWI_BAD_RESPONSE;
        }
        
        i++;
        num_bytes--;
    }
    
    wait_for_TWINT(twi);
    TWI_stop(twi);
    
    return TWI_OK;
}
