#include "field_print.h"

void pe_phnum(const unsigned char *header) {
  uint8_t offset = 0x38;
  if (header[0x04] == 0x01)
    offset = 0x2c;

  uint64_t decode_phnum;
  if (!make_sure_endianess(header, 2, offset, &decode_phnum))
    return;
  uint16_t phnum = (uint16_t)decode_phnum;
  printf("  Number of program headers:         %u\n", phnum);
}
