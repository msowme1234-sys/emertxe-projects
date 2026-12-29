#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "types.h"

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    if (strstr(argv[2], ".bmp") != NULL)
    {
        decInfo->stego_image_fname = argv[2];
    }
    else
    {
        printf("Usage: ./stego -d <stego.bmp> [output.txt]\n");
        return e_failure;
    }

    if (argv[3] != NULL)
    {
        decInfo->output_fname = argv[3];
    }
    else
    {
        decInfo->output_fname = "decoded.txt";
    }

    return e_success;
}

Status open_decode_files(DecodeInfo *decInfo)
{
    /* Open stego image */
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "rb");

    if (decInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n",
                decInfo->stego_image_fname);
        return e_failure;
    }

    /* Open output file */
    decInfo->fptr_output = fopen(decInfo->output_fname, "wb");

    if (decInfo->fptr_output == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n",
                decInfo->output_fname);
        return e_failure;
    }

    return e_success;
}
Status do_decoding(DecodeInfo *decInfo)
{
    if (open_decode_files(decInfo) == e_failure)
        return e_failure;

    /* Skip BMP header */
    fseek(decInfo->fptr_stego_image, 54, SEEK_SET);

    if (decode_magic_string(decInfo) == e_failure)
        return e_failure;

    if (decode_secret_file_extn(decInfo) == e_failure)
        return e_failure;

    if (decode_secret_file_size(decInfo) == e_failure)
        return e_failure;

    if (decode_secret_file_data(decInfo) == e_failure)
        return e_failure;

    return e_success;
}
Status decode_byte_from_lsb(char *data, char *image_buffer)
{
    *data = 0;

    for (int i = 0; i < 8; i++)
    {
        *data = (*data << 1) | (image_buffer[i] & 1);
    }

    return e_success;
}
Status decode_data_from_image(char *data, int size,
                              FILE *fptr_stego_image)
{
    char image_buffer[8];

    for (int i = 0; i < size; i++)
    {
        fread(image_buffer, 8, 1, fptr_stego_image);

        decode_byte_from_lsb(&data[i], image_buffer);
    }

    return e_success;
}
Status decode_magic_string(DecodeInfo *decInfo)
{
    char magic_string[3];

    decode_data_from_image(magic_string,
                           strlen(MAGIC_STRING),
                           decInfo->fptr_stego_image);

    magic_string[strlen(MAGIC_STRING)] = '\0';

    if (strcmp(magic_string, MAGIC_STRING) == 0)
    {
        return e_success;
    }

    return e_failure;
}
Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    decode_data_from_image(decInfo->extn_secret_file,
                           4,
                           decInfo->fptr_stego_image);

    return e_success;
}
Status decode_size_from_lsb(long *size, char *image_buffer)
{
    *size = 0;

    for (int i = 0; i < 32; i++)
    {
        *size = (*size << 1) | (image_buffer[i] & 1);
    }

    return e_success;
}
Status decode_secret_file_size(DecodeInfo *decInfo)
{
    char image_buffer[32];

    fread(image_buffer, 32, 1, decInfo->fptr_stego_image);

    decode_size_from_lsb(&decInfo->size_secret_file, image_buffer);

    return e_success;
}
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char ch;

    for (int i = 0; i < decInfo->size_secret_file; i++)
    {
        decode_data_from_image(&ch,
                               1,
                               decInfo->fptr_stego_image);

        fwrite(&ch, 1, 1, decInfo->fptr_output);
    }

    return e_success;
}