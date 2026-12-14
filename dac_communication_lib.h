#ifndef DAC_COMMUNICATION_LIB_H
#define DAC_COMMUNICATION_LIB_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Initialize DAC
void DAC_init(void);

// Send audio sample to DAC
void DAC_write(uint16_t value);

#ifdef __cplusplus
}
#endif

#endif
