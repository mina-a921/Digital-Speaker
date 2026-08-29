#include "LPC5506.h"

#include "spi.h"
#include "i2s.h"
#include "sdcard.h"
#include "audio.h"

int main(void)
{
    SPI_Init();

    if (!SD_Init())
    {
        while (1) { }
    }

    I2S_Init();

    Audio_Init();

    if (!Audio_Open("track1.wav"))
    {
        while (1) { }
    }

    while (1)
    {
        Audio_Play();

        if (Audio_IsFinished())
        {
            Audio_Open("track1.wav");
        }
    }
}