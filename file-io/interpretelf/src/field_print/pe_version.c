#include "field_print.h"

void pe_version(const unsigned char *header) {
  uint64_t decode_version;
  if (!make_sure_endianess(header, 4, 0x14, &decode_version))
    return;
  uint32_t version = (uint32_t)decode_version;

  if (version == 1)
    printf("\n");
}
