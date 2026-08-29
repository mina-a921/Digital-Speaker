#include "audio.h"
#include "i2s.h"
#include "ff.h"
#include <string.h>

#define AUDIO_BUF_SIZE   4096U   /* per half-buffer, in bytes */

/* Minimal RIFF/WAVE header layout (PCM, 44-byte header) */
typedef struct
{
    char     riff[4];       /* "RIFF" */
    uint32_t chunkSize;
    char     wave[4];       /* "WAVE" */
    char     fmt[4];        /* "fmt " */
    uint32_t fmtSize;
    uint16_t audioFormat;   /* 1 = PCM */
    uint16_t numChannels;
    uint32_t sampleRate;
    uint32_t byteRate;
    uint16_t blockAlign;
    uint16_t bitsPerSample;
    char     dataId[4];     /* "data" */
    uint32_t dataSize;
} wav_header_t;

static FIL          s_wavFile;
static wav_header_t s_wavHeader;
static uint8_t       s_buf[2][AUDIO_BUF_SIZE];
static uint8_t        s_activeBuf;
static bool           s_fileOpen = false;
static bool           s_finished = true;

void Audio_Init(void)
{
    /* Allocate Audio Buffer -- static double buffer declared above,
       avoids heap fragmentation on the MCU */

    /* Clear Buffer */
    memset(s_buf, 0, sizeof(s_buf));

    s_fileOpen = false;
    s_finished = true;

    /* File is opened explicitly via Audio_Open() once a track is selected */
}

bool Audio_Open(const char *filename)
{
    UINT br;

    if (s_fileOpen)
    {
        f_close(&s_wavFile);
        s_fileOpen = false;
    }

    /* Open WAV File */
    if (f_open(&s_wavFile, filename, FA_READ) != FR_OK)
    {
        return false;
    }

    if (f_read(&s_wavFile, &s_wavHeader, sizeof(s_wavHeader), &br) != FR_OK ||
        br != sizeof(s_wavHeader))
    {
        f_close(&s_wavFile);
        return false;
    }

    if (memcmp(s_wavHeader.riff, "RIFF", 4) != 0 ||
        memcmp(s_wavHeader.wave, "WAVE", 4) != 0 ||
        s_wavHeader.audioFormat != 1)
    {
        f_close(&s_wavFile);
        return false;   /* not an uncompressed PCM WAV file */
    }

    I2S_Configure(s_wavHeader.sampleRate, s_wavHeader.bitsPerSample, s_wavHeader.numChannels);

    s_activeBuf = 0;
    s_fileOpen  = true;
    s_finished  = false;
    return true;
}

void Audio_Play(void)
{
    UINT br;

    if (!s_fileOpen || s_finished)
    {
        return;
    }

    /* Wait for the previous DMA transfer on this half-buffer to complete */
    while (I2S_IsBusy())
    {
        /* MCU is free to do other work here; kept simple for clarity */
    }

    /* Read Audio Data */
    if (f_read(&s_wavFile, s_buf[s_activeBuf], AUDIO_BUF_SIZE, &br) != FR_OK || br == 0)
    {
        s_finished = true;
        f_close(&s_wavFile);
        s_fileOpen = false;
        return;
    }

    /* Copy Data to Buffer -- f_read above writes straight into the
       active half-buffer, so no extra copy is required */

    /* Send Samples through I2S */
    I2S_SendBuffer(s_buf[s_activeBuf], br);

    /* swap to the other half-buffer so it can be filled while this one plays */
    s_activeBuf ^= 1U;

    /* Repeat Until End of File -- Audio_Play() is called again from the
       main loop, which re-enters this function until s_finished is set */
}

bool Audio_IsFinished(void)
{
    return s_finished;
}