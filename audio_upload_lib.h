/* 
 * File:   audio_upload_lib.h
 * Author: sumca
 *
 * Created on December 9, 2026, 7:39 PM
 */

#ifndef AUDIO_UPLOAD_LIB_H
#define AUDIO_UPLOAD_LIB_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

uint8_t upload_Begin(void);
uint32_t get_length(void);
uint8_t upload_Erase(uint32_t addr, uint32_t length);
uint8_t get_audio(uint32_t addr, uint32_t length);

#ifdef __cplusplus
}
#endif

#endif /* AUDIO_UPLOAD_LIB_H */
