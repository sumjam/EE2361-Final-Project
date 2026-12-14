#include "xc.h"
#include <stdint.h>
#include "uart_lib.h"
#include "flash_storage_lib.h"
#include "audio_upload_lib.h"

volatile uint32_t flashID = 0;
volatile uint8_t uploadStatus = 0;
volatile uint8_t uploadCount = 0;

void setup(void){

    CLKDIVbits.RCDIV = 0; // FCY = 16 MHz
    AD1PCFG = 0xFFFF; // All pins digital for testing

    uart_Init(); // Initialize UART
    flash_Init(); // Initialize SPI flash
}

int main(void){

    setup();

    flashID = flash_ReadID(); // Check flash connection

    uploadStatus = upload_Begin(); // Start audio upload

    if(uploadStatus == 1){
        uploadCount++; // Upload successful
    }

    while(1){
        // Done uploading
    }

    return 0;
}
