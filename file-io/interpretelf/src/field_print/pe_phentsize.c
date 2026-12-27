#include "field_print.h"

void pe_phentsize(const unsigned char *header) {

  uint8_t offset = 0x36;
  if (header[0x04] == 0x01)
    offset = 0x2a;

  uint64_t decode_phentsize;
  if (!make_sure_endianess(header, 2, offset, &decode_phentsize))
    return;
  uint16_t phentsize = (uint16_t)decode_phentsize;
  printf("  Size of program headers:           %u (bytes)\n", phentsize);
}
