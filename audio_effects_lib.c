#include "xc.h"
#include <stdint.h>
#include "audio_effects_lib.h"

static volatile uint16_t volume = 256; // Full volume
static volatile uint16_t distortion = 16; // No distortion

// Set volume using potentiometer 1
void effects_setVolume(uint16_t adc_volume){

    if(adc_volume > 1023){
        adc_volume = 1023;
    }

    if(adc_volume == 1023){
        volume = 256; // Full volume
    }
    else{
        volume = adc_volume >> 2; // Divide by 4
    }
}

// Set distortion using potentiometer 2
void effects_setDistortion(uint16_t adc_distortion){

    if(adc_distortion > 1023){
        adc_distortion = 1023;
    }

    distortion = 16 + (adc_distortion >> 3); // About 1x to 9x
}

// Find midpoint between two samples
int16_t effects_interpolate(int16_t sample1, int16_t sample2){

    int32_t sum = (int32_t)sample1 + (int32_t)sample2;

    return (int16_t)(sum >> 1); // Divide by 2
}

// Apply distortion and volume
int16_t effects_process(int16_t audio_samp){

    int32_t sample = (int32_t)audio_samp;

    sample = (sample * distortion) >> 4; // Apply distortion

    // Keep sample within signed 12 bit range
    if(sample > 2047){
        sample = 2047;
    }
    else if(sample < -2048){
        sample = -2048;
    }

    sample = (sample * volume) >> 8; // Apply volume

    return (int16_t)sample;
}

// Convert signed sample to DAC value
uint16_t effects_DAC(int16_t process_samp){

    int32_t dac_value = (int32_t)process_samp + 2048;

    // Keep DAC value between 0 and 4095
    if(dac_value > 4095){
        dac_value = 4095;
    }
    else if(dac_value < 0){
        dac_value = 0;
    }

    return (uint16_t)dac_value;
}
