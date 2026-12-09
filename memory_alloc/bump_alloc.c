#include <stdbit.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  uint8_t *start, *end, *curr;
  unsigned char data[64];
} Bump;

void free_bump(unsigned char arr[], Bump bump) {
  bump.curr = bump.start;
  memset(arr, 0, sizeof((char *)arr));
}

void clean_input(char input[]) {
  char *nl = strchr(input, '\n');
  if (nl != NULL) {
    *nl = '\0';
  } else {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
      ;
  }
}
int bump_alloc(Bump bump) {
  size_t len, alloc_len;
  int ch;
  while ((ch = getchar()) != '\n' && ch != EOF)
    ;
  printf("Input: ");
  memset(bump.data, 0, sizeof(bump.data));
  fgets((char *)bump.data, sizeof(bump.data), stdin);
  clean_input((char *)bump.data);
  len = strlen((const char *)bump.data);
  printf("Length: %zu\n", len);
  if (len > 32) {
    printf("data Too Long, must be <=32 byte\n");
    return 1;
  }
  if (len == 0) {
    printf("data too short, must be >=1\n");
    return 1;
  }

  alloc_len = stdc_bit_ceil(len);
  if (bump.curr == bump.end || (size_t)(bump.end - bump.curr) < alloc_len) {
    printf("Memory full\n");
    return 1;
  }
  printf("Length after: %zu\n", alloc_len);
  printf("Booking %zu byte memory\n", alloc_len);
  memcpy(bump.curr, bump.data, alloc_len);
  bump.curr += alloc_len;
  return 0;
}

int main(void) {
  static unsigned char var[4096] = {0};
  Bump bump = {var, var + sizeof(var), var};
  char input;

  while (1) {
    printf("1. Allocation\n");
    printf("2. Free Memory\n");
    printf("3. Exit\n");
    printf("Input: ");

    if (scanf(" %c", &input) != 1) {
      break; // EOF atau gagal baca
    }

    switch (input) {
    case '1':
      bump_alloc(bump);
      break;
    case '2':
      free_bump(var, bump);
      break;
    case '3':
      return 0;
    default:
      printf("Pilihan tidak valid\n");
      break;
    }
  }

  return 0;
}
