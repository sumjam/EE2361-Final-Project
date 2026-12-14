#include "xc.h"
#include <stdint.h>
#include "dac_communication_lib.h"

void DAC_init(void){

    SPI1STATbits.SPIEN = 0; // Disable SPI1 during setup

    AD1PCFGbits.PCFG5 = 1; // Configure RB3 as digital

    LATBbits.LATB3 = 1; // DAC deselected

    TRISBbits.TRISB3 = 0; // Chip select output
    TRISBbits.TRISB4 = 0; // Clock output
    TRISBbits.TRISB5 = 0; // Data output

    // Unlock PPS
    __builtin_write_OSCCONL(OSCCON & 0xBF);

    RPOR2bits.RP4R = 8; // SPI1 clock -> RP4
    RPOR2bits.RP5R = 7; // SPI1 output -> RP5

    // Lock PPS
    __builtin_write_OSCCONL(OSCCON | 0x40);

    // Clear SPI1 settings
    SPI1CON1 = 0;
    SPI1CON2 = 0;

    SPI1CON1bits.MSTEN = 1; // Master mode
    SPI1CON1bits.MODE16 = 1; // 16 bit communication
    SPI1CON1bits.CKP = 0; // Clock idle low
    SPI1CON1bits.CKE = 1; // SPI mode 0
    SPI1CON1bits.SMP = 0; // Sample in middle

    // Configure SPI clock to 1 MHz
    SPI1CON1bits.PPRE = 1; // Primary prescaler 16:1
    SPI1CON1bits.SPRE = 7; // Secondary prescaler 1:1

    SPI1STATbits.SPIROV = 0; // Clear overflow flag
    SPI1STATbits.SPIEN = 1; // Enable SPI1
}

// Send audio sample to DAC
void DAC_write(uint16_t value){

    value &= 0x0FFF; // Keep lower 12 bits

    uint16_t command = 0x3000 | value; // 1x gain and active DAC

    LATBbits.LATB3 = 0; // Select DAC

    SPI1BUF = command; // Send 16 bits

    while(SPI1STATbits.SPIRBF == 0){
        // Wait for transfer to finish
    }

    volatile uint16_t dummy = SPI1BUF; // Clear receive buffer
    (void)dummy;

    LATBbits.LATB3 = 1; // Deselect DAC
}
