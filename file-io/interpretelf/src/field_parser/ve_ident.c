#include <stdio.h>

int ve_ident(const unsigned char *header) {
  unsigned char ei_mag[] = {0x7f, 0x45, 0x4c, 0x46};
  for (size_t i = 0x00; i < 0x04; ++i) {
    if (header[i] != ei_mag[i]) {
      fprintf(stderr, "This is not an ELF file.\n");
      return 0;
    }
  }
  int bit = header[0x04];
  if (header[0x05] != 0x01 && header[0x05] != 0x02) {
    fprintf(stderr, "This is not an ELF file.\n");
    return 0;
  }
  if (header[0x07] > 0x12) {
    fprintf(stderr, "This is not an ELF file.\n");
    return 0;
  }
  return bit;
}
