#include "field_print.h"

void pe_entry(const unsigned char *header) {
  uint64_t decode_entry;
  if (header[0x04] == 0x01) {
    if (!make_sure_endianess(header, 4, 0x18, &decode_entry))
      return;
    uint32_t entry_32 = (uint32_t)decode_entry;
    printf("  Entry point address:               0x%08" PRIx32 "\n", entry_32);
  } else {
    if (!make_sure_endianess(header, 8, 0x18, &decode_entry))
      return;

    printf("  Entry point address:               0x%016" PRIx64 "\n",
           decode_entry);
  }
}
