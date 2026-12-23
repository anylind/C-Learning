#include "field_print.h"

void pe_type(const unsigned char *header) {
  uint64_t decode_type;
  make_sure_endianess(header, 2, 0x10, &decode_type);

  if (!make_sure_endianess(header, 2, 0x10, &decode_type))
    return;
  uint16_t type = (uint16_t)decode_type;
  printf("  Type:                              ");
  if (type < 0x0005) {
    switch (type) {
    case 0x0000:
      printf("Unknown\n");
      break;
    case 0x0001:
      printf("Relocatable file\n");
      break;
    case 0x0002:
      printf("Executable file\n");
      break;
    case 0x0003:
      printf("Shared object file (ET_DYN)\n");
      break;
    case 0x0004:
      printf("Core file\n");
      break;
    }
    return;
  }
  if (type <= 0xfeff && type >= 0xfe00) {
    printf("Operating system specific: (%x)\n", type);
    return;
  }

  if (type >= 0xff00) {
    printf("Processor Specific: (%x)\n", type);
    return;
  }
}
