#ifndef DECODE_H
#define DECODE_H

#include "types.h" // Contains user defined types
#include <stdio.h>

#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)
#define MAX_FILE_SUFFIX 4

typedef struct {
  /* Source file info*/
  char *src_image_fname;
  FILE *fptr_src_image;
  char image_buffer_data[MAX_IMAGE_BUF_SIZE];

  // Secret file output info
  char *secret_fname;
  FILE *fptr_secret;
  char secret_extn[10];
  uint secret_ext_size;
  uint secret_file_size;
} DecodeInfo;

/* Read and validate Decode args from argv */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);
Status do_decoding(DecodeInfo *decInfo);
Status open_decode_files(DecodeInfo *decInfo);
Status decode_magic_string(char *magic_string, DecodeInfo *decInfo);
char decode_lsb_to_byte(char *image_buffer);
Status decode_image_to_data(char *data, int size, FILE *fptr_src_image);
Status decode_secret_file_extn_size(DecodeInfo *decInfo);
Status decode_secret_file_extn(DecodeInfo *decInfo);
Status decode_secret_file_size(DecodeInfo *decInfo);
Status decode_secret_file_data(DecodeInfo *decInfo);
int decode_lsb_to_size(DecodeInfo *decInfo);

#endif