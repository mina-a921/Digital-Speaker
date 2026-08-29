#include "spi.h"
#include "fsl_spi.h"
#include "fsl_clock.h"
#include "fsl_iocon.h"
#include "fsl_common.h"

/* Adjust FLEXCOMM instance / pins to match the actual board schematic */
#define SPI_SD_BASE   SPI3

void SPI_Init(void)
{
    spi_master_config_t masterConfig;

    /* Enable SPI Clock */
    CLOCK_AttachClk(kFRO12M_to_FLEXCOMM3);
    CLOCK_EnableClock(kCLOCK_FlexComm3);

    /* Configure SPI Pins (MOSI/MISO/SCK/CS via IOCON) */
    const uint32_t pinConfig = IOCON_FUNC1 | IOCON_MODE_INACT | IOCON_DIGITAL_EN;
    IOCON_PinMuxSet(IOCON, 0, 0, pinConfig);  /* SCK  - update port/pin */
    IOCON_PinMuxSet(IOCON, 0, 1, pinConfig);  /* MOSI - update port/pin */
    IOCON_PinMuxSet(IOCON, 0, 2, pinConfig);  /* MISO - update port/pin */
    IOCON_PinMuxSet(IOCON, 0, 3, pinConfig);  /* CS   - update port/pin */

    /* Set SPI Clock Speed + Configure SPI Mode (Mode 0, MSB first) */
    SPI_MasterGetDefaultConfig(&masterConfig);
    masterConfig.baudRate_Bps  = SPI_SD_BAUD_INIT;
    masterConfig.polarity      = kSPI_ClockPolarityActiveHigh;
    masterConfig.phase         = kSPI_ClockPhaseFirstEdge;
    masterConfig.direction     = kSPI_MsbFirst;
    masterConfig.dataWidth     = kSPI_Data8Bits;
    masterConfig.sselNum       = kSPI_Ssel0;
    masterConfig.sselPol       = kSPI_SpolActiveAllLow;

    /* Enable SPI Peripheral */
    SPI_MasterInit(SPI_SD_BASE, &masterConfig, CLOCK_GetFlexCommClkFreq(3U));
}

void SPI_SetSpeed(uint32_t baudrate)
{
    SPI_MasterSetBaudRate(SPI_SD_BASE, baudrate, CLOCK_GetFlexCommClkFreq(3U));
}

uint8_t SPI_TransferByte(uint8_t data)
{
    uint8_t rx = 0xFF;
    spi_transfer_t xfer = {0};

    xfer.txData   = &data;
    xfer.rxData   = &rx;
    xfer.dataSize = 1;

    SPI_MasterTransferBlocking(SPI_SD_BASE, &xfer);
    return rx;
}

void SPI_TransferBlock(const uint8_t *tx, uint8_t *rx, uint32_t len)
{
    spi_transfer_t xfer = {0};

    xfer.txData   = (uint8_t *)tx;
    xfer.rxData   = rx;
    xfer.dataSize = len;

    SPI_MasterTransferBlocking(SPI_SD_BASE, &xfer);
}