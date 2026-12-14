#include "xc.h"
#include "dac_communication_lib.h"
#include "audio_lib.h"
#include "flash_storage_lib.h"
#include "audio_effects_lib.h"
#include "control_lib.h"

//memory size, 16 bits, 0xffff, happens in one step, no need for peripherals registers
volatile uint16_t volume1 = 0; //AN0, RA0
volatile uint16_t distortion1 = 0; //AN1 RA1
//volatile uint16_t speed1 = 0; //AN4 RB2

#define num_buttons 3 //# of buttons being used


//volume, distortion, 3 potentiometers, analog 
//pic24, rb2, rb3, rb6
//AN0, RA0: volume
//AN1, RA1: distortion
//AN4, RB2: speed 

//0-1023

//3 buttons 
//RB7
//RB8
//RB9 


/*
  void controls_init(void){
      AD1PCFG = 0xffff; //pins all digital pin
      TRISAbits.TRISA0 = 1; //volume digital input = 1
      TRISAbits.TRISA1 = 1; //distortion  
      TRISBbits.TRISB2 = 1; //speed
      AD1PCFGbits.PCFG0 = 0; //RA0 to AN0
      AD1PCFGbits.PCFG1 = 0; //RA1 to AN1
      AD1PCFGbits.PCFG4 = 0; //RB2 to AN4
      //pic24 datasheet pg39
      
      
    
      
      AD1CON1bits.ADON = 1; //on adc 
  }
  
  void controls_update(void){
      //analog to digital converter adc 
      AD1CHS = 0; //AN0 analog input 
      
      
      AD1CHS = 1; //AN1 analog input
      
      
      AD1CHS = 4; //AN4 analog input
  }
  
  */


// delay in milliseconds
void delay_ms(unsigned int ms){
    while (ms-- > 0){
        asm("repeat #15998");
        asm("nop"); 
    }
}

// delay in microseconds
void delay_us(unsigned int us){
    while (us-- > 0){
        // 1us = 1000ns/62.5ns = 16 cycles. repeat is 1 cycle
        asm("repeat #14");
        asm("nop"); // 15 cycles
    }
}


//buttons, potentiometers, analog pins, pic24 adc module
//pressing button queues a sound n changing potentiometer will read volt 0-3.3V then convert to digital value
void control_init(void){
    //initialize buttons inputs n pic24 adc module for potentiometers 
    AD1PCFG = 0xffff; //all pins to digital 
    AD1PCFGbits.PCFG0 = 0; //RA0 AN0 volume pin 2
    AD1PCFGbits.PCFG1 = 0; //RA1 AN1 distortion pin 3
    //AD1PCFGbits.PCFG4 = 0; //RB2 AN4 speed pin 6
    TRISAbits.TRISA0 = 1; //RA0 AN0 set as input for potentiometer 1
    TRISAbits.TRISA1 = 1; //RA1 AN1 set as input for potentiometer 2
    //TRISBbits.TRISB2 = 1; //RB2 AN4 set as input for potentiometer 3
    AD1CON1 = 0x0000; //turn on configure 10bit adc 
    AD1CON2 = 0x0000; //0V to 3.3V
    AD1CON3 = 0x000f; //clk speed
    AD1CSSL = 0x0000; //adc1 cycles through channel scan mode is enabled scan one by one
    AD1CON1bits.ADON = 1; //turn adc on
    //buttons
    TRISBbits.TRISB7 = 1; //RB7 CN23 pin 9 for button 1
    TRISBbits.TRISB8 = 1; //RB8 CN22 pin 10 for button 2
    TRISBbits.TRISB9 = 1; //RB9 CN21 pin 12 for button 3
    CNPU2bits.CN23PUE = 1; //RB7 pull up for button 1
    CNPU2bits.CN22PUE = 1; //RB8 pull up for button 2
    CNPU2bits.CN21PUE = 1; //RB9 pull up for button 3
}

uint16_t control_ReadVolume(){
    //adc conversion for volume potentiometer pic24 pin n gives back digital value
    AD1CHS = 0; //RA0 AN0 pin 2 set to 0 to start off for potentiometer 1
    AD1CON1bits.SAMP = 1; //starting sampling volt flow to adc for pin 2 
    delay_us(10); //delay so adc gets some volt reads for a few microseconds
    AD1CON1bits.SAMP = 0; //stop sampling then begin converting to # so like digital value
    while (AD1CON1bits.DONE == 0){
    
    } //loop until done bit becomes 1
    return ADC1BUF0; //returns digital value 0 to 1023
}

uint16_t control_ReadDistortion(){
    //adc conversion for distortion potentiometer n gives back digital value
    AD1CHS = 1; //RA1 AN1 pin 3 set to 0 to start off for potentiometer 2
    AD1CON1bits.SAMP = 1; //starting sampling volt flow to adc for pin 2 
    delay_us(10); //delay so adc gets some volt reads for a few microseconds
    AD1CON1bits.SAMP = 0; //stop sampling then begin converting to # so like digital value
    while (AD1CON1bits.DONE == 0){
    
    } //loop until done bit becomes 1
    return ADC1BUF0; //returns digital value 0 to 1023
}

/*
uint16_t control_ReadSpeed(){
    //adc conversion for speed potentiometer n gives back digital value
    AD1CHS = 4; //RA4 AN4 pin 6 set to 0 to start off for potentiometer 3
    AD1CON1bits.SAMP = 1; //starting sampling volt flow to adc for pin 2 
    delay_us(10); //delay so adc gets some volt reads for a few microseconds
    AD1CON1bits.SAMP = 0; //stop sampling then begin converting to # so like digital value
    while (AD1CON1bits.DONE == 0){
    
    } //loop until done bit becomes 1
    return ADC1BUF0; //returns digital value 0 to 1023
}
*/

bool control_ButtonPressed(int button_num){
    //reads state of button. if pressed or not pressed. 0 = pressed. 1 = released. 
    //if (button_num == 1 && PORTBbits.RB7 == 0) return true;
    if (button_num == 1){ //button 1
        if (PORTBbits.RB7 == 0){ //if RB7 CN23 for button 1 being pressed
            return true; //button 1 pressed is true
        }
    }
    else if (button_num == 2){ //button 2
        if (PORTBbits.RB8 == 0){ //if RB8 CN22 for button 2 being pressed
            return true; //button 2 pressed is true
        }
    }
    else if (button_num == 3){ //button 3
        if (PORTBbits.RB9 == 0){ //if RB9 CN21 for button 3 being pressed
            return true; //button 3 pressed is true
        }
    }
    return false; //no buttons are pressed or maybe yes pressed but not 1, 2, or 3
}

bool control_Debounce(int button_num){
    //process of filtering out electrical spikes, switch bounces, with buttons being pressed or released
    //buttons bounce for a few ms when being pressed
    //an array will help remember the counts for each push of a button
    static int count[num_buttons] = {0, 0, 0}; //idx 0 button 1, idx 1 button 2, idx 2 button 3
    if (button_num < 1 || button_num > num_buttons){ //check for button_num is either 1, 2, or 3
        return false;
    }
    int idx = button_num - 1; //convert button # 1,2,3 into array idx 0,1,2
    if (control_ButtonPressed(button_num) == true){ //is button actually being held on pressed down
        count[idx]++; //add 1 to button count to keep track
        if (count[idx] == 5){ //sound cue on fifth loop when button is held down
            return true; //true bc its a true press now not a debounce
        }
        if (count[idx] > 5){ //button is held down for too long so count will stop at 6
            count[idx] = 6; //sound will not be repeated constantly just for being pressed
        }
    }
    else{ //button has been let go. reset count to 0. get ready for next press.
        count[idx] = 0;
    }
    return false; //no sound
}

void control_Update(void){
    //keep calling this func since it works w other funcs in this library
    //pass read volume, distortion values to the set effects setVolume setDistortion for effects library
    uint16_t volume = control_ReadVolume(); //read potentiometer 1 0 to 1023
    uint16_t distortion = control_ReadDistortion(); //read potentiometer 2
    //uint16_t speed = control_ReadSpeed(); //read potentiometer 3
    effects_setVolume(volume); //values r being sent to effects library for volume
    effects_setDistortion(distortion); //values r being sent to effects library for distortion
   // effects_setSpeed(speed); //values r being sent to effects library for speed
    for (int i = 1; i <= num_buttons; i++){ //loop through the 3 buttons provided
        if (control_Debounce(i) == true){ //if button i is pressed start the sound cue 
           //audio func name like audio_sample(i);
            
        }
    }
    
}
