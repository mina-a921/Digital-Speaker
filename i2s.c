#include "i2s.h"
#include "fsl_i2s.h"
#include "fsl_i2s_dma.h"
#include "fsl_dma.h"
#include "fsl_clock.h"

#define I2S_TX_BASE   I2S7   /* adjust FLEXCOMM/I2S instance to your board */
#define I2S_DMA_BASE  DMA0
#define I2S_DMA_CH    2U

static i2s_config_t     s_i2sConfig;
static i2s_dma_handle_t s_i2sTxHandle;
static dma_handle_t     s_dmaHandle;
static volatile bool    s_txBusy = false;

static void I2S_TxCallback(I2S_Type *base, i2s_dma_handle_t *handle, status_t status, void *userData)
{
    (void)base; (void)handle; (void)status; (void)userData;
    s_txBusy = false;
}

void I2S_Init(void)
{
    /* Enable I2S Clock */
    CLOCK_AttachClk(kAUDIO_PLL_to_FLEXCOMM7);
    CLOCK_EnableClock(kCLOCK_FlexComm7);

    /* Configure Audio Format (defaults, refined in I2S_Configure) */
    I2S_TxGetDefaultConfig(&s_i2sConfig);
    s_i2sConfig.masterSlave = kI2S_MasterSlaveNormalMaster;

    /* Set Sample Rate (default 44.1kHz stereo 16-bit, may be reconfigured per file) */
    I2S_Configure(44100U, 16U, 2U);

    /* DMA setup so audio playback does not block the CPU */
    DMA_Init(I2S_DMA_BASE);
    DMA_EnableChannel(I2S_DMA_BASE, I2S_DMA_CH);
    DMA_CreateHandle(&s_dmaHandle, I2S_DMA_BASE, I2S_DMA_CH);

    I2S_TxTransferCreateHandleDMA(I2S_TX_BASE, &s_i2sTxHandle, I2S_TxCallback, NULL, &s_dmaHandle);

    /* Enable I2S Interface */
    I2S_TxInit(I2S_TX_BASE, &s_i2sConfig);
}

void I2S_Configure(uint32_t sampleRate, uint8_t bitsPerSample, uint8_t channels)
{
    s_i2sConfig.dataLength   = bitsPerSample;
    s_i2sConfig.frameLength  = bitsPerSample * channels;
    s_i2sConfig.position     = 0U;
    s_i2sConfig.divider      = CLOCK_GetFlexCommClkFreq(7U) / (sampleRate * bitsPerSample * channels);

    I2S_TxInit(I2S_TX_BASE, &s_i2sConfig);
}

void I2S_SendBuffer(const uint8_t *data, uint32_t len)
{
    i2s_transfer_t xfer;
    xfer.data     = (uint8_t *)data;
    xfer.dataSize = len;

    s_txBusy = true;
    I2S_TxTransferSendDMA(I2S_TX_BASE, &s_i2sTxHandle, xfer);
}

bool I2S_IsBusy(void)
{
    return s_txBusy;
}