#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

long get_file_size(FILE *);
int validate_elf(unsigned char *, int);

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
  long len = 0;
  if ((len = get_file_size(file)) == -1L) {
    fclose(file);
    return EXIT_FAILURE;
  }

  if (len < 52) {
    fprintf(stderr, "The file is not big enough to have a full ELF header.\n");
    fclose(file);
    return EXIT_FAILURE;
  }

  fclose(file);
  return EXIT_SUCCESS;
}

long get_file_size(FILE *file) {
  long len = 0;
  if (fseek(file, 0L, SEEK_END)) {
    perror("fseek");
    return -1;
  }
  if ((len = ftell(file)) == -1L) {
    perror("ftell");
    return -1;
  }
  if (fseek(file, 0L, SEEK_SET)) {
    perror("fseek");
    return -1;
  }

  return len;
}

int validate_elf(unsigned char *header, int head_size) {
  size_t field_sizes[] = {4, 1, 1, 1, 1, 1, 7, 2, 2, 4,
                          4, 4, 4, 4, 2, 2, 2, 2, 2, 2};

  return 1;
}
