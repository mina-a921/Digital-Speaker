##ifndef AUDIO_H
#define AUDIO_H

#include <stdbool.h>

/**
 * @brief Initialize the audio playback module.
 */
void Audio_Init(void);

/**
 * @brief Open a WAV audio file from the SD card.
 *
 * @param filename Name/path of the WAV file.
 * @return true if the file was opened and validated successfully.
 */
bool Audio_Open(const char *filename);

/**
 * @brief Read audio data from the WAV file and send it through I2S.
 */
void Audio_Play(void);

/**
 * @brief Check whether the current audio track has finished playing.
 *
 * @return true if playback has finished.
 */
bool Audio_IsFinished(void);

#endif /* AUDIO_H */