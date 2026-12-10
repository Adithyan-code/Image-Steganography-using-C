#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "common.h"

unsigned int get_image_size_for_bmp(FILE *fptr_image)
{
    unsigned int width, height;

    if (fseek(fptr_image, 18, SEEK_SET) != 0)
        return 0;

    if (fread(&width, sizeof(width), 1, fptr_image) != 1)
        return 0;

    if (fread(&height, sizeof(height), 1, fptr_image) != 1)
        return 0;

    rewind(fptr_image);

    return width * height * 3;
}

Opr_type check_operation(char *option)
{
    if (strcmp(option, "-e") == 0)
        return encode;
    else if (strcmp(option, "-d") == 0)
        return decode;
    else
        return unsupported;
}

Status validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    char *ext;

    ext = strrchr(argv[2], '.');

    if (ext == NULL || strcmp(ext, ".bmp") != 0)
        return failure;

    encInfo->src_image_fname = argv[2];

    ext = strrchr(argv[3], '.');

    if (ext == NULL ||
        (strcmp(ext, ".txt") != 0 &&
         strcmp(ext, ".c") != 0 &&
         strcmp(ext, ".cpp") != 0 &&
         strcmp(ext, ".sh") != 0))
    {
        return failure;
    }

    strcpy(encInfo->secret_extn, ext);
    encInfo->secret_fname = argv[3];
    encInfo->secret_extn_size = strlen(ext);

    if (argv[4] != NULL)
        encInfo->output_image_fname = argv[4];
    else
        encInfo->output_image_fname = "stego.bmp";


    return success;
}

Status do_encoding(char *argv[], EncodeInfo *encInfo)
{
    printf("Encoding started!!!\n");
    if (validate_encode_args(argv, encInfo) == failure)
        return failure;

    if (open_files(encInfo) == failure)
        return failure;

    encInfo->secret_file_size = get_file_size(encInfo->secret_fptr);

    if (check_capacity(encInfo) == failure)
        return failure;

    if (copy_bmp_header(encInfo) == failure)
        return failure;

    if (encode_magic_string(MAGIC_STRING, encInfo) == failure)
        return failure;

    if (encode_secret_file_extn(encInfo) == failure)
        return failure;

    if (encode_secret_file_data(encInfo) == failure)
        return failure;

    if (copy_remaining_img_data(encInfo) == failure)
        return failure;

    return success;
}

Status open_files(EncodeInfo *encInfo)
{
    encInfo->src_image_fptr = fopen(encInfo->src_image_fname, "rb");

    if (encInfo->src_image_fptr == NULL)
    {
        perror("Source image");
        return failure;
    }

    encInfo->secret_fptr = fopen(encInfo->secret_fname, "rb");

    if (encInfo->secret_fptr == NULL)
    {
        perror("Secret file");
        fclose(encInfo->src_image_fptr);
        encInfo->src_image_fptr = NULL;
        return failure;
    }

    encInfo->output_image_fptr = fopen(encInfo->output_image_fname, "wb");

    if (encInfo->output_image_fptr == NULL)
    {
        perror("Output image");
        fclose(encInfo->src_image_fptr);
        fclose(encInfo->secret_fptr);
        encInfo->src_image_fptr = NULL;
        encInfo->secret_fptr = NULL;
        return failure;
    }

    return success;
}

Status check_capacity(EncodeInfo *encInfo)
{
    unsigned int image_capacity;
    unsigned long int required_image_bytes;

    image_capacity = get_image_size_for_bmp(encInfo->src_image_fptr);

    sleep(1.5);
    printf("Image capacity = %d\n", image_capacity);

    if (image_capacity == 0)
        return failure;

    required_image_bytes =
        (strlen(MAGIC_STRING) +
         sizeof(int) +
         encInfo->secret_extn_size +
         sizeof(int) +
         encInfo->secret_file_size) *
        8;

    sleep(1.5);
    printf("Secret file size = %ld\n", required_image_bytes);

    if (image_capacity < required_image_bytes)
        return failure;

    sleep(1.5);
    printf("Data to be encoded has less size than image capacity!!!\n");
    return success;
}

unsigned int get_file_size(FILE *fptr)
{
    long int  count_file;

    if (fseek(fptr, 0, SEEK_END) != 0)
        return 0;

    count_file = ftell(fptr);

    if (count_file < 0)
        return 0;

    rewind(fptr);

    return (unsigned int)count_file;
}

Status copy_bmp_header(EncodeInfo *encInfo)
{
    char head[54];

    rewind(encInfo->src_image_fptr);

    if (fread(head, 1, 54, encInfo->src_image_fptr) != 54)
        return failure;

    if (fwrite(head, 1, 54, encInfo->output_image_fptr) != 54)
        return failure;

    sleep(1.5);
    printf("Header copied to output file!!!\n");
    return success;
}

Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    for (int i = 0; magic_string[i] != '\0'; i++)
    {
        char buffer[8];

        if (fread(buffer, 1, 8, encInfo->src_image_fptr) != 8)
            return failure;

        if (encode_1byte_to_lsb(magic_string[i], buffer) == failure)
            return failure;

        if (fwrite(buffer, 1, 8, encInfo->output_image_fptr) != 8)
            return failure;
    }

    sleep(1.5);
    printf("Magic string encoded successfully!!!\n");
    return success;
}

Status encode_secret_file_extn(EncodeInfo *encInfo)
{
    char buffer_32[32];

    if (fread(buffer_32, 1, 32, encInfo->src_image_fptr) != 32)
        return failure;

    if (encode_4byte_to_lsb(encInfo->secret_extn_size, buffer_32) == failure)
        return failure;

    if (fwrite(buffer_32, 1, 32, encInfo->output_image_fptr) != 32)
        return failure;

    for (int i = 0; encInfo->secret_extn[i] != '\0'; i++)
    {
        char buffer_8[8];

        if (fread(buffer_8, 1, 8, encInfo->src_image_fptr) != 8)
            return failure;

        if (encode_1byte_to_lsb(encInfo->secret_extn[i], buffer_8) == failure)
            return failure;

        if (fwrite(buffer_8, 1, 8, encInfo->output_image_fptr) != 8)
            return failure;
    }

    sleep(1.5);
    printf("Secret file extension encoded successfully!!!!\n");
    return success;
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char buffer_32[32];
    char buffer_8[8];

    if (fread(buffer_32, 1, 32, encInfo->src_image_fptr) != 32)
        return failure;

    if (encode_4byte_to_lsb((int)encInfo->secret_file_size, buffer_32) == failure)
        return failure;

    if (fwrite(buffer_32, 1, 32, encInfo->output_image_fptr) != 32)
        return failure;

    rewind(encInfo->secret_fptr);

    for (unsigned long int i = 0; i < encInfo->secret_file_size; i++)
    {
        char ch;

        if (fread(&ch, 1, 1, encInfo->secret_fptr) != 1)
            return failure;

        if (fread(buffer_8, 1, 8, encInfo->src_image_fptr) != 8)
            return failure;

        if (encode_1byte_to_lsb(ch, buffer_8) == failure)
            return failure;

        if (fwrite(buffer_8, 1, 8, encInfo->output_image_fptr) != 8)
            return failure;
    }

    sleep(1.5);
    printf("Secret file data encoded successfully!!!\n");
    return success;
}

Status encode_1byte_to_lsb(char data, char *buffer_8)
{
    unsigned char value = (unsigned char)data;

    for (int j = 0; j < 8; j++)
    {
        int bit = (value >> (7 - j)) & 1;
        buffer_8[j] = (buffer_8[j] & 0xFE) | bit;
    }

    return success;
}

Status encode_4byte_to_lsb(int data, char *buffer_32)
{
    unsigned int value = (unsigned int)data;

    for (int j = 0; j < 32; j++)
    {
        int bit = (value >> (31 - j)) & 1;
        buffer_32[j] = (buffer_32[j] & 0xFE) | bit;
    }

    return success;
}

Status copy_remaining_img_data(EncodeInfo *encInfo)
{
    int ch;

    while ((ch = getc(encInfo->src_image_fptr)) != EOF)
    {
        if (putc(ch, encInfo->output_image_fptr) == EOF)
        {
            return failure;
        }
    }

    if (ferror(encInfo->src_image_fptr))
        return failure;

    sleep(1.5);
    printf("remaining data codied to image successfully!!!!\n");
    return success;
}
