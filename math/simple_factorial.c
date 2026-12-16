#include <stdio.h>
#include <stdlib.h>

int get_num_f_str(char *, size_t length);
int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "Usage: simple_fatorial 'number'\n");
    return EXIT_FAILURE;
  }
  return 0;
}
