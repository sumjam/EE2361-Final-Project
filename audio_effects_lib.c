#include "xc.h"
#include "dac_communication_lib.h"
#include "audio_lib.h"
#include "flash_storage_lib.h"
#include "audio_effects_lib.h"
#include "control_lib.h"

//static means only func inside effects.c can modify these variables
static uint16_t volume = 256; //0 is mute n 256 is full volume
static uint16_t distortion = 16; //16 is 1.0x n anything higher has distortion

void effects_setVolume(int adc_volume){ //set volume 0 to 1023 from volume potentiometer 1
    if (adc_volume > 1023){ //adc value shouldnt exceed 1023
        adc_volume = 1023; 
    }
    volume = adc_volume >> 2; //convert 0to1023 into 0to256 by dividing by 4. shifting right by 2 bits
    //0 is silent, 128 is 50% volume, 256 is 100% volume
}
void effects_setDistortion(int adc_distortion){ //set distortion 0 to 1023 from distortion potentiometer 2
    if (adc_distortion > 1023){ //adc value shouldnt exceed 1023
        adc_distortion = 1023; 
    }
    distortion = 16 + (adc_distortion >> 3); //0to1023 boost multiplier from 16 1.0x clean up to 143 9.0x overdrive
    //16/16=1.0x clean sound. 80/16=5.0x crunchy distortion
}
void effects_interpolate(int16_t sample1, int16_t sample2){ //smoothing audio by finding midpoint between two samples
    int32_t sum = (int32_t)sample1 + (int32_t)sample2; //32bit temporarily adding 2 big #s doesnt overflow
    return (int16_t)(sum >> 1); //divide by 2 shift right by 1 
    //fill gaps when slowing down audio so it sounds smooth not crunchy
}
void effects_process(int audio_samp){ //applies distortion n volume to an audio sample
    int32_t sample = (int32_t)audio_samp; //32bit so volume n distortion dont wrap around
    sample = (sample * distortion) >> 4; //apply distortion boost+clip. multiply distortion drive divide by 16 so >> 4
    if (sample > 2047){ //hard clipping so boost wave goes past 12bit ceiling +2047 or floor -2048. flattening is fuzzy distortion.
        sample = 2047; 
    }
    else if (sample < -2048){
        sample = -2048;
    }
    sample = (sample * volume) >> 8; //apply volume. multiply volume 0to256 then divide by 256 so >> 8
    return (int16_t)sample; //return final audio sample -2048to+2047
}
void effects_DAC(int process_samp){ //convert 12bit dac value 0 to 4095
    int32_t dac_value = (int32_t)process_samp + 2048; //audio waves -2048 to +2047. 0v to 3.3v. 0to4095. 
    //-2048 becomes 0 0.0V. 0 becomes 2048 1.65V. +2047 becomes 4095 3.3V. 
    if (dac_value > 4095){ //# fits inside 12 bits 0to4095
        dac_value = 4095;
    }
    else if (dac_value < 0){
        dac_value = 0;
    }
    return (uint16_t)dac_value;
}
