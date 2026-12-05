
#include "xc.h"
#include "dac_communication_lib.h"
#include "audio_lib.h"
#include "flash_storage_lib.h"
#include "audio_effects_lib.h"
#include "control_lib.h"
//hi

void DAC_init(void){
    //initialize RB3, 4, and 5 as outputs
    TRISBbits.TRISB3 = 0;
    TRISBbits.TRISB4 = 0;
    TRISBbits.TRISB5 = 0;

    LATBbits.LATB3 = 1; // CS inactive

    SPI1STATbits.SPIEN = 0;

    // Unlock Peripheral Pin Select
    __builtin_write_OSCCONL(OSCCON & 0xBF);
    RPOR2bits.RP4R = 8;  // SCK1OUT
    RPOR2bits.RP5R = 7;  // SDO1
    // Lock PPS
    __builtin_write_OSCCONL(OSCCON | 0x40);

    SPI1CON1 = 0; //clear SPICON1 register 
    SPI1CON2 = 0; //clear SPICON2 register

    SPI1CON1bits.MSTEN = 1; //enable master mode
    SPI1CON1bits.MODE16 = 1; //16 bit communication select bit
    SPI1CON1bits.CKP = 0;
    SPI1CON1bits.CKE = 1;
    SPI1CON1bits.SMP = 0;

    // Initial SPI clock divider (16:1 primary,
    // 1:1 secondary). Verify against actual FCY.
    SPI1CON1bits.PPRE = 1;
    SPI1CON1bits.SPRE = 7;

    SPI1STATbits.SPIEN = 1;

}

void DAC_write(void){
    
}
