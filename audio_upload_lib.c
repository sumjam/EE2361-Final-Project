#include "xc.h"
#include <stdint.h>
#include "flash_storage_lib.h"
#include "uart_lib.h"
#include "audio_upload_lib.h"

#define sector_size 4096UL
#define page_size 256U
#define upload_byte 0x55U
#define ack_byte 0x06U

// Start audio upload
uint8_t upload_Begin(void){

    uint8_t track_ID = 0;
    uint32_t length = 0UL;
    uint32_t addr = 0UL;

    uart_sendByte(upload_byte); // Tell laptop to start upload

    length = get_length(); // Get audio length
    track_ID = uart_receiveByte(); // Get track ID

    // Check track ID and audio length
    if(track_ID > 3 || length == 0UL || length > 0x100000UL){
        return 0;
    }

    addr = track_ID * 0x100000UL; // Starting address

    // Erase required sectors
    if(upload_Erase(addr, length) == 0){
        return 0;
    }

    uart_sendByte(ack_byte); // Done erasing

    // Receive and store audio
    if(get_audio(addr, length) == 0){
        return 0;
    }

    return 1; // Upload successful
}

// Get audio length from laptop
uint32_t get_length(void){

    uint8_t lengthBytes[4] = {0,0,0,0};
    uint32_t clip_length = 0UL;

    uart_receive(lengthBytes, 4); // Receive 4 bytes

    // Combine 4 bytes into one 32 bit number
    clip_length = ((uint32_t)lengthBytes[0]) |
                  ((uint32_t)lengthBytes[1] << 8) |
                  ((uint32_t)lengthBytes[2] << 16) |
                  ((uint32_t)lengthBytes[3] << 24);

    return clip_length;
}

// Erase required flash sectors
uint8_t upload_Erase(uint32_t addr, uint32_t length){

    uint32_t current_addr = addr;

    if(length == 0UL || length > 0x100000UL ||
       addr >= 0x400000UL || addr % 0x100000UL != 0){
        return 0;
    }

    // Calculate number of sectors needed
    uint32_t sectors = (length + 4095UL) / sector_size;

    for(uint32_t i = 0UL; i < sectors; i++){

        if(flash_EraseSector(current_addr) == 0){
            return 0; // Erase failed
        }

        current_addr += sector_size; // Move to next sector
    }

    return 1; // Done erasing
}

// Receive audio from UART and store in flash
uint8_t get_audio(uint32_t addr, uint32_t length){

    uint8_t buf[page_size]; // Temporary storage for 256 bytes
    uint32_t current_addr = addr;

    if(length == 0UL || length > 0x100000UL ||
       addr >= 0x400000UL || addr % 0x100000UL != 0){
        return 0;
    }

    while(length > 0UL){

        uint16_t bytesReceive = page_size;

        // Check if less than 256 bytes remain
        if(length < page_size){
            bytesReceive = (uint16_t)length;
        }

        uart_receive(buf, bytesReceive); // UART -> buffer

        // Buffer -> SPI flash
        if(flash_Write(current_addr, buf, bytesReceive) == 0){
            return 0; // Write failed
        }

        uart_sendByte(ack_byte); // Ready for next bytes

        current_addr += bytesReceive; // Update address
        length -= bytesReceive; // Update remaining bytes
    }

    return 1; // Done storing audio
}
