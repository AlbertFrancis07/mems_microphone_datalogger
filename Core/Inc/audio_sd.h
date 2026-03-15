/*
 * audio_sd.h
 *
 *  Created on: Mar 1, 2026
 *      Author: alber
 */

#ifndef INC_AUDIO_SD_H_
#define INC_AUDIO_SD_H_
#include <stdint.h>
#include "fatfs.h"

#define WAV_WRITE_SAMPLE_COUNT 2048

typedef struct  __attribute__((packed)) {
    // RIFF Header
    char riff_header[4]; // Contains "RIFF"
    uint32_t wav_size; // Size of the wav portion of the file, which follows the first 8 bytes. File size - 8
    char wave_header[4]; // Contains "WAVE"

    // Format Header
    char fmt_header[4]; // Contains "fmt " (includes trailing space)
    uint32_t fmt_chunk_size; // Should be 16 for PCM
    uint16_t audio_format; // Should be 1 for PCM. 3 for IEEE Float
    uint16_t num_channels;
    uint32_t sample_rate;
    uint32_t byte_rate; // Number of bytes per second. sample_rate * num_channels * Bytes Per Sample
    uint16_t block_align; // num_channels * Bytes Per Sample
    uint16_t bit_depth; // Number of bits per sample

    // Data
    char data_header[4]; // Contains "data"
    uint32_t data_bytes; // Number of bytes in data. Number of samples * num_channels * sample byte size
    // uint8_t bytes[]; // Remainder of wave file is bytes
} wav_header;


void init_wave_header();
void sd_card_init();
void start_recording();
void write2wav_file(uint8_t *data, uint16_t data_size);
void stop_recording();

#endif /* INC_AUDIO_SD_H_ */
