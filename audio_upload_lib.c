#include "xc.h"
#include <stdint.h>
#include "audio_lib.h"
#include "flash_storage_lib.h"
#include "uart_lib.h"

#define sector_size 4096UL
#define page_size 256U
#define upload_byte 0x55U
#define ack_byte 0x06U

//bridge beterrn UART and flash storage + connects UART and flash storage
uint32_t get_length(void){
    //make space using uint8_t lengthbytes[4]
    uint8_t lengthBytes[4] = {0,0,0,0};
    uint32_t clip_length = 0UL; //declare 32 bit length variable
    
    //use uart_recieve that takes 2 arguments
    uart_recieve(lengthbytes,4);
    //^^ now we recieve the 4 bytes
    
    //now we need to combine the 4 bytes as a 32 bit integer
    clip_length = ((uint32_t)lengthBytes[0]) | 
                  ((uint32_t)lengthBytes[1] << 8) |
                  ((uint32_t)lengthBytes[1] << 16) |
                  ((uint32_t)lengthBytes[1] << 24);
    
    return clip_length; //return clip_length
}

uint8_t upload_Erase(uint32_t addr, uint32_t length){//clears the required flash/memory
    //every sector is 4096 bytes
    //amount of sectors is = (length+495)/4096)
    //declare variables
    uint32_t current_addr = addr;
    if (length == 0UL){
        return 0;
    }
    uint32_t sectors = (length + 4095) / sector_size;
    for(int8_t i = 0UL; i < sectors; i++){
        flash_EraseSector(current_addr);
        current_addr += sector_size;
        
    }
    return 1;
}
//gets audio samples from UART
uint8_t get_audio(uint32_t addr, uint32_t length){
    //buffer[256] //number of bytes we hold at a time
    uint8_t buf[page_size];
    uint8_t current_addr = addr;

    //while (length > 0) *if there even is audio
    while(length > 0UL){
    //set bytesRecieve to 256 *if we have 500, we recieve 256
        uint16_t byteRecieve = page_size;
        //if (length < 256); bytesRecieve = length
        if(length < page_size){
            byteRecieve = (uint16_t)length;
        }
        //uart_recieve(buffer, byteRecieve);
        uart_recieve(buf, byteRecieve);
        //if (flash_Write(addr, buffer,byteRecieve)==0)//store in SPI flahs
        if(flash_Write(current_addr, buf, byteRecieve) == 0){
         return 0;//return 0;
        }
        uart_sendByte(ack_byte);//uart_sendByte(0x06); *confirmation to the python that we got bytes
        current_addr += (uint32_t)byteRecieve;//addr+=256
        length -= (uint32_t)byteRecieve;//length -= bytesRecieve
    }
    
    return 1;//return 1
}

void upload_Begin(void){
    //getting all the information that we need
    //to specify which audio we r uploading
    uint8_t track_ID = 0;
    uint32_t length = 0UL;
    uint32_t addr = 0UL;
    
    uart_sendByte(upload_byte);//uart_sendByte(0x55) *we wanna upload audio
    length = get_length();//length = get_length
    track_ID = uart_recieveByte();//track_ID = uart_recieveByte
    
    if(length == 0UL){
        return 0;
    }
    addr = track_ID * 0x100000;
    
    if(upload_Erase(addr, length)==0){
        return 0;//call upload_Erase(addr, length)
    }
    uart_sendByte(ack_byte);//uart_sendByte(0x06)
    
    if (get_audio(addr, length) == 0){
        return 0;
    }
    
    return 1; //upload was successful
}


