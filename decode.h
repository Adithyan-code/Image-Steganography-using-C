
#ifndef DECODE_H
#define DECODE_H

#include <stdio.h>
#include "common.h"
#include <unistd.h>

typedef struct DecodeInfo
{
    char stego_name[50];
    FILE *stego_img;
    int secret_extn_size;
    char secret_extn[20];
    int secret_file_size;
    char secret_file_output[100];
    FILE *secret_fptr;
} DecodeInfo;

Status validate_decode_args(char *argv[], DecodeInfo *decInfo);
Status do_decoding(char *argv[], DecodeInfo *decInfo);
Status open_decode_files(DecodeInfo *decInfo);
Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo);
Status decode_secret_file_extn(DecodeInfo *decInfo);
Status decode_secret_file_data(DecodeInfo *decInfo);
Status decode_1byte_from_lsb(char *data, char *decoded_char);
Status decode_4byte_from_lsb(char *data, char *buffer_32);

#endif
