#include "xc.h"
#include <stdint.h>

#include "dac_communication_lib.h"
#include "flash_storage_lib.h"
#include "audio_lib.h"

#define FCY 16000000UL //PIC24 Fcy
#define SAMPLE_RATE 8000UL // Audio sample rate

//flags for if the clips are active
volatile uint8_t drum_playing = 0;
volatile uint8_t bass_playing = 0;
volatile uint8_t vocals_playing = 0;
volatile uint8_t sfx_playing = 0;

//index for the current byte of the audio clip
volatile uint32_t drum_index = 0;
volatile uint32_t bass_index = 0;
volatile uint32_t vocals_index = 0;
volatile uint32_t sfx_index = 0;

//audio lengths
volatile uint32_t drum_length = 0UL;
volatile uint32_t bass_length = 0UL;
volatile uint32_t vocals_length = 0UL;
volatile uint32_t sfx_length = 0UL;

//audio addresses
volatile uint32_t drum_addr = 0UL;
volatile uint32_t bass_addr = 0UL;
volatile uint32_t vocals_addr = 0UL;
volatile uint32_t sfx_addr = 0UL;
 

void audio_init(void){
/*Reset flags + indexes and initialize timer 2.*/
    drum_playing = 0;//clear drum
    bass_playing = 0;//clear bass
    vocals_playing = 0;//clear voice
    sfx_playing = 0;//clear sfx
    
    
    drum_index = 0;//reset drum index
    bass_index = 0;//reset bass index
    vocals_index = 0;//reset voice index
    sfx_index = 0;
    
    //initialize timer 2 for a frequency of 8000 Hz
    T2CON = 0; //clear T2 control register
    TMR2 = 0; //turn off timer 2
    T2CONbits.TCKPS = 0; //prescaler of 1
    PR2 = (uint16_t)(FCY / SAMPLE_RATE - 1UL);
    IFS0bits.T2IF = 0;//clear interrupt
    IEC0bits.T2IE = 1; //enable the interrupt
    
    //turn on Timer 2
    T2CONbits.TON = 1; 
}

void __attribute__((interrupt, auto_psv)) _T2Interrupt(void){
    /*Every 0.125ms*/
    IFS0bits.T2IF = 0; //clear the T2 Interrupt flag
    
    uint8_t sample = audio_mix();//grab the current byte of the clip/mix we want to load
    uint16_t dac_value = (uint16_t)sample << 4;//convert to a 12 bit DAC value
    DAC_write(dac_value); //send the byte to the DAC to play
}

void audio_load(void){
    /*get the starting address and length of each audio sample from the flash
     storage*/
    drum_addr = 0x000000UL;
    drum_length = 0UL; //place holders
    
    bass_addr = 0x100000UL;
    bass_length = 0UL;
    
    vocals_addr = 0x200000UL;
    vocals_length = 0UL; 
    
    sfx_addr = 0x300000UL;
    sfx_length = 0UL; 
}

uint8_t audio_getSample(uint8_t track_ID){
    /*reads one byte from the SPI flash at the index*/
    uint32_t flash_addr = 0; 
    uint8_t sample = 128;
    
    if(track_ID == DRUM){
        if(drum_index < drum_length){
            flash_addr = drum_addr + drum_index;
            flash_Read(flash_addr, &sample, 1); //replace the 128 position w/ the byte index
        }
    }
    if(track_ID == BASS){
        if(bass_index < bass_length){
            flash_addr = bass_addr + bass_index;
            flash_Read(flash_addr, &sample, 1); //replace the 128 position w/ the byte index
        }
    }
    if(track_ID == VOCALS){
        if(vocals_index < vocals_length){
            flash_addr = vocals_addr + vocals_index;
            flash_Read(flash_addr, &sample, 1); //replace the 128 position w/ the byte index
        }
    }
    if(track_ID == SFX){
        if(sfx_index < sfx_length){
            flash_addr = sfx_addr + sfx_index;
            flash_Read(flash_addr, &sample, 1); //replace the 128 position w/ the byte index
        }
    }
    return sample;
}

uint8_t audio_mix(void){
    /*add samples without clipping*/
    int16_t mix_sum = 0;//sum of the active bytes
    uint8_t active_count = 0;//number of active clips
    
    //if drum is playing
    if (drum_playing == 1){
        mix_sum += (int16_t)audio_getSample(DRUM)-128;//add the current byte to the sum
        active_count++;//increment the active count
        drum_index++;//move to the next byte
        
        //account for end of the clip
        if(drum_index >= drum_length){
            drum_index = 0;
        }
    }
    //if bass is playing
    if (bass_playing == 1){
        mix_sum += (int16_t)audio_getSample(BASS)-128;//add the current byte to the sum
        active_count++;//increment the active count
        bass_index++;//move to the next byte
        
        //account for end of the clip
        if(bass_index >= bass_length){
            bass_index = 0;
        }
    }
    //if voice is playing
    if (vocals_playing == 1){
        mix_sum += (int16_t)audio_getSample(VOCALS)-128;//add the current byte to the sum
        active_count++;//increment the active count
        vocals_index++;//move to the next byte
        
        //account for end of the clip
        if(vocals_index >= vocals_length){
            vocals_index = 0;
        }
    }
    //if sfx is playing
    if (sfx_playing == 1){
        mix_sum += (int16_t)audio_getSample(SFX)-128;//add the current byte to the sum
        active_count++;//increment the active count
        sfx_index++;//move to the next byte
        
        //account for end of the clip
        if(sfx_index >= sfx_length){
            sfx_index = 0;
        }
    }
    //if there is no track playing
    if (active_count == 0){
        return 128;//silent
    }
    
    //account for out of range values
    if(mix_sum > 127){
        mix_sum = 127; //range is -128 to +127 for a signed int
    }
    else if(mix_sum < -128){
        mix_sum = -128;
    }
    
    //turn back into an unsigned 8-bit int using casting
    return (uint8_t)(mix_sum+128);
}

void audio_play(uint8_t track_ID){
/* check which track is playing, set the index back to the start of the sample, 
 * raise the playing flag*/
    
    //check which track is playing
    if (track_ID == DRUM){
        drum_playing = 1;
        drum_index = 0;
    }
    else if (track_ID == BASS){
        bass_playing = 1;
        bass_index = 0;
    }
    else if (track_ID == VOCALS){
        vocals_playing = 1;
        vocals_index = 0;
    }
    else if (track_ID == SFX){
        sfx_playing = 1;
        sfx_index = 0;
    }
}

void audio_stop(uint8_t track_ID){
    if (track_ID == DRUM){
        drum_playing = 0;
        drum_index = 0;
    }
    else if (track_ID == BASS){
        bass_playing = 0;
        bass_index = 0;
    }
    else if (track_ID == VOCALS){
        vocals_playing = 0;
        vocals_index = 0;
    } 
    else if (track_ID == SFX){
        sfx_playing = 0;
        sfx_index = 0;
    }
}