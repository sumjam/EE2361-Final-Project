/* 
 * File:   audio_effects_lib.h
 * Author: sumca
 *
 * Created on November 28, 2026, 1:05 PM
 */

#ifndef AUDIO_EFFECTS_LIB_H
#define	AUDIO_EFFECTS_LIB_H

#ifdef	__cplusplus
extern "C" {
#endif

void effects_setVolume(uint16_t adc_volume);
void effects_setDistortion(uint16_t adc_distortion);
int16_t effects_interpolate(uint16_t sample1, sample2);
int16_t effects_process(int audio_samp);
int16_t effects_DAC(int16_t process_samp);


#ifdef	__cplusplus
}
#endif

#endif	/* AUDIO_EFFECTS_LIB_H */

