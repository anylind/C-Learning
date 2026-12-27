#include "field_print.h"

void pe_shnum(const unsigned char *header) {
  uint8_t offset = 0x3c;
  if (header[0x04] == 0x01)
    offset = 0x30;

  uint64_t decode_shnum;
  if (!make_sure_endianess(header, 2, offset, &decode_shnum))
    return;
  uint16_t shnum = (uint16_t)decode_shnum;
  printf("  Number of section headers:         %u\n", shnum);
}
