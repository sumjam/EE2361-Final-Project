#include <xc.h>
#include <stdint.h>
#include "uart_lib.h"

void uart_Init(void){

    U1MODEbits.UARTEN = 0; // Disable UART during setup

    TRISBbits.TRISB10 = 0; // TX output
    TRISBbits.TRISB11 = 1; // RX input

    // Unlock PPS
    __builtin_write_OSCCONL(OSCCON & 0xBF);

    RPINR18bits.U1RXR = 11; // RX -> RP11
    RPOR5bits.RP10R = 3; // TX -> RP10

    // Lock PPS
    __builtin_write_OSCCONL(OSCCON | 0x40);

    U1MODE = 0; // Clear UART settings
    U1STA = 0; // Clear status settings

    U1MODEbits.BRGH = 1; // High speed mode
    U1MODEbits.PDSEL = 0; // 8 bits and no parity
    U1MODEbits.STSEL = 0; // One stop bit

    U1BRG = 34; // Baud rate of about 115200

    U1MODEbits.UARTEN = 1; // Enable UART
    U1STAbits.UTXEN = 1; // Enable transmission
}

// Sends one byte to laptop
void uart_sendByte(uint8_t data){

    while(U1STAbits.UTXBF == 1){
        // Wait until transmit buffer has space
    }

    U1TXREG = data; // Send byte
}

// Receives one byte from laptop
uint8_t uart_receiveByte(void){

    if(U1STAbits.OERR == 1){
        U1STAbits.OERR = 0; // Clear overflow
    }

    while(U1STAbits.URXDA == 0){
        // Wait for incoming data
    }

    return (uint8_t)U1RXREG; // Return received byte
}

// Checks if incoming data is available
uint8_t uart_DataAvailable(void){
    return U1STAbits.URXDA;
}

// Receives multiple bytes from laptop
void uart_receive(uint8_t *data, uint16_t length){

    for(uint16_t i = 0; i < length; i++){
        data[i] = uart_receiveByte(); // Receive and store each byte
    }
}
