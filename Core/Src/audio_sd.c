/*
 * audio_sd.c
 *
 *  Created on: Mar 1, 2026
 *      Author: alber
 */
#include "audio_sd.h"
#include "stdio.h"
#include "fatfs.h"
#include<stdint.h>
#include <string.h>


static uint16_t file_index=1;
static char filename[20];
static UINT bytes_written=0;


static FRESULT sd_result;
static FATFS sd_card;
static FIL wavFile;



wav_header wave_head;



void init_wave_header()
{
	memcpy(wave_head.riff_header,"RIFF",4);
	wave_head.wav_size=0;
	memcpy(wave_head.wave_header,"WAVE",4);
	memcpy(wave_head.fmt_header,"fmt ",4);
	wave_head.fmt_chunk_size=16; //Should be 16 for PCM
	wave_head.audio_format=1; // Should be 1 for PCM. 3 for IEEE Float
	wave_head.num_channels=1;
	wave_head.sample_rate=44100;
	wave_head.byte_rate=88200;
	wave_head.block_align=2;
	wave_head.bit_depth=16;
	memcpy(wave_head.data_header,"data",4);
	wave_head.data_bytes=0;



}

void sd_card_init()
{
	sd_result=f_mount(&sd_card,"",1);
	if(sd_result!=FR_OK)
	{
		printf("Error in mounting SD card : %d \r\n", sd_result);
	}
	else
	{
		printf("Succeeded in mounting sd_card\r\n");
	}
}


void start_recording()
{
	init_wave_header();
	snprintf(filename,sizeof(filename),"REC%03d.wav",file_index++);
	printf("Filename %s \n", filename);
	sd_result=f_open(&wavFile,filename,FA_WRITE | FA_OPEN_ALWAYS | FA_CREATE_ALWAYS);
    if(sd_result == FR_OK) {
  	printf("File is opened successfully for writing\r\n");
    } else {
  	printf("f_open error (%i)\r\n", sd_result);
    }

    sd_result=f_write(&wavFile,(uint8_t *)&wave_head,sizeof(wav_header),&bytes_written);
    if(bytes_written!=sizeof(wav_header))
    {
    	printf("Error in writing wave header into the file\r\n");
    }
}

void write2wav_file(uint8_t *data, uint16_t data_size)
{
    sd_result = f_write(&wavFile, (void *)data, data_size, (UINT*)&bytes_written);

    wave_head.data_bytes+=bytes_written;

}

void stop_recording()
{
	wave_head.wav_size=wave_head.data_bytes+36;
	bytes_written=0;
	f_lseek(&wavFile,0);
	sd_result=f_write(&wavFile,&wave_head,sizeof(wav_header),&bytes_written);
	if(sd_result!=0)
	{
		printf("Error in updating the Wave Header\r\n");
		while(1);
	}
	f_close(&wavFile);
	printf("Closed the file\r\n");
}
