#include <stdio.h>
#include <string.h>

#include "common.h"
#include "decode.h"
#include "types.h"

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo) {
  // read and capture the file names into structure
  if (strstr(argv[2], ".bmp") != NULL) {
    decInfo->src_image_fname = argv[2];
  } else {
    return e_failure;
  }
  if (argv[3] == NULL) {
    decInfo->secret_fname = "default_secret.txt";
  } else {
    decInfo->secret_fname = argv[3];
  }
  return e_success;
}

Status open_decode_files(DecodeInfo *decInfo) {
  decInfo->fptr_src_image = fopen(decInfo->src_image_fname, "r");
  if (decInfo->fptr_src_image == NULL) {
    // perror("Error opening file: ");
    fprintf(stderr, "ERROR: Unable to open file %s\n",
            decInfo->src_image_fname);
    return e_failure;
  }
  // we didnt open the secret file
  decInfo->fptr_secret = fopen(decInfo->secret_fname, "w");
  if (decInfo->fptr_secret == NULL) {
    fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->secret_fname);
    return e_failure;
  }

  return e_success;
}

char decode_lsb_to_byte(char *image_buffer) {
  unsigned char decoded_byte = 0x00;
  for (int i = 0; i < 8; i++) {
    decoded_byte = decoded_byte | ((image_buffer[i] & 1) << i);
  }
  return decoded_byte;
}

Status decode_image_to_data(char *data, int size, FILE *fptr_src_image) {
  char image_buffer[8];
  for (int i = 0; i < size; i++) {
    fread(image_buffer, 8, 1,
          fptr_src_image); // passing 8 bytes of data to image_buffer_data.
                           // This 8 bytes will contain bits that form 1
                           // character of the secret file content
    data[i] = decode_lsb_to_byte(image_buffer);
  }
  data[size] = '\0';
  return e_success;
}

Status decode_magic_string(char *magic_string, DecodeInfo *decInfo) {
  fseek(decInfo->fptr_src_image, 54, SEEK_SET);
  int len = strlen(magic_string);
  char decoded_data[len + 1];
  decode_image_to_data(decoded_data, len, decInfo->fptr_src_image);
  printf("Decoded Magic String: %s\n", decoded_data);
  if (strcmp(decoded_data, magic_string) == 0) {
    return e_success;
  } else {
    return e_failure;
  }
}
int decode_lsb_to_size(DecodeInfo *decInfo) {
  char image_buffer[32];
  fread(image_buffer, 32, 1, decInfo->fptr_src_image);
  int size = 0;
  for (int i = 0; i < 32; i++) {
    size = size | ((image_buffer[i] & 1) << i);
  }
  return size;
}
Status decode_secret_file_extn_size(DecodeInfo *decInfo) {
  // char str[32];
  // fread(str, 32, 1, decInfo->fptr_src_image);
  decInfo->secret_ext_size = decode_lsb_to_size(decInfo);
  printf("DEBUG: Decoded extension size: %u\n", decInfo->secret_ext_size);

  return e_success;
}
Status decode_secret_file_extn(DecodeInfo *decInfo) {
  int len = decInfo->secret_ext_size;

  decode_image_to_data(decInfo->secret_extn, len, decInfo->fptr_src_image);

  decInfo->secret_extn[len] = '\0';

  printf("Decoded secret extension: %s\n", decInfo->secret_extn);
  return e_success;
}

Status decode_secret_file_size(DecodeInfo *decInfo) {

  decInfo->secret_file_size = decode_lsb_to_size(decInfo);
  printf("DEBUG: Decoded secret file size: %u\n", decInfo->secret_file_size);

  return e_success;
}
Status decode_secret_file_data(DecodeInfo *decInfo) {
  char image_buffer[8];
  char data_byte;
  int size = decInfo->secret_file_size;

  for (int i = 0; i < size; i++) {
    // 1. Read 8 bytes from the encoded image
    fread(image_buffer, 8, 1, decInfo->fptr_src_image);

    // 2. Decode the LSBs using your existing helper function
    data_byte = decode_lsb_to_byte(image_buffer);
    if (data_byte == '\0') {
      break; // Stop decoding immediately if we hit null
    }
    fputc(data_byte, decInfo->fptr_secret);
  }

  return e_success;
}
Status do_decoding(DecodeInfo *decInfo) {
  if (open_decode_files(decInfo) == e_success) {
    printf("Decode files are opened successfully\n");
    if (decode_magic_string(MAGIC_STRING, decInfo) == e_success) {
      printf("The magic string is decoded successfully\n");
      if (decode_secret_file_extn_size(decInfo) == e_success) {
        printf(
            "The secret files extension size has been decoded successfully\n");
        if (decode_secret_file_extn(decInfo) == e_success) {
          printf("The secret file extension has been decoded successfully\n");

          // CHECK THE STRUCT MEMBER
          if (strcmp(decInfo->secret_extn, ".txt") == 0) {
            printf("Extension matches .txt\n");
            if (decode_secret_file_size(decInfo) == e_success) {
              printf("The secret file size has been decoded successfully\n");
              if (decode_secret_file_data(decInfo) == e_success) {
                printf("The secret file data has been decoded and written to "
                       "the output file successfully\n");
              } else {
                printf("Failed to decode secret file data\n");
              }
            } else {
              printf("Failed to decode secret file size\n");
            }
          } else {
            printf("Secret file must be a text file. Found: %s\n",
                   decInfo->secret_extn);
            return e_failure;
          }
        }

      } else {
        printf("Failed to decode secret file extension size\n");
      }
    } else {
      printf("The bmp file is not encoded, failed to decode magic string\n");
    }
  } else {
    printf("Failed to open decode files(open_decode_files function)\n");
    return e_failure;
  }
  return e_success;
}
