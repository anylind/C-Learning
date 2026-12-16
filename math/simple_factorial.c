#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int get_num_f_str(char *, size_t length);
int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "Usage: simple_fatorial 'number'\n");
    return EXIT_FAILURE;
  }
  return 0;
}

int get_num_f_str(char *str, size_t length) {
  int place_value = 1, result = 0;
  for (int i = length - 1; i >= 0; --i) {
    if (str[i] < 0x30 || str[i] > 0x39) {
      return 0;
    }

    result += (str[i] - 0x30) * place_value;
    place_value *= 10;
  }
  return result;
}
