/* 
 * File:   audio_lib.h
 * Author: sumca
 *
 * Created on November 28, 2026, 12:57 PM
 */

#ifndef AUDIO_LIB_H
#define AUDIO_LIB_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define DRUM 0
#define BASS 1
#define VOCALS 2
#define SFX 3

// Playing flags
extern volatile uint8_t drum_playing;
extern volatile uint8_t bass_playing;
extern volatile uint8_t vocals_playing;
extern volatile uint8_t sfx_playing;

// Shared audio index
extern volatile uint32_t audio_index;

void audio_init(void);
void audio_load(void);
uint8_t audio_getSample(uint8_t track_ID);
uint8_t audio_mix(void);
void audio_play(uint8_t track_ID);
void audio_stop(uint8_t track_ID);

#ifdef __cplusplus
}
#endif

#endif
