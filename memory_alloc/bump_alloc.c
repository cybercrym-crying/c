#include <stdbit.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
int main() {
  static unsigned char var[4096];
  uint8_t *end = var + 4096, *curr = var;
  unsigned char data[64];
  size_t len, alloc_len;
  while (memset(data, 0, sizeof(data)),
         fgets((char *)data, sizeof(data), stdin) != NULL) {
    char *nl = strchr((char *)data, '\n');
    if (nl != NULL) {
      *nl = '\0';
    } else {
      int ch;
      while ((ch = getchar()) != '\n' && ch != EOF)
        ;
    }
    len = strlen((const char *)data);
    printf("Length: %zu\n", len);
    if (len > 32) {
      printf("Data To Longg, must be <=32 byte\n");
      continue;
    }
    if (len == 0) {
      printf("Data to short, must be >=1\n");
      continue;
    }

    alloc_len = stdc_bit_ceil(len);
    if (curr == end || (size_t)(end - curr) < alloc_len) {
      printf("Memory full\n");
      return 1;
    }
    printf("Length after: %zu\n", alloc_len);
    printf("Booking %zu byte memory\n", alloc_len);
    memcpy(curr, data, alloc_len);
    curr += alloc_len;
  }
  return 0;
}
