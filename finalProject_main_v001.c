#include "xc.h"
#include <stdint.h>

#include "uart_lib.h"
#include "flash_storage_lib.h"
#include "audio_upload_lib.h"
#include "dac_communication_lib.h"
#include "audio_lib.h"
#include "audio_effects_lib.h"
#include "control_lib.h"

// Configuration bits
#pragma config ICS = PGx1
#pragma config FWDTEN = OFF
#pragma config GWRP = OFF
#pragma config GCP = OFF
#pragma config JTAGEN = OFF

#pragma config I2C1SEL = PRI
#pragma config IOL1WAY = OFF
#pragma config OSCIOFNC = ON
#pragma config FCKSM = CSECME
#pragma config FNOSC = FRCPLL

// 1 for uploading audio
// 0 for playing audio
#define UPLOAD_MODE 1

volatile uint32_t flashID = 0;
volatile uint8_t uploadStatus = 0;

void setup(void){

    CLKDIVbits.RCDIV = 0; // FCY = 16 MHz

    uart_Init(); // Initialize UART
    flash_Init(); // Initialize SPI flash
    DAC_init(); // Initialize DAC
    control_init(); // Initialize buttons and pots
}

int main(void){

    setup();

    flashID = flash_ReadID(); // Read flash ID

    if(UPLOAD_MODE == 1){

        uploadStatus = upload_Begin(); // Upload audio

        while(1){
            // Finished uploading
        }
    }

    else{

        audio_init(); // Initialize audio and Timer 2

        while(1){

            control_Update(); // Update buttons and pots

            delay_ms(2); // Button debounce
        }
    }

    return 0;
}
