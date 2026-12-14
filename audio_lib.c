#include "xc.h"
#include <stdint.h>

#include "dac_communication_lib.h"
#include "flash_storage_lib.h"
#include "audio_effects_lib.h"
#include "audio_lib.h"

#define FCY 16000000UL // PIC24 Fcy
#define SAMPLE_RATE 8000UL // Audio sample rate
#define AUDIO_LENGTH 120000UL // 15 seconds of audio

// Flags for active tracks
volatile uint8_t drum_playing = 0;
volatile uint8_t bass_playing = 0;
volatile uint8_t vocals_playing = 0;
volatile uint8_t sfx_playing = 0;

// Shared index to keep tracks synchronized
volatile uint32_t audio_index = 0;

// Audio lengths
uint32_t drum_length = 0UL;
uint32_t bass_length = 0UL;
uint32_t vocals_length = 0UL;
uint32_t sfx_length = 0UL;

// Audio addresses
uint32_t drum_addr = 0UL;
uint32_t bass_addr = 0UL;
uint32_t vocals_addr = 0UL;
uint32_t sfx_addr = 0UL;


// Initialize audio and Timer 2
void audio_init(void){

    T2CON = 0; // Disable Timer 2
    IEC0bits.T2IE = 0;

    drum_playing = 0;
    bass_playing = 0;
    vocals_playing = 0;
    sfx_playing = 0;

    audio_index = 0;

    audio_load(); // Set audio addresses and lengths

    // Configure Timer 2 for 8000 Hz
    TMR2 = 0;
    T2CONbits.TCKPS = 0; // Prescaler of 1
    PR2 = (uint16_t)(FCY / SAMPLE_RATE - 1UL);

    IFS0bits.T2IF = 0; // Clear interrupt flag
    IEC0bits.T2IE = 1; // Enable interrupt

    T2CONbits.TON = 1; // Start Timer 2
}


// Timer 2 interrupt every 0.125 ms
void __attribute__((interrupt, auto_psv)) _T2Interrupt(void){

    IFS0bits.T2IF = 0;

    uint8_t sample = audio_mix(); // Get mixed audio

    // Convert unsigned 8 bit to signed 12 bit
    int16_t signed_sample = ((int16_t)sample - 128) * 16;

    // Apply volume and distortion
    int16_t processed = effects_process(signed_sample);

    // Convert to DAC value
    uint16_t dac_value = effects_DAC(processed);

    DAC_write(dac_value); // Send audio to DAC
}


// Set starting addresses and audio lengths
void audio_load(void){

    drum_addr = 0x000000UL;
    drum_length = AUDIO_LENGTH;

    bass_addr = 0x100000UL;
    bass_length = AUDIO_LENGTH;

    vocals_addr = 0x200000UL;
    vocals_length = AUDIO_LENGTH;

    sfx_addr = 0x300000UL;
    sfx_length = 0UL; // No SFX uploaded
}


// Read one audio sample from flash
uint8_t audio_getSample(uint8_t track_ID){

    uint32_t flash_addr = 0UL;
    uint8_t sample = 128;

    if(track_ID == DRUM && audio_index < drum_length){
        flash_addr = drum_addr + audio_index;
    }
    else if(track_ID == BASS && audio_index < bass_length){
        flash_addr = bass_addr + audio_index;
    }
    else if(track_ID == VOCALS && audio_index < vocals_length){
        flash_addr = vocals_addr + audio_index;
    }
    else if(track_ID == SFX && audio_index < sfx_length){
        flash_addr = sfx_addr + audio_index;
    }
    else{
        return 128; // Silence
    }

    // Read one byte from flash
    if(flash_Read(flash_addr, &sample, 1) == 0){
        return 128;
    }

    return sample;
}


// Mix active audio tracks
uint8_t audio_mix(void){

    int16_t mix_sum = 0;
    uint8_t active_count = 0;

    // Add drums
    if(drum_playing == 1){

        mix_sum += (int16_t)audio_getSample(DRUM) - 128;
        active_count++;
    }

    // Add bass
    if(bass_playing == 1){

        mix_sum += (int16_t)audio_getSample(BASS) - 128;
        active_count++;
    }

    // Add vocals
    if(vocals_playing == 1){

        mix_sum += (int16_t)audio_getSample(VOCALS) - 128;
        active_count++;
    }

    // Add sound effects
    if(sfx_playing == 1 && sfx_length > 0UL){

        mix_sum += (int16_t)audio_getSample(SFX) - 128;
        active_count++;
    }

    // No tracks playing
    if(active_count == 0){

        audio_index = 0;
        return 128;
    }

    // Average active tracks to prevent clipping
    mix_sum = mix_sum / active_count;

    // Move to next sample
    audio_index++;

    // Loop audio after 15 seconds
    if(audio_index >= AUDIO_LENGTH){
        audio_index = 0;
    }

    // Convert back to unsigned 8 bit
    return (uint8_t)(mix_sum + 128);
}


// Start selected track
void audio_play(uint8_t track_ID){

    if(track_ID == DRUM){
        drum_playing = 1;
    }
    else if(track_ID == BASS){
        bass_playing = 1;
    }
    else if(track_ID == VOCALS){
        vocals_playing = 1;
    }
    else if(track_ID == SFX && sfx_length > 0UL){
        sfx_playing = 1;
    }
}


// Stop selected track
void audio_stop(uint8_t track_ID){

    if(track_ID == DRUM){
        drum_playing = 0;
    }
    else if(track_ID == BASS){
        bass_playing = 0;
    }
    else if(track_ID == VOCALS){
        vocals_playing = 0;
    }
    else if(track_ID == SFX){
        sfx_playing = 0;
    }
}
