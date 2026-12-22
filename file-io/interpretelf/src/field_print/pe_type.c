#include "field_print.h"

void pe_type(const unsigned char *header) {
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

  uint8_t value = 0;
  for (int i = 0; i < 9; ++i) {
    if (fve_type[0x00] == e_type_values[i][0x00])
      if (fve_type[0x01] == e_type_values[i][0x01])
        value = i;
  }

  printf("Type:                              ");
  switch (value) {
  case 0:
    printf("Unknown\n");
    break;
  case 1:
    printf("Relocatable file\n");
    break;
  case 2:
    printf("Executable file\n");
    break;
  case 3:
    printf("DYN (Position-Independent Executable file)\n");
    break;
  case 4:
    printf("Core file\n");
    break;
  case 5:
  case 6:
    printf("Operating system specific\n");
    break;
  case 7:
  case 8:
    printf("Processor specific.\n");
  }
}
