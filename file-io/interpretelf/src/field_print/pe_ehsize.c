#include "field_print.h"

void pe_ehsize(const unsigned char *header) {
  uint8_t offset = 0x34;
  if (header[0x04] == 0x01)
    offset = 0x28;

  uint64_t decode_ehsize;
  if (!make_sure_endianess(header, 2, offset, &decode_ehsize))
    return;
  uint16_t ehsize = (uint16_t)decode_ehsize;
  printf("  Size of this header:               %u (bytes)\n", ehsize);
}
