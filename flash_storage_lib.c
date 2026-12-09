#include <xc.h>
#include <stdint.h>
#include "flash_storage_lib.h"

void flash_Init(void){

    SPI2STATbits.SPIEN = 0; // Disable SPI2 during setup

    LATBbits.LATB7 = 1; // Flash deselected

    TRISBbits.TRISB6 = 1; // Data input from flash
    TRISBbits.TRISB7 = 0; // Chip select output
    TRISBbits.TRISB8 = 0; // Data output to flash
    TRISBbits.TRISB9 = 0; // Clock output

    // Unlock PPS
    __builtin_write_OSCCONL(OSCCON & 0xBF);

    RPINR22bits.SDI2R = 6; // SPI2 input on RP6
    RPOR4bits.RP8R = 10;   // SPI2 output on RP8
    RPOR4bits.RP9R = 11;   // SPI2 clock on RP9

    // Lock PPS
    __builtin_write_OSCCONL(OSCCON | 0x40);

    // Clear SPI2 settings
    SPI2CON1 = 0;
    SPI2CON2 = 0;

    SPI2CON1bits.MSTEN = 1;  // Master mode
    SPI2CON1bits.MODE16 = 0; // 8-bit communication
    SPI2CON1bits.CKP = 0;    // Clock idle low
    SPI2CON1bits.CKE = 1;    // SPI mode 0
    SPI2CON1bits.SMP = 0;    // Sample in middle

    // Configure SPI clock to 4 MHz
    SPI2CON1bits.PPRE = 2; // Primary prescaler 4:1
    SPI2CON1bits.SPRE = 7; // Secondary prescaler 1:1

    SPI2STATbits.SPIROV = 0; // Clear overflow flag
    SPI2STATbits.SPIEN = 1;  // Enable SPI2
}
