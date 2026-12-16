#include <stdio.h>
#include <stdlib.h>

long get_file_size(FILE *);
unsigned char *store_header_elf64(FILE *);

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

  if (len < 64) {
    fprintf(stderr,
            "The file is not big enough to have a full ELF64 Header.\n");
    fclose(file);
    return EXIT_FAILURE;
  }

  unsigned char *header = NULL;
  if (!(header = store_header_elf64(file))) {
    fclose(file);
    return EXIT_FAILURE;
  }
  free(header);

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

unsigned char *store_header_elf64(FILE *file) {
  unsigned char *header = calloc(64, sizeof(*header));
  if (!header) {
    perror("calloc");
    return NULL;
  }
  size_t byte_size = sizeof(*header);
  size_t field_sizes[14] = {16, 2, 2, 4, 8, 8, 8, 4, 2, 2, 2, 2, 2, 2};
  int idx = 0;
  for (size_t i = 0; i < 14; ++i) {
    if (fread(header + idx, byte_size, field_sizes[i], file) !=
        field_sizes[i]) {
      if (ferror(file)) {
        free(header);
        perror("fread");
        return NULL;
      }

      if (feof(file)) {
        free(header);
        fprintf(stderr, "Unexpected EOF while reading ELF64 header\n");
        return NULL;
      }
      perror("fread");
      free(header);
      return NULL;
    }
    idx += field_sizes[i];
  }

  return header;
}
