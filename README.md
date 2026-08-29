# 🎧 Digital Speaker — Embedded Audio Player

An embedded digital audio playback system based on the **NXP LPC5506 microcontroller**, designed to read WAV audio files from an SD card and transmit digital audio through **I2S** to a **MAX98357A I2S audio amplifier** and speaker.

The project combines embedded firmware development, peripheral communication, digital audio interfaces, file-system management, DMA-based data transfer, and modular software architecture.

---

## 📌 Overview

The system is designed as a compact embedded audio player in which an audio file stored on an SD card is read by the LPC5506, processed at the firmware level, and transmitted as a digital audio stream through the I2S interface.

The MAX98357A receives the I2S audio stream and drives the connected speaker.

### Audio Pipeline

**SD Card → SPI → LPC5506 → WAV/PCM → Audio Buffer → I2S → MAX98357A → Speaker**

---

## 🎯 Project Objectives

The main objectives of this project were:

* Design and implement an embedded digital audio playback system.
* Read WAV audio files from an SD card.
* Establish SPI-based communication with external storage.
* Use **FatFs** for file-system access.
* Parse basic WAV/PCM audio parameters.
* Configure and use the **I2S** digital audio interface.
* Implement DMA-based audio data transfer.
* Explore double-buffered audio data handling.
* Develop the firmware using a modular software architecture.
* Gain practical experience in embedded-system hardware/software integration.

---

## 🧩 System Architecture

```text
                    ┌─────────────────────┐
                    │       SD Card       │
                    │     WAV / PCM File  │
                    └──────────┬──────────┘
                               │
                              SPI
                               │
                               ▼
                    ┌─────────────────────┐
                    │       LPC5506       │
                    │   Microcontroller   │
                    │                     │
                    │       FatFs         │
                    │    WAV Parser       │
                    │    Audio Buffer     │
                    │                     │
                    │      DMA + I2S      │
                    └──────────┬──────────┘
                               │
                              I2S
                               │
                               ▼
                    ┌─────────────────────┐
                    │      MAX98357A      │
                    │   I2S Audio Amp     │
                    └──────────┬──────────┘
                               │
                               ▼
                          🔊 Speaker
```

---

## 🔧 Hardware

### Main Components

| Component     | Role                                                 |
| ------------- | ---------------------------------------------------- |
| **LPC5506**   | Main microcontroller and audio processing controller |
| **SD Card**   | External storage for WAV audio files                 |
| **MAX98357A** | Digital I2S audio amplifier                          |
| **Speaker**   | Audio output                                         |

### Interfaces

| Interface     | Purpose                                   |
| ------------- | ----------------------------------------- |
| **SPI**       | Communication between LPC5506 and SD card |
| **I2S**       | Digital audio transmission to MAX98357A   |
| **DMA**       | Efficient transfer of audio data          |
| **GPIO / CS** | SD card device selection                  |

---

## 💻 Firmware Architecture

The firmware is divided into independent modules to keep the system organized and easier to maintain.

```text
main.c
  │
  ├── spi.c / spi.h
  │       └── SPI communication
  │
  ├── sdcard.c / sdcard.h
  │       └── SD card initialization and block access
  │
  ├── audio.c / audio.h
  │       └── WAV file handling and audio playback
  │
  └── i2s.c / i2s.h
          └── I2S configuration and DMA audio transfer
```

This modular structure allows each subsystem to be developed and debugged independently.

---

## 🎵 Audio Playback

The firmware is designed around standard **WAV/PCM** audio files.

When a track is opened, the firmware reads the WAV header and extracts parameters such as:

* Sample rate
* Number of channels
* Bits per sample
* Audio format

The I2S interface is then configured according to the detected audio parameters.

The playback flow is approximately:

```text
Open WAV File
      │
      ▼
Read WAV Header
      │
      ▼
Validate PCM Format
      │
      ▼
Configure I2S
      │
      ▼
Read Audio Data
      │
      ▼
Store in Audio Buffer
      │
      ▼
Transfer through I2S + DMA
      │
      ▼
MAX98357A
      │
      ▼
Speaker
```

---

## ⚡ DMA-Based Audio Transfer

DMA is used to transfer audio data without requiring the CPU to manually handle every data transfer.

The firmware uses an I2S DMA handle together with a dedicated DMA channel.

A callback mechanism is used to indicate completion of an I2S DMA transfer.

This approach is intended to reduce CPU overhead and provide a more suitable architecture for continuous audio streaming.

---

## 🔄 Double Buffering

The audio module uses two statically allocated audio buffers:

```text
Buffer 0
┌─────────────────────────────┐
│       Audio Data            │
└─────────────────────────────┘

Buffer 1
┌─────────────────────────────┐
│       Audio Data            │
└─────────────────────────────┘
```

The buffers are alternated during playback.

This architecture provides a foundation for continuous audio streaming, where one buffer can be prepared while the other is being transmitted.

---

## 📂 Project Structure

```text
Digital-Speaker/
│
├── firmware/
│   ├── audio.c
│   ├── audio.h
│   ├── i2s.c
│   ├── i2s.h
│   ├── main.c
│   ├── sdcard.c
│   ├── sdcard.h
│   ├── spi.c
│   └── spi.h
│
├── proteus/
│
├── docs/
│   └── Digital-Speaker-Project-Report.pdf
│
├── images/
│   └── hardware-concept.*
│
└── README.md
```

---

## 🛠️ Development Environment

The project was developed around an LPC5506 embedded environment using the NXP MCUXpresso SDK peripheral drivers.

Key software components include:

* **C**
* **Keil µVision project environment**
* **NXP MCUXpresso SDK drivers**
* **FatFs**
* SPI peripheral driver
* I2S peripheral driver
* DMA driver

---

## 📡 Peripheral Configuration

The firmware architecture uses:

```text
SPI
└── FLEXCOMM3
    └── SD Card

I2S
└── FLEXCOMM7
    └── MAX98357A

DMA
└── DMA0
    └── Audio transfer channel
```

The exact pin assignment and final hardware configuration depend on the target LPC5506 board and schematic.

---

## ⚠️ Hardware Validation

> **Hardware validation: Planned / Not fully validated on physical hardware.**

The firmware architecture and peripheral configuration were developed as part of the project implementation. However, the complete system has **not been fully validated on physical hardware**.

In particular, the final SPI chip-select implementation, exact board pin mapping, and end-to-end audio output require further hardware-level verification.

This repository therefore represents the implemented firmware architecture and development work rather than a fully validated commercial-grade audio player.

---

## 🚧 Current Limitations

The current implementation has several areas that can be improved:

* Final GPIO implementation for SD card chip select.
* Verification of the exact SPI pin configuration on the target board.
* Complete physical validation of the SD card interface.
* End-to-end verification of I2S communication with the MAX98357A.
* More robust WAV parsing for non-standard WAV headers and additional chunks.
* Improved non-blocking audio streaming.
* Better error handling and timeout mechanisms.
* Verification of different sample rates, channel configurations, and bit depths.

---

## 🔮 Future Improvements

Possible future developments include:

* 🎵 Playlist and multiple-track support
* ⏯️ Play / Pause / Stop controls
* 🔊 Digital volume control
* 🎚️ Equalizer and basic DSP processing
* 📟 LCD/OLED user interface
* 🎛️ Physical control buttons or rotary encoder
* 📱 Wireless or Bluetooth control
* 🔋 Battery-powered operation
* ⚡ Fully non-blocking double-buffered streaming
* 🔍 More robust WAV/RIFF parser
* 🧪 Complete hardware validation and audio quality testing

---

## 📚 What This Project Demonstrates

This project demonstrates practical experience with several embedded-system concepts:

* Microcontroller peripheral configuration
* SPI communication
* I2S digital audio
* SD card interfacing
* File-system integration using FatFs
* WAV/PCM file handling
* DMA-based data transfer
* Audio buffering
* Modular embedded firmware architecture
* Hardware/software system integration

---

## 📄 Documentation

Detailed project documentation will be added to the `docs/` directory.

The repository can contain both the original Persian project report and an English technical version when available.

---

## 📌 Project Status

**Status:** 🟡 Prototype / Development

The core firmware architecture has been implemented, while complete physical hardware validation and end-to-end audio output verification remain future work.

---

## 👤 Author

**Mina**

Electrical Engineering — Digital Systems

---

## ⭐ Notes

This project was developed as an academic embedded-systems project with an emphasis on understanding digital audio playback, peripheral communication, and modular firmware design.
