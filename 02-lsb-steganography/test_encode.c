#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"

OperationType check_operation_type(char *argv[]);
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo);
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

int main(int argc, char *argv[])
{
    if (argc < 4)
    {
        printf("Usage: ./a.out -e <image.bmp> <secret.txt> [output.bmp]\n");
        printf("Usage: ./a.out -d <stego.bmp> [output.txt]\n");
        return 1;
    }

    if (check_operation_type(argv) == e_encode)
    {
        printf("Selected encoding\n");

        EncodeInfo encInfo;

        if (read_and_validate_encode_args(argv, &encInfo) == e_success)
        {
            printf("read_and_validate_encode_args is a success\n");

            if (do_encoding(&encInfo) == e_success)
            {
                printf("Encoding successful\n");
            }
            else
            {
                printf("Encoding failed\n");
                return -1;
            }
        }
        else
        {
            printf("read_and_validate_encode_args is a failure\n");
            return -1;
        }
    }
    else if (check_operation_type(argv) == e_decode)
    {
        printf("Selected decoding\n");

        DecodeInfo decInfo;

        if (read_and_validate_decode_args(argv, &decInfo) == e_success)
        {
            printf("read_and_validate_decode_args is a success\n");

            if (do_decoding(&decInfo) == e_success)
            {
                printf("Decoding successful\n");
            }
            else
            {
                printf("Decoding failed\n");
                return -1;
            }
        }
        else
        {
            printf("read_and_validate_decode_args is a failure\n");
            return -1;
        }
    }
    else
    {
        printf("Unsupported operation\n");
        return -1;
    }

    return 0;
}
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    if (strstr(argv[2], ".bmp") != NULL)
    {
        encInfo->src_image_fname = argv[2];
    }
    else
    {
        printf("Usage: ./a.out -e <image.bmp> <secret.txt> <output.bmp>\n");
        return e_failure;
    }

    encInfo->secret_fname = argv[3];

    char *extn = strstr(encInfo->secret_fname, ".");

    if (extn != NULL)
    {
        strcpy(encInfo->extn_secret_file, extn);
    }

    if (argv[4] != NULL)
    {
        encInfo->stego_image_fname = argv[4];
    }
    else
    {
        encInfo->stego_image_fname = "stego.bmp";
    }

    return e_success;
}
OperationType check_operation_type(char *argv[])
{
    if (strcmp(argv[1], "-e") == 0)
    {
        return e_encode;
    }
    else if (strcmp(argv[1], "-d") == 0)
    {
        return e_decode;
    }
    else
    {
        return e_unsupported;
    }
}

