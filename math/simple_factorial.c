#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int get_num_f_str(char *, size_t length);
int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "Usage: simple_fatorial 'number'\n");
    return EXIT_FAILURE;
  }
  int num = -1;
  if ((num = get_num_f_str(argv[1], strlen(argv[1]))) == -1) {
    fprintf(stderr, "Usage: simple_fatorial 'number'\n");
    return EXIT_FAILURE;
  }
  if (num > 20) {
    fprintf(stderr, "Error: factorial overflow - Only expect number <= 20\n");
    return EXIT_FAILURE;
  }
  unsigned long result = (unsigned long)num;

  for (int i = result - 1; i > 1; --i) {
    result *= i;
  }

  printf("The result: %lu\n", result);

  return 0;
}

int get_num_f_str(char *str, size_t length) {
  int place_value = 1, result = 0;
  for (int i = length - 1; i >= 0; --i) {
    if (str[i] < 0x30 || str[i] > 0x39) {
      return -1;
    }

    result += (str[i] - 0x30) * place_value;
    place_value *= 10;
  }
  return result;
}
