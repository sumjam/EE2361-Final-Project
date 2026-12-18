#include "xc.h"
#include <stdint.h>
#include <stdbool.h>
#include "audio_lib.h"
#include "audio_effects_lib.h"
#include "control_lib.h"

#define num_buttons 3

//memory size, 16 bits, 0xffff, happens in one step, no need for peripherals registers
volatile uint16_t volume1 = 0; //AN0, RA0
volatile uint16_t distortion1 = 0; //AN1 RA1

//playing flags from audio library
extern volatile uint8_t drum_playing;
extern volatile uint8_t bass_playing;
extern volatile uint8_t vocals_playing;

//delay in milliseconds
void delay_ms(unsigned int ms){
    while(ms-- > 0){
        asm("repeat #15998");
        asm("nop");
    }
}

//delay in microseconds
void delay_us(unsigned int us){
    while(us-- > 0){
        asm("repeat #14");
        asm("nop");
    }
}

//initialize potentiometers and buttons
void control_init(void){

    AD1CON1bits.ADON = 0; // Disable ADC during setup

    // Configure analog pins
    AD1PCFGbits.PCFG0 = 0; // RA0 -> AN0 volume
    AD1PCFGbits.PCFG1 = 0; // RA1 -> AN1 distortion

    TRISAbits.TRISA0 = 1; // Volume input
    TRISAbits.TRISA1 = 1; // Distortion input

    // Configure ADC
    AD1CON1 = 0x0000; // Manual sampling
    AD1CON2 = 0x0000; // Use supply voltage as reference
    AD1CON3 = 0x000F; // ADC clock
    AD1CSSL = 0x0000; // Disable channel scanning
    AD1CHS = 0x0000;

    AD1CON1bits.ADON = 1; // Enable ADC

    // Configure button inputs
    TRISBbits.TRISB7 = 1; // Button 1 -> pin 16
    TRISBbits.TRISB8 = 1; // Button 2 -> pin 17
    TRISBbits.TRISB9 = 1; // Button 3 -> pin 18

    // Enable internal pull ups
    CNPU2bits.CN23PUE = 1;
    CNPU2bits.CN22PUE = 1;
    CNPU2bits.CN21PUE = 1;
}

// Read volume potentiometer
uint16_t control_ReadVolume(void){

    AD1CHS = 0; // Select AN0

    AD1CON1bits.SAMP = 1; // Start sampling
    delay_us(10);

    AD1CON1bits.SAMP = 0; // Start conversion

    while(AD1CON1bits.DONE == 0){
        // Wait for conversion
    }

    return ADC1BUF0; // Return value from 0 to 1023
}

// Read distortion potentiometer
uint16_t control_ReadDistortion(void){

    AD1CHS = 1; // Select AN1

    AD1CON1bits.SAMP = 1; // Start sampling
    delay_us(10);

    AD1CON1bits.SAMP = 0; // Start conversion

    while(AD1CON1bits.DONE == 0){
        // Wait for conversion
    }

    return ADC1BUF0; // Return value from 0 to 1023
}

// Check if button is pressed
bool control_ButtonPressed(int button_num){

    if(button_num == 1){
        return PORTBbits.RB7 == 0;
    }
    else if(button_num == 2){
        return PORTBbits.RB8 == 0;
    }
    else if(button_num == 3){
        return PORTBbits.RB9 == 0;
    }

    return false;
}

// Debounce each button
bool control_Debounce(int button_num){

    static uint8_t count[num_buttons] = {0,0,0};
    static bool pressed[num_buttons] = {false,false,false};

    if(button_num < 1 || button_num > num_buttons){
        return false;
    }

    int idx = button_num - 1;

    if(control_ButtonPressed(button_num) != pressed[idx]){

        count[idx]++;

        if(count[idx] >= 5){

            count[idx] = 0;
            pressed[idx] = !pressed[idx];

            return pressed[idx]; // Only return true for new press
        }
    }
    else{
        count[idx] = 0;
    }

    return false;
}

// Update potentiometers and buttons
void control_Update(void){

    volume1 = control_ReadVolume();
    distortion1 = control_ReadDistortion();

    effects_setVolume(volume1);
    effects_setDistortion(distortion1);

    // Button 1 -> drums
    if(control_Debounce(1)){

        if(drum_playing == 1){
            audio_stop(DRUM);
        }
        else{
            audio_play(DRUM);
        }
    }

    // Button 2 -> bass
    if(control_Debounce(2)){

        if(bass_playing == 1){
            audio_stop(BASS);
        }
        else{
            audio_play(BASS);
        }
    }

    // Button 3 -> vocals
    if(control_Debounce(3)){

        if(vocals_playing == 1){
            audio_stop(VOCALS);
        }
        else{
            audio_play(VOCALS);
        }
    }
}
