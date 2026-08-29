#ifndef SDCARD_H
#define SDCARD_H

#include <stdint.h>
#include <stdbool.h>

bool SD_Init(void);

bool SD_ReadBlock(uint32_t blockAddr, uint8_t *buf);

bool SD_WriteBlock(uint32_t blockAddr, const uint8_t *buf);

#endif /* SDCARD_H */