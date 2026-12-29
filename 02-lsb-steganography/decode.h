#ifndef DECODE_H
#define DECODE_H

#include "types.h"

#define MAGIC_STRING "#*"

typedef struct _DecodeInfo
{
    char *stego_image_fname;
    FILE *fptr_stego_image;

    char *output_fname;
    FILE *fptr_output;

    char extn_secret_file[4];
    long size_secret_file;

} DecodeInfo;
/* Perform decoding */
Status do_decoding(DecodeInfo *decInfo);

/* Open files */
Status open_decode_files(DecodeInfo *decInfo);

/* Read and validate decode arguments */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Decode magic string */
Status decode_magic_string(DecodeInfo *decInfo);

/* Decode secret file extension */
Status decode_secret_file_extn(DecodeInfo *decInfo);

/* Decode secret file size */
Status decode_secret_file_size(DecodeInfo *decInfo);

/* Decode secret file data */
Status decode_secret_file_data(DecodeInfo *decInfo);

/* Decode data from image */
Status decode_data_from_image(char *data, int size, FILE *fptr_stego_image);

/* Decode a byte from LSB */
Status decode_byte_from_lsb(char *data, char *image_buffer);

/* Decode size from LSB */
Status decode_size_from_lsb(long *size, char *image_buffer);

#endif