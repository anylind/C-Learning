#include "field_parser.h"

int ve_type(const unsigned char *header) {

  uint8_t fve_type[2];
  fve_type[0x00] = header[0x10];
  fve_type[0x01] = header[0x11];
  if (header[0x05] == 0x02) {
    fve_type[0x00] = header[0x11];
    fve_type[0x01] = header[0x10];
  }
  printf("%04x\n", *(uint16_t *)fve_type);
  return 1;
}
