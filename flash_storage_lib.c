#include "xc.h"
#include "dac_communication_lib.h"
#include "audio_lib.h"
#include "flash_storage_lib.h"
#include "audio_effects_lib.h"
#include "control_lib.h"

void flash_Init(void){
   LATBbits.LATB7 = 1; // flash deselected

    TRISBbits.TRISB6 = 1; // Data input 
    TRISBbits.TRISB7 = 0; // CS output
    TRISBbits.TRISB8 = 0; // Data output 
    TRISBbits.TRISB9 = 0; // SPI clock output

// Unlock PPS
__builtin_write_OSCCONL(OSCCON & 0xBF);

RPINR22bits.SDI2R = 6; // SPI2 data input
RPOR4bits.RP8R = 10;   // SPI2 data output
RPOR4bits.RP9R = 11;   // SPI2 clock output

// Lock PPS
__builtin_write_OSCCONL(OSCCON | 0x40);

SPI2CON1 = 0; // Clear SPI2 settings
SPI2CON2 = 0; // Disable enhanced mode

SPI2CON1bits.MSTEN = 1;  // Master mode
SPI2CON1bits.MODE16 = 0; // 8-bit communication
SPI2CON1bits.CKP = 0;    // Clock idle low
SPI2CON1bits.CKE = 1;    // SPI mode 0
SPI2CON1bits.SMP = 0;    // Sample in middle

SPI2CON1bits.PPRE = 1; // Primary prescaler 16:1
SPI2CON1bits.SPRE = 7; // Secondary prescaler 1:1

SPI2STATbits.SPIROV = 0; // Clear overflow flag
SPI2STATbits.SPIEN = 1;  // Enable SPI2

void flash_Read(void){
}
