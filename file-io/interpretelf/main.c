#include "field_parser.h"
#include "field_print.h"
#include "read_header.h"
#include <stdlib.h>

int main(int argc, char **argv) {
  if (argc != 2) {
    fprintf(stderr, "elf-header-inspector: Usage: ./elf-header-inspector "
                    "'binary-file-name'\n");
    return EXIT_FAILURE;
  }
  FILE *file = fopen(argv[1], "rb");
  if (!file) {
    perror("fopen");
    return EXIT_FAILURE;
  }

  unsigned char *header = read_header(file);
  if (!header) {
    fclose(file);
    return EXIT_FAILURE;
  }

  if (!field_parser(header)) {
    fclose(file);
    free(header);
    return EXIT_FAILURE;
  }

  field_print(header);

  fclose(file);
  free(header);
  return EXIT_SUCCESS;
}
