#include <xc.h>
#include <stdint.h>
#include "flash_storage_lib.h"

void flash_Init(void){

    SPI2STATbits.SPIEN = 0; // Disable SPI2 during setup

    // Configure flash pins as digital
    AD1PCFGbits.PCFG9 = 1;
    AD1PCFGbits.PCFG10 = 1;
    AD1PCFGbits.PCFG11 = 1;
    AD1PCFGbits.PCFG12 = 1;

    LATBbits.LATB15 = 1; // Flash deselected

    TRISBbits.TRISB14 = 1; // Data input from flash
    TRISBbits.TRISB15 = 0; // Chip select output
    TRISBbits.TRISB12 = 0; // Data output to flash
    TRISBbits.TRISB13 = 0; // Clock output

    // Unlock PPS
    __builtin_write_OSCCONL(OSCCON & 0xBF);

    RPINR22bits.SDI2R = 14; // SPI2 input -> RP14
    RPOR6bits.RP12R = 10; // SPI2 output -> RP12
    RPOR6bits.RP13R = 11; // SPI2 clock -> RP13

    // Lock PPS
    __builtin_write_OSCCONL(OSCCON | 0x40);

    // Clear SPI2 settings
    SPI2CON1 = 0;
    SPI2CON2 = 0;

    SPI2CON1bits.MSTEN = 1;  // Master mode
    SPI2CON1bits.MODE16 = 0; // 8-bit communication
    SPI2CON1bits.CKP = 0;    // Clock idle low
    SPI2CON1bits.CKE = 1;    // SPI mode 0
    SPI2CON1bits.SMP = 0;    // Sample in middle

    // Configure SPI clock to 4 MHz (FCY = 16 MHz)
    SPI2CON1bits.PPRE = 2; // Primary prescaler 4:1
    SPI2CON1bits.SPRE = 7; // Secondary prescaler 1:1

    SPI2STATbits.SPIROV = 0; // Clear overflow flag
    SPI2STATbits.SPIEN = 1;  // Enable SPI2
}


// Sends one byte to flash/returns the received byte
static uint8_t flash_Transfer(uint8_t data){

    SPI2BUF = data; // Send byte through SPI2

    while(SPI2STATbits.SPIRBF == 0){
        // Wait until a byte is received
    }

    return (uint8_t)SPI2BUF; // Return received byte
}


// Reads the identification of the SPI flash chip
uint32_t flash_ReadID(void){

    uint8_t manufacturer;
    uint8_t memoryType;
    uint8_t capacity;

    LATBbits.LATB15 = 0; // Select flash

    flash_Transfer(0x9F); // JEDEC ID command (Datasheet pg 21)

    manufacturer = flash_Transfer(0x00);
    memoryType = flash_Transfer(0x00);
    capacity = flash_Transfer(0x00);

    LATBbits.LATB15 = 1; // Deselect flash

    // Combine the three received bytes into one ID
    return ((uint32_t)manufacturer << 16) |
           ((uint32_t)memoryType << 8) |
           capacity;
}


// Reads the flash status register
static uint8_t flash_ReadStatus(void)
{

    LATBbits.LATB15 = 0; // Select flash

    flash_Transfer(0x05); // Read status command

    uint8_t status = flash_Transfer(0x00);

    LATBbits.LATB15 = 1; // Deselect flash

    return status;
}


// Waits until the flash is no longer busy
static uint8_t flash_WaitBusy(void)
{

    uint32_t checkCount = 0;

    // Check if the busy bit is 1
    while(flash_ReadStatus() & 0x01){

        checkCount++;

        // so we don't wait forever
        if(checkCount >= 100000UL){
            return 0;
        }
    }

    return 1; // Flash is ready
}


// Enables writing and erasing of flash
static uint8_t flash_WriteEnable(void)
{

    LATBbits.LATB15 = 0; // Select flash

    flash_Transfer(0x06); // Write enable command

    LATBbits.LATB15 = 1; // Deselect flash

    // Check if write enable bit was set
    return (flash_ReadStatus() & 0x02) != 0;
}


// Erases one 4KB sector of flash
uint8_t flash_EraseSector(uint32_t address)
{

    // Check that address is valid and sector aligned
    if(address >= 0x400000UL ||
       (address % 4096UL) != 0){
        return 0;
    }

    // Make sure flash is ready
    if(!flash_WaitBusy()){
        return 0;
    }

    // Enable erasing
    if(!flash_WriteEnable()){
        return 0;
    }

    LATBbits.LATB15 = 0; // Select flash

    flash_Transfer(0x20); // Sector erase command

    // Send the 24-bit address
    flash_Transfer((uint8_t)(address >> 16));
    flash_Transfer((uint8_t)(address >> 8));
    flash_Transfer((uint8_t)address);

    LATBbits.LATB15 = 1; // Start erase operation

    // Wait for erase to finish
    return flash_WaitBusy();
}


// Writes audio data within one flash page
static uint8_t flash_WritePage(uint32_t address, const uint8_t *data, uint16_t length){

    // Check that the data fits within one page
    if(length == 0 || length > 256 ||
       (address % 256UL) + length > 256UL){
        return 0;
    }

    // Check that the address is valid
    if(address >= 0x400000UL ||
       length > 0x400000UL - address ||
       data == 0){
        return 0;
    }

    // Wait until flash is ready
    if(!flash_WaitBusy()){
        return 0;
    }

    // Enable writing
    if(!flash_WriteEnable()){
        return 0;
    }

    LATBbits.LATB15 = 0; // Select flash

    flash_Transfer(0x02); // Page program command

    // Send the three address bytes
    flash_Transfer((uint8_t)(address >> 16));
    flash_Transfer((uint8_t)(address >> 8));
    flash_Transfer((uint8_t)address);

    // Send all audio bytes
    for(uint16_t i = 0; i < length; i++){
        flash_Transfer(data[i]);
    }

    LATBbits.LATB15 = 1; // Begin programming

    return flash_WaitBusy();
}


// Writes data across multiple flash pages
uint8_t flash_Write(uint32_t address, const uint8_t *data, uint16_t length)
{

    // Check that the address and length are valid
    if(address >= 0x400000UL ||
       length > 0x400000UL - address ||
       data == 0){
        return 0;
    }

    while(length > 0){

        // Calculate remaining space in current page
        uint16_t remainingPageSpace = 256 - (address % 256UL);

        // Determine how many bytes to write
        uint16_t bytesToWrite = length;

        if(bytesToWrite > remainingPageSpace){
            bytesToWrite = remainingPageSpace;
        }

        // Write the bytes that fit in the current page
        if(!flash_WritePage(address, data, bytesToWrite)){
            return 0;
        }

        address += bytesToWrite; // Move flash address
        data += bytesToWrite;    // Move data pointer
        length -= bytesToWrite;  // Update remaining bytes
    }

    return 1;
}


// Reads stored data from flash
uint8_t flash_Read(uint32_t address, uint8_t *data, uint16_t length)
{

    // Check that the address and length are valid
    if(address >= 0x400000UL ||
       length > 0x400000UL - address ||
       data == 0){
        return 0;
    }

    LATBbits.LATB15 = 0; // Select flash

    flash_Transfer(0x03); // Read data command

    // Send the three address bytes
    flash_Transfer((uint8_t)(address >> 16));
    flash_Transfer((uint8_t)(address >> 8));
    flash_Transfer((uint8_t)address);

    // Receive and store the requested bytes
    for(uint16_t i = 0; i < length; i++){
        data[i] = flash_Transfer(0x00);
    }

    LATBbits.LATB15 = 1; // Deselect flash

    return 1;
}
