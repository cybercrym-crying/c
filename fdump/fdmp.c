#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
int main(int argc, char *argv[]) {
  if (argc <= 1 || argc >= 3) {
    printf("./memd file_input");
    return 1;
  }
  FILE *fptr;
  uint8_t binary;
  size_t read;
  fptr = fopen(argv[1], "rb");
  if (fptr != NULL) {
    while ((read = fread(&binary, sizeof(uint8_t), 1, fptr)) > 0) {
      printf("%x", binary);
    }
    while ((read = fread(&binary, sizeof(uint8_t), 1, fptr)) > 0) {
      printf("%c", (char)binary);
    }
  } else {
    printf("File not found");
  }

  return 0;
}
