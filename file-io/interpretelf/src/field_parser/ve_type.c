#include "field_parser.h"

int ve_type(const unsigned char *header) {

  uint8_t fve_type[2];
  fve_type[0x00] = header[0x11];
  fve_type[0x01] = header[0x10];
  if (header[0x05] == 0x02) {
    fve_type[0x00] = header[0x10];
    fve_type[0x01] = header[0x11];
  }
  uint8_t e_type_values[9][2] = {{0x00, 0x00}, {0x00, 0x01}, {0x00, 0x02},
                                 {0x00, 0x03}, {0x00, 0x04}, {0xfe, 0x00},
                                 {0xfe, 0xff}, {0xff, 0x00}, {0xff, 0xff}};

  for (int i = 0; i < 9; ++i) {
    if (fve_type[0x00] == e_type_values[i][0x00])
      if (fve_type[0x01] == e_type_values[i][0x01])
        return 1;
  }

  fprintf(stderr, "Thsi is not a ELF file\n");
  return 0;
}
