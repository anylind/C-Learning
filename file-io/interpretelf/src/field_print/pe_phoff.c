#include "field_print.h"

void pe_phoff(const unsigned char *header) {
  uint64_t decode_phoff;
  if (header[0x04] == 0x01) {
    if (!make_sure_endianess(header, 4, 0x1c, &decode_phoff))
      return;
    uint32_t phoff_32 = (uint32_t)decode_phoff;
    printf("  Start of program headers:           0x%08" PRIx32 "\n", phoff_32);

  } else {
    if (!make_sure_endianess(header, 8, 0x20, &decode_phoff))
      return;
    printf("  Start of section headers:          0x%016" PRIx64 "\n",
           decode_phoff);
  }
}
