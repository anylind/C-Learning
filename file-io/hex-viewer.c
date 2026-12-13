#include <stdio.h>
#include <stdlib.h>

void char_representation(unsigned char *, size_t);

int main(int argc, char *argv[]) {
  if (argc != 2) {
    printf("Usage: hex-viewer 'filename'.\n");
    return 1;
  }

  FILE *file = fopen(argv[1], "rb");
  if (file == NULL) {
    perror("fopen");
    return 1;
  }

  unsigned char c, chars[16];

  if (fseek(file, 0L, SEEK_END)) {
    perror("hex-viewer: fseek");
    fclose(file);
    return EXIT_FAILURE;
  }

  long file_size, offset = 0;
  size_t i = 0;
  if ((file_size = ftell(file)) == -1L) {
    perror("hex-viewer: ftell");
    fclose(file);
    return EXIT_FAILURE;
  }
  if (file_size == 0) {
    fclose(file);
    return EXIT_SUCCESS;
  }
  if (fseek(file, 0L, SEEK_SET) != 0) {
    perror("hex-viewer: fseek");
    fclose(file);
    return EXIT_FAILURE;
  }

  int last_len = (int)(file_size % 16);

  printf("%08lx  ", 0UL);
  while (fread(&c, sizeof c, 1, file) == 1) {
    offset++;
    printf("%02x ", (unsigned int)c);
    chars[i] = c;
    ++i;

    if (offset % 16 == 0) {

      printf("|");
      char_representation(chars, i);
      printf("|");
      i = 0;
      printf("\n%08lx  ", (unsigned long)offset);
    }
  }
  if (ferror(file)) {
    perror("hex-viewer: fread");
    fclose(file);
    return EXIT_FAILURE;
  }
  if (i) {
    for (int pad = i; pad < (16 - last_len); ++pad)
      printf("   ");
    printf("|");
    char_representation(chars, i);
    printf("|");

    printf("\n%08lx\n", (unsigned long)offset);
  } else {
    printf("\n");
  }
  fclose(file);
  return 0;
}

void char_representation(unsigned char *chars, size_t len) {
  for (size_t i = 0; i < len; ++i) {
    if (chars[i] >= 32 && chars[i] <= 126)
      putchar(chars[i]);
    else
      putchar('.');
  }
}
