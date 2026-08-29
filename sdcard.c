#include "sdcard.h"
#include "spi.h"
#include "ff.h"     /* FatFs */
#include <string.h>

/* SD SPI-mode commands */
#define CMD0    (0)         /* GO_IDLE_STATE */
#define CMD8    (8)         /* SEND_IF_COND */
#define CMD9    (9)         /* SEND_CSD */
#define CMD17   (17)        /* READ_SINGLE_BLOCK */
#define CMD24   (24)        /* WRITE_BLOCK */
#define CMD55   (55)        /* APP_CMD */
#define CMD58   (58)        /* READ_OCR */
#define ACMD41  (41)        /* SD_SEND_OP_COND */

static FATFS s_fatfs;
static bool  s_sdHighCapacity = false;

static void SD_CS_Select(bool select)
{
    /* TODO: drive the CS GPIO pin low (select) or high (deselect) */
    (void)select;
}

static uint8_t SD_SendCommand(uint8_t cmd, uint32_t arg, uint8_t crc)
{
    uint8_t resp;
    uint8_t frame[6] = {
        (uint8_t)(0x40 | cmd),
        (uint8_t)(arg >> 24), (uint8_t)(arg >> 16),
        (uint8_t)(arg >> 8),  (uint8_t)(arg),
        crc
    };

    SPI_TransferBlock(frame, NULL, sizeof(frame));

    /* Wait for a valid response (R1) - up to 8 tries */
    for (int i = 0; i < 8; i++)
    {
        resp = SPI_TransferByte(0xFF);
        if ((resp & 0x80) == 0)
        {
            break;
        }
    }
    return resp;
}

bool SD_Init(void)
{
    uint8_t r1;
    uint32_t retry;

    /* Reset SD Card */
    SD_CS_Select(false);
    for (int i = 0; i < 10; i++)
    {
        SPI_TransferByte(0xFF);   /* >= 74 dummy clocks with CS high */
    }

    SD_CS_Select(true);
    r1 = SD_SendCommand(CMD0, 0, 0x95);
    if (r1 != 0x01)
    {
        SD_CS_Select(false);
        return false;   /* card did not enter idle state */
    }

    /* Send Initialization Commands: check voltage range (CMD8) */
    r1 = SD_SendCommand(CMD8, 0x1AA, 0x87);
    if (r1 == 0x01)
    {
        uint8_t ocrEcho[4];
        SPI_TransferBlock(NULL, ocrEcho, 4);   /* discard the R7 trailing bytes */
    }

    /* Set SPI Communication: bring card out of idle with ACMD41 */
    retry = 0;
    do
    {
        SD_SendCommand(CMD55, 0, 0x01);
        r1 = SD_SendCommand(ACMD41, 0x40000000, 0x01);
        retry++;
    } while (r1 != 0x00 && retry < 1000);

    if (r1 != 0x00)
    {
        SD_CS_Select(false);
        return false;
    }

    /* Check card capacity type (SDHC/SDXC vs SDSC) via CMD58 */
    r1 = SD_SendCommand(CMD58, 0, 0x01);
    if (r1 == 0x00)
    {
        uint8_t ocr[4];
        SPI_TransferBlock(NULL, ocr, 4);
        s_sdHighCapacity = (ocr[0] & 0x40) != 0;
    }
    SD_CS_Select(false);

    /* Now that the card is initialized, SPI can run faster */
    SPI_SetSpeed(SPI_SD_BAUD_FAST);

    /* Mount FATFS File System */
    if (f_mount(&s_fatfs, "", 1) != FR_OK)
    {
        return false;
    }

    /* SD Card Ready */
    return true;
}

bool SD_ReadBlock(uint32_t blockAddr, uint8_t *buf)
{
    uint8_t r1, token;
    uint32_t addr = s_sdHighCapacity ? blockAddr : (blockAddr * 512U);

    SD_CS_Select(true);
    r1 = SD_SendCommand(CMD17, addr, 0x01);
    if (r1 != 0x00)
    {
        SD_CS_Select(false);
        return false;
    }

    /* wait for data start token (0xFE) */
    do {
        token = SPI_TransferByte(0xFF);
    } while (token != 0xFE);

    SPI_TransferBlock(NULL, buf, 512);
    SPI_TransferByte(0xFF); /* CRC (ignored) */
    SPI_TransferByte(0xFF);

    SD_CS_Select(false);
    return true;
}

bool SD_WriteBlock(uint32_t blockAddr, const uint8_t *buf)
{
    uint8_t r1;
    uint32_t addr = s_sdHighCapacity ? blockAddr : (blockAddr * 512U);
    uint8_t token = 0xFE;

    SD_CS_Select(true);
    r1 = SD_SendCommand(CMD24, addr, 0x01);
    if (r1 != 0x00)
    {
        SD_CS_Select(false);
        return false;
    }

    SPI_TransferBlock(&token, NULL, 1);
    SPI_TransferBlock(buf, NULL, 512);
    SPI_TransferByte(0xFF); /* CRC (dummy) */
    SPI_TransferByte(0xFF);

    r1 = SPI_TransferByte(0xFF);
    SD_CS_Select(false);

    return ((r1 & 0x1F) == 0x05);
}