#ifndef UART_LIB_H
#define UART_LIB_H

#include <stdint.h>

void uart_Init(void);
void uart_sendByte(uint8_t data);
uint8_t uart_recieveByte(void);
uint8_t uart_DataAvailable(void);
void uart_receive(uint8_t *data, uint16_t length);

#endif
