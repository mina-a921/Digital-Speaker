#ifndef SPI_H
#define SPI_H

#include <stdint.h>

#define SPI_SD_BAUD_INIT  400000U
#define SPI_SD_BAUD_FAST  12000000U

void SPI_Init(void);

void SPI_SetSpeed(uint32_t baudrate);

uint8_t SPI_TransferByte(uint8_t data);

void SPI_TransferBlock(const uint8_t *tx, uint8_t *rx, uint32_t len);

#endif /* SPI_H */