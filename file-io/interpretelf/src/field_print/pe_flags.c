#include "field_print.h"

void pe_flags(const unsigned char *header) {
  uint8_t offset = 0x30;
  if (header[0x04] == 0x01)
    offset = 0x24;

  uint64_t decode_flags;
  if (!make_sure_endianess(header, 4, offset, &decode_flags))
    return;
  uint32_t ehsize = (uint32_t)decode_flags;
  printf("  Flags:                             0x%08" PRIx32 "\n", ehsize);
}
