/* 
 * File:   flash_storage_lib.h
 * Author: sumca
 *
 * Created on November 28, 2026, 12:56 PM
 */

#ifndef FLASH_STORAGE_LIB_H
#define FLASH_STORAGE_LIB_H

#include <stdint.h>

// Initialize SPI flash
void flash_Init(void);

// Read flash identification
uint32_t flash_ReadID(void);

// Erase one sector
uint8_t flash_EraseSector(uint32_t address);

// Write data to flash
uint8_t flash_Write(uint32_t address,
                    const uint8_t *data,
                    uint16_t length);

// Read data from flash
uint8_t flash_Read(uint32_t address,
                   uint8_t *data,
                   uint16_t length);

#endif
