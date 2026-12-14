/* 
 * File:   audio_effects_lib.h
 * Author: sumca
 *
 * Created on November 28, 2026, 1:05 PM
 */

#ifndef AUDIO_EFFECTS_LIB_H
#define AUDIO_EFFECTS_LIB_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Set volume
void effects_setVolume(uint16_t adc_volume);

// Set distortion
void effects_setDistortion(uint16_t adc_distortion);

// Find midpoint between samples
int16_t effects_interpolate(int16_t sample1, int16_t sample2);

// Apply audio effects
int16_t effects_process(int16_t audio_samp);

// Convert sample to DAC value
uint16_t effects_DAC(int16_t process_samp);

#ifdef __cplusplus
}
#endif

#endif
