#ifndef CONTROL_LIB_H
#define CONTROL_LIB_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

extern volatile uint16_t volume1;
extern volatile uint16_t distortion1;

void delay_ms(unsigned int ms);
void delay_us(unsigned int us);

void control_init(void);
uint16_t control_ReadVolume(void);
uint16_t control_ReadDistortion(void);
bool control_ButtonPressed(int button_num);
bool control_Debounce(int button_num);
void control_Update(void);

#ifdef __cplusplus
}
#endif

#endif
