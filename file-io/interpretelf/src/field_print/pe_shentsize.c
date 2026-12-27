#include "field_print.h"

void pe_shentsize(const unsigned char *header) {
  uint8_t offset = 0x3a;
  if (header[0x04] == 0x01)
    offset = 0x2e;

  uint64_t decode_shentsize;
  if (!make_sure_endianess(header, 2, offset, &decode_shentsize))
    return;
  uint16_t shentsize = (uint16_t)decode_shentsize;
  printf("  Size of section headers:           %u (bytes)\n", shentsize);
}
