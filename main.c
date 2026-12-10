
#include <stdio.h>
#include "encode.h"
#include "decode.h"

int main(int argc, char *argv[])
{
    EncodeInfo encodeInfo;
    DecodeInfo decodeInfo;

    if (argc == 1)
    {
        printf("Error!! \n format : a.out -e <source image> <secret file> <output file> \n output file is not mandatory \n");
        return 0;
    }

    Opr_type opr = check_operation(argv[1]);

    if (opr == encode)
    {
        if (argc < 4 || argc > 5)
        {
            printf("Error!! \n format : a.out -e <source image> <secret file> <output file> \n output file is not mandatory \n");
            return 0;
        }

        if (validate_encode_args(argv, &encodeInfo) == failure)
        {
            printf("Error!! Invalid encode arguments.\n");
            return 1;
        }

        if (do_encoding(argv, &encodeInfo) == failure)
        {
            fprintf(stderr, "Encoding failed. Check the input files and image capacity.\n");
            return 1;
        }

        printf("Encoding completed successfully: %s\n", encodeInfo.output_image_fname);
        return 0;
    }
    else if (opr == decode)
    {
        if (argc < 3 || argc > 4)
        {
            printf("Error!! \n format : a.out -d <stego image> \n");
            return 0;
        }

        if (validate_decode_args(argv, &decodeInfo) == failure)
        {
            printf("Error!! Invalid decode arguments.\n");
            return 1;
        }

        if (do_decoding(argv, &decodeInfo) == failure)
        {
            fprintf(stderr, "Decoding failed. Check the stego image.\n");
            return 1;
        }

        printf("Decoding completed successfully.\n");
        return 0;
    }
    else
    {
        printf("Error!! Invalid operation.\n");
        printf("Usage: a.out -e <source image> <secret file> <output file>\n");
        printf("   or: a.out -d <stego image>\n");
    }

    return 0;
}
