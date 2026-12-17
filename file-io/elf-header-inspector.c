#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

long get_file_size(FILE *);
unsigned char *get_header(FILE *);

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
    fprintf(stderr, "The file is not big enough to have a full ELF Header.\n");
    fclose(file);
    return EXIT_FAILURE;
  }

  unsigned char *header = NULL;
  header = get_header(file);

  free(header);

  fclose(file);
  return EXIT_SUCCESS;
}

unsigned char *get_header(FILE *file) {
  unsigned char *header = calloc(52, sizeof(*header));
  if (!header) {
    perror("calloc");
    return NULL;
  }
  if (fread(header, 16, 1, file) != 16) {
    if (ferror(file)) {
      perror("fread");
      free(header);
      return 0;
    }
    if (feof(file)) {
      fprintf(stderr, "Unexpected EOF while reading header\n");
      free(header);
      return 0;
    }
  }
  unsigned char elf[] = {0x7f, 0x45, 0x4c, 0x46};
  for (int i = 0; i < 4; ++i) {
    if (header[i] != elf[i]) {
      fprintf(stderr, "This not an ELF file.\n");
      free(header);
      return NULL;
    }
  }
  size_t head_size = 52;
  size_t field_sizes[] = {2, 2, 4, 4, 4, 4, 4, 2, 2, 2, 2, 2, 2};
  if (header[4] == 0x02) {
    unsigned char *new = realloc(header, 64);
    if (!new) {
      perror("realloc");
      free(header);
      return NULL;
    }
    header = new;
    field_sizes[3] += 4;
    field_sizes[4] += 4;
    field_sizes[5] += 4;
    head_size = 64;
  } else if (header[4] != 0x01) {
    free(header);
    return NULL;
  }

  size_t byte_size = sizeof(*header);
  size_t idx = 16;
  for (size_t i = 0; i < 13; ++i) {
    if (fread(header + idx, byte_size, field_sizes[i], file) !=
        field_sizes[i]) {
      if (ferror(file)) {
        free(header);
        perror("fread");
        return NULL;
      }

      if (feof(file)) {
        free(header);
        fprintf(stderr, "Unexpected EOF while reading ELF header\n");
        return NULL;
      }
      perror("fread");
      free(header);
      return NULL;
    }
    idx += field_sizes[i];
  }

  for (size_t i = 0; i < head_size; ++i) {
    if (i % 16 == 0)
      printf("\n");
    printf("%02x ", header[i]);
  }
  printf("\n");
  return header;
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
