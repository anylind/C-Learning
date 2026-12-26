#include "field_print.h"

void pe_shoff(const unsigned char *header) {

  uint64_t decode_entry;
  if (header[0x04] == 0x01) {
    if (!make_sure_endianess(header, 4, 0x20, &decode_entry))
      return;
    uint32_t shoff_32 = (uint32_t)decode_entry;
    printf("  Start of section headers:          0x%08" PRIx32 "\n", shoff_32);
  } else {
    if (!make_sure_endianess(header, 8, 0x28, &decode_entry))
      return;

    printf("  Start of section headers:          0x%016" PRIx64 "\n",
           decode_entry);
  }
}
