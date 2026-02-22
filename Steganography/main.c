#include "decode.h"
#include "encode.h"
#include "types.h"
#include <stdio.h>
#include <string.h>

int main(int argc, char *argv[]) {
  int choice;
  EncodeInfo E1;
  DecodeInfo D1;
  if (argc >= 3) {
    // check option provided
    choice = check_operation_type(argv);
    if (choice == e_encode) {
      printf("INFO: Encoding is selected\n");
      if (argc == 4 || argc == 5) {
        // validate arguments in the command
        if (read_and_validate_encode_args(argv, &E1) == e_success) {
          printf("INFO: Read and validate for encode is success\n");
          if (do_encoding(&E1) == e_success) {
            printf("INFO: Encoding is completed successfully\n");
          } else {
            printf("INFO: Failed to encode\n");
            return 0;
          }
        } else {
          printf("INFO: Failed to read and validate encode args");
          return 0;
        }
      } else {
        printf("INFO: For Encoding use the following command syntax-> ./a.out "
               "-e beautiful.bmp secret.txt stego.bmp\n");
      }
    } else if (choice == e_decode) {
      printf("INFO: Decoding is selected\n");
      if (argc == 3 || argc == 4) {
        if (read_and_validate_decode_args(argv, &D1) == e_success) {
          printf("INFO: Read and validate is for decode success\n");
          if (do_decoding(&D1) == e_success) {
            printf("INFO: Decoding is completed successfully\n");
          } else {
            printf("INFO: Failed to decode\n");
            return 0;
          }
        } else {
          printf("INFO: Failed to read and validate decode args");
          return 0;
        }
      } else {
        printf("For Decoding : ./a.out -e stego.bmp output.txt\n");
      }
    } else if (choice == e_unsupported) {
      printf("INFO: Invalid option\nUsage:\n");
      printf("For Encoding : ./a.out -e beautiful.bmp secret.txt stego.bmp\n");
      printf("For Decoding : ./a.out -e stego.bmp output.txt\n");
    }
  } else {
    printf("Please follow the below format:\n");
    printf("For Encoding : ./a.out -e beautiful.bmp secret.txt stego.bmp\n");
    printf("For Decoding : ./a.out -e stego.bmp output.txt\n");
  }
  return 0;
}

OperationType check_operation_type(char *argv[]) {
  if (strcmp(argv[1], "-e") == 0) {
    return e_encode;
  } else if (strcmp(argv[1], "-d") == 0) {
    return e_decode;
  } else {
    return e_unsupported;
  }
}
