#include "read_header.h"
#include <stdlib.h>

unsigned char *read_header(FILE *file) {
  unsigned char *header = calloc(52, sizeof(*header));
  if (!header) {
    perror("calloc");
    return NULL;
  }
  if (fread(header, sizeof(*header), 52, file) != 52) {
    if (ferror(file)) {
      perror("fread");
      return NULL;
    }
    if (feof(file)) {
      fprintf(stderr, "This is not an ELF file\n");
      return NULL;
    }
  }
  switch (header[4]) {
  case 0x01:
    return header;
  case 0x02:
    unsigned char *tmp = realloc(header, 64);
    if (!tmp) {
      perror("realloc");
      free(header);
      return NULL;
    }
    header = tmp;
    break;
  default:
    fprintf(stderr, "This is not an ELF file\n");
    return NULL;
  }
  if (fread(header + 52, sizeof(*header), 12, file) != 12) {
    if (ferror(file)) {
      perror("fread");
      return NULL;
    }
    if (feof(file)) {
      fprintf(stderr, "This is not an ELF file\n");
      return NULL;
    }
  }

  return header;
}
