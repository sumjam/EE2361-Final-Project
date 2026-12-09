/* 
 * File:   audio_lib.h
 * Author: sumca
 *
 * Created on November 28, 2026, 12:57 PM
 */

#ifndef AUDIO_LIB_H
#define	AUDIO_LIB_H
#include <stdint.h>

#ifdef	__cplusplus
extern "C" {
#endif
    
#define DRUM 0 //Drum ID
#define BASS 1 //bass ID
#define VOCALS 2 //voice ID
#define SFX 3 //SFX ID
 
void audio_init(void);
void __attribute__((interrupt, auto_psv)) _T2Interrupt(void);
void audio_load(void);
uint8_t audio_getSample(uint8_t track_ID);
uint8_t audio_mix(void);
void audio_play(uint8_t track_ID);
void audio_stop(uint8_t track_ID);

#ifdef	__cplusplus
}
#endif
#endif	/* AUDIO_LIB_H */

