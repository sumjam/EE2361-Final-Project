#include "xc.h"
#include <stdint.h>
#include "audio_lib.h"
#include "flash_storage_lib.h"
#include "uart_lib.h"
#include "audio_upload_lib.h"

#define sector_size 4096UL
#define page_size 256U
#define upload_byte 0x55U
#define ack_byte 0x06U

//bridge beterrn UART and flash storage + connects UART and flash storage
uint8_t upload_Begin(void){
    //getting all the information that we need
    //to specify which audio we r uploading
    uint8_t track_ID = 0; //variable for track ID
    uint32_t length = 0UL; //total number of bytes in the clip
    uint32_t addr = 0UL; //starting address of the clip
    
    uart_sendByte(upload_byte);//specifies that audio upload is starting
    length = get_length();//reads 4 bytes from UART and combines them as a 32 bit int
    track_ID = uart_receiveByte();//get the track ID back from laptop
    
    if(length == 0UL){//fail safe for no audio being uploaded
        return 0;
    }
    
    addr = track_ID * 0x100000;//starting address for the track
    
    //erase the necessary sectors
    if(upload_Erase(addr, length)==0){
        return 0;//exit if failed
    }
    
    //start recieving audio
    uart_sendByte(ack_byte);//tells the python code we are done erasing
    
    //start collecting audio and write into the SPI flash
    if (get_audio(addr, length) == 0){
        return 0; //exit if failed
    }
    return 1; //upload was successful
}

uint32_t get_length(void){
    //4 bytes needed to safely hold clip size
    
    uint8_t lengthBytes[4] = {0,0,0,0};//4 element array w/ byte data type
    //4 bytes represents 4 billion bits (2^32)
    uint32_t clip_length = 0UL; //declare 32 bit length variable
    
    uart_receive(lengthbytes,4);
    //combine the 4 bytes as a 32 bit integer
    clip_length = ((uint32_t)lengthBytes[0]) | 
                  ((uint32_t)lengthBytes[1] << 8) |
                  ((uint32_t)lengthBytes[1] << 16) |
                  ((uint32_t)lengthBytes[1] << 24);
    
    return clip_length; //return clip_length
}

uint8_t upload_Erase(uint32_t addr, uint32_t length){//clears the required flash/memory
    //every sector is 4096 bytes <- the SPI flash erases in sectors
    //amount of sectors is = (length+4095)/4096)
    
    uint32_t current_addr = addr;//address if the sector being erased
    //dont want to mutate the addr being passed as an argument
    
    if (length == 0UL){
        return 0;//no length = fail
    }
    
    uint32_t sectors = (length + 4095) / sector_size; //calculate hoe many sectors should be erased
    for(int32_t i = 0UL; i < sectors; i++){
        flash_EraseSector(current_addr); //erase the sector at the current address
        current_addr += sector_size;//move to next sector
    }
    return 1;//done erasing
}

//gets audio samples from UART
uint8_t get_audio(uint32_t addr, uint32_t length){
    //buffer[256] //number of bytes we hold at a time
    uint8_t buf[page_size]; //256 bytes in ram
    uint32_t current_addr = addr;

    while(length > 0UL){
        uint16_t byteRecieve = page_size; //defaults to 256
    
        if(length < page_size){
            byteRecieve = (uint16_t)length;//default to length
        }
  
        uart_receive(buf, byteRecieve); //take bytes from UART ->buf
        
        //write from buf to SPI flash
        if(flash_Write(current_addr, buf, byteRecieve) == 0){
         return 0;//return 0;
        }
        uart_sendByte(ack_byte);//confirmation to the python that we got bytes
        current_addr += (uint32_t)byteRecieve;//addr+=256
        length -= (uint32_t)byteRecieve;//length -= bytesRecieve
    }
    
    return 1;//return 1
}




