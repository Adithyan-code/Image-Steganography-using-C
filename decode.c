
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "decode.h"
#include "common.h"

Status validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    (void)decInfo;

    if (argv[2] == NULL)
    {
        printf("Stego image filename is missing!!!\n");
        return failure;
    }

    int len = strlen(argv[2]);

    if (len < 4 || strcmp(argv[2] + len - 4, ".bmp") != 0)
    {
        printf("Invalid image extension!!!\n");
        return failure;
    }

    return success;
}

Status do_decoding(char *argv[], DecodeInfo *decInfo)
{
    printf("Decoding started...\n");
    sleep(1);

    if (validate_decode_args(argv, decInfo) == failure)
        return failure;

    strcpy(decInfo->stego_name, argv[2]);
    printf("Stego image filename copied.\n");
    sleep(1);

    if (open_decode_files(decInfo) == failure)
    {
        printf("Unable to open stego image.\n");
        return failure;
    }

    printf("Stego image opened successfully.\n");
    sleep(1);

    if (fseek(decInfo->stego_img, 54, SEEK_SET) != 0)
        return failure;

    printf("Skipped BMP header.\n");
    sleep(1);

    if (decode_magic_string(MAGIC_STRING, decInfo) == failure)
    {
        printf("Magic string decoding failed.\n");
        return failure;
    }
    sleep(1);

    if (decode_secret_file_extn(decInfo) == failure)
    {
        printf("File extension decoding failed.\n");
        return failure;
    }
    sleep(1);

    if (decode_secret_file_data(decInfo) == failure)
    {
        printf("Secret file decoding failed.\n");
        return failure;
    }
    sleep(1);

    fclose(decInfo->secret_fptr);
    decInfo->secret_fptr = NULL;

    fclose(decInfo->stego_img);
    decInfo->stego_img = NULL;

    printf("Decoding completed successfully!\n");

    return success;
}

Status open_decode_files(DecodeInfo *decInfo)
{
    decInfo->stego_img = fopen(decInfo->stego_name, "rb");

    if (decInfo->stego_img == NULL)
    {
        printf("Unable to open stego image.\n");
        return failure;
    }

    printf("Input file opened successfully.\n");
    sleep(1);

    return success;
}

Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo)
{
    char data[8];
    char decoded_char;

    for (int i = 0; magic_string[i] != '\0'; i++)
    {
        if (fread(data, 1, 8, decInfo->stego_img) != 8)
            return failure;

        if (decode_1byte_from_lsb(data, &decoded_char) == failure)
            return failure;

        if (decoded_char != magic_string[i])
            return failure;
    }

    printf("Magic string verified successfully.\n");
    sleep(1);

    return success;
}

Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    char buffer_32[32];
    char size_buffer[4];

    if (fread(buffer_32, 1, 32, decInfo->stego_img) != 32)
        return failure;

    if (decode_4byte_from_lsb(buffer_32, size_buffer) == failure)
        return failure;

    decInfo->secret_extn_size =
        ((unsigned char)size_buffer[0] << 24) |
        ((unsigned char)size_buffer[1] << 16) |
        ((unsigned char)size_buffer[2] << 8) |
        (unsigned char)size_buffer[3];

    if (decInfo->secret_extn_size <= 0 ||
        (unsigned int)decInfo->secret_extn_size >= sizeof(decInfo->secret_extn))
        return failure;

    char data[8];

    for (int i = 0; i < decInfo->secret_extn_size; i++)
    {
        if (fread(data, 1, 8, decInfo->stego_img) != 8)
            return failure;

        if (decode_1byte_from_lsb(data, &decInfo->secret_extn[i]) == failure)
            return failure;
    }

    decInfo->secret_extn[decInfo->secret_extn_size] = '\0';

    strcpy(decInfo->secret_file_output, "decoded");
    strcat(decInfo->secret_file_output, decInfo->secret_extn);

    printf("Secret file extension decoded: %s\n", decInfo->secret_extn);
    printf("Output filename: %s\n", decInfo->secret_file_output);
    sleep(1);

    return success;
}

Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char buffer_32[32];
    char size_buffer[4];

    if (fread(buffer_32, 1, 32, decInfo->stego_img) != 32)
        return failure;

    if (decode_4byte_from_lsb(buffer_32, size_buffer) == failure)
        return failure;

    decInfo->secret_file_size =
        ((unsigned char)size_buffer[0] << 24) |
        ((unsigned char)size_buffer[1] << 16) |
        ((unsigned char)size_buffer[2] << 8) |
        (unsigned char)size_buffer[3];

    decInfo->secret_fptr = fopen(decInfo->secret_file_output, "wb");

    if (decInfo->secret_fptr == NULL)
    {
        printf("Unable to create output file.\n");
        return failure;
    }

    printf("Secret file opened successfully.\n");
    sleep(1);

    char data[8];
    char decoded_char;

    for (int i = 0; i < decInfo->secret_file_size; i++)
    {
        if (fread(data, 1, 8, decInfo->stego_img) != 8)
            return failure;

        if (decode_1byte_from_lsb(data, &decoded_char) == failure)
            return failure;

        if (fwrite(&decoded_char, 1, 1, decInfo->secret_fptr) != 1)
            return failure;
    }

    printf("Secret file data decoded successfully.\n");
    sleep(1);

    return success;
}

Status decode_1byte_from_lsb(char *data, char *decoded_char)
{
    unsigned char ch = 0;

    for (int i = 0; i < 8; i++)
    {
        ch = (ch << 1) | ((unsigned char)data[i] & 1);
    }

    *decoded_char = (char)ch;

    return success;
}

Status decode_4byte_from_lsb(char *data, char *buffer_32)
{
    for (int i = 0; i < 4; i++)
    {
        unsigned char ch = 0;

        for (int j = 0; j < 8; j++)
        {
            ch = (ch << 1) |
                 ((unsigned char)data[i * 8 + j] & 1);
        }

        buffer_32[i] = (char)ch;
    }

    return success;
}
