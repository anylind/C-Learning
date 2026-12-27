#include "field_print.h"

void pe_shstrndx(const unsigned char *header) {
  uint8_t offset = 0x3e;
  if (header[0x04] == 0x01)
    offset = 0x32;

  uint64_t decode_shstrndx;
  if (!make_sure_endianess(header, 2, offset, &decode_shstrndx))
    return;
  uint16_t shstrndx = (uint16_t)decode_shstrndx;
  printf("  Section header string table index: %u\n", shstrndx);
}
